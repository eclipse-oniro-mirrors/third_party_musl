## GETPWENT_R &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; OHOS Programmer's Manual



#### **NAME**

​       getpwent_r - enumerate passwd database entries (reentrant).

#### **SYNOPSIS**

```c
#include <pwd.h>

int getpwent_r(struct passwd *pw, char *buf, size_t size, struct passwd **res);
```

#### **DESCRIPTION**

​The getpwent_r() function sequentially enumerates the passwd database, returning one entry per call. Each successful call fills the caller-provided struct passwd pointed to by pw with the next passwd entry.

When compiled with `MUSL_EXTERNAL_FUNCTION` (`musl_extended_function = true`), the passwd database is read sequentially from /etc/passwd first and then /etc/passwd_ext at runtime; when `MUSL_EXTERNAL_FUNCTION` is not defined, the upstream musl behavior is preserved unchanged and only /etc/passwd is read. Under `MUSL_EXTERNAL_FUNCTION`, on the first call, or when the internal file pointer (f) is not yet open, the function attempts to open /etc/passwd for reading; if /etc/passwd cannot be opened, it saves that fopen error code and falls back to opening /etc/passwd_ext (preserving the caller's errno if /etc/passwd_ext opens). Each line in either file represents a user account entry containing the username, password placeholder, UID, GID, GECOS field, home directory, and login shell.

The caller must supply a buffer buf of size bytes. The function copies the parsed line content into this buffer, and the string fields of pw (pw_name, pw_passwd, pw_gecos, pw_dir, pw_shell) are adjusted to point into buf. The result pointer *res is set to pw on success.

The function shares an internal file cursor (f) and fallback phase flag (pwent_src) with the non-reentrant getpwent() and setpwent()/endpwent() functions. The reentrant getpwent_r() protects these shared states with an internal lock (pwent_lock) so that concurrent calls to getpwent_r() are serialized. The non-reentrant getpwent(), setpwent(), endpwent(), and getpwuid()/getpwnam() do not acquire this lock and are not thread-safe.

The setpwent() function (defined in getpwent.c) closes the shared file pointer (f) and resets the fallback phase flag (pwent_src), causing subsequent getpwent_r() calls to restart enumeration from /etc/passwd (falling back to /etc/passwd_ext if /etc/passwd cannot be opened). endpwent() is a weak alias of setpwent() and has the same effect.

When the end of /etc/passwd is reached without a read error after /etc/passwd opened cleanly (including when /etc/passwd is empty or contains only malformed lines), getpwent_r() closes /etc/passwd, opens /etc/passwd_ext, updates the saved file offset for ERANGE retries, and continues returning entries sequentially from /etc/passwd_ext without deduplicating entries across the two files.

If /etc/passwd could not be opened and the initial read from /etc/passwd_ext succeeds in returning an entry, the primary open error is ignored; otherwise—if /etc/passwd_ext cannot be opened, encounters a read error, or yields no valid entries on the initial read—getpwent_r() closes the stream (if open), resets the shared state (f and pwent_src), sets *res to NULL, sets errno to ENOENT, and returns ENOENT.

If /etc/passwd opened cleanly and a read error occurs while reading /etc/passwd, getpwent_r() does not switch sources; it sets *res to NULL, sets errno to the error code, and returns that error code. A read error on /etc/passwd_ext is treated as end of enumeration: getpwent_r() returns ENOENT, and subsequent calls keep returning ENOENT until setpwent()/endpwent().

When /etc/passwd opened cleanly and /etc/passwd_ext cannot be opened after /etc/passwd reaches EOF, when the end of /etc/passwd_ext is reached after an earlier entry was returned, or when /etc/passwd cannot be opened and /etc/passwd_ext cannot supply an initial entry, getpwent_r() sets *res to NULL, sets errno to ENOENT, and returns ENOENT.

This function is the reentrant counterpart of getpwent(). While it does not store the result in static storage, the file cursor and fallback phase flag are shared static state. Access to this shared state from getpwent_r() is protected by pwent_lock.

#### **RETURN VALUE**

​On success, getpwent_r() returns 0 and sets *res to point to pw.

When all entries in /etc/passwd and (if present) /etc/passwd_ext have been enumerated, when a read error occurs on /etc/passwd_ext, or when /etc/passwd cannot be opened and /etc/passwd_ext cannot be opened, fails on the initial read, or yields no valid entries on the initial read, it returns ENOENT, sets errno to ENOENT, and sets *res to NULL.

When the supplied buffer is too small to hold the result, it returns ERANGE and sets *res to NULL, restoring the file position in the active file (/etc/passwd or /etc/passwd_ext) so the caller can retry with a larger buffer.

On other errors (such as ESPIPE, or stream read errors from /etc/passwd), it returns the non-zero error code, sets errno to that value, and sets *res to NULL.

#### **ERRORS**

**ENOENT**: The end of /etc/passwd (and /etc/passwd_ext, if present) has been reached, or /etc/passwd could not be opened and /etc/passwd_ext could not provide an initial entry.

**ERANGE**: The supplied buffer buf is too small to hold the result. Increase size and retry.

**ESPIPE**: The file position could not be saved or restored during an ERANGE retry, making it impossible to re-read the current entry.

#### ATTRIBUTES

| Interface | Attribute     | Value          |
| --------- | ------------- | -------------- |
| getpwent_r() | Thread safety | MT-Safe (serialized, only within _r variants) |
|             | Signal safety | Not Safe       |

Although the function is reentrant in terms of result storage, the file cursor and fallback phase flag are shared internal state. Concurrent calls to getpwent_r() are serialized via an internal lock. The non-reentrant getpwent(), setpwent(), getpwuid(), and getpwnam() do not use the lock and are not thread-safe. These functions share static state (file pointer, fallback phase flag, and—for the non-reentrant functions—line buffer and passwd struct). Mixing any of getpwent(), getpwuid(), getpwnam(), setpwent() with getpwent_r() is strictly prohibited, as it will cause unpredictable results due to unsynchronized access to shared state.

#### EXAMPLES

```c
#include <pwd.h>
#include <stdio.h>

int main(void)
{
    struct passwd pw;
    struct passwd *res;
    char buf[1024];
    int rv;

    while ((rv = getpwent_r(&pw, buf, sizeof(buf), &res)) == 0) {
        if (res)
            printf("user: %s, uid: %d, home: %s\n",
                   res->pw_name, res->pw_uid, res->pw_dir);
    }
    return 0;
}
```

#### COLOPHON

​This page is part of the C library user-space interface documentation.
Information about the project can be found at (https://gitcode.com/openharmony/third_party_musl/blob/master/docs/).

## GETGRENT_R &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; OHOS Programmer's Manual



#### **NAME**

​       getgrent_r - enumerate group database entries (reentrant).

#### **SYNOPSIS**

```c
#include <grp.h>

int getgrent_r(struct group *gr, char *buf, size_t size, struct group **res);
```

#### **DESCRIPTION**

​The getgrent_r() function sequentially enumerates the group database, returning one entry per call. Each successful call fills the caller-provided struct group pointed to by gr with the next group entry.

When compiled with `MUSL_EXTERNAL_FUNCTION` (`musl_extended_function = true`), the group database is read sequentially from /etc/group first and then /etc/group_ext at runtime; when `MUSL_EXTERNAL_FUNCTION` is not defined, the upstream musl behavior is preserved unchanged and only /etc/group is read. Under `MUSL_EXTERNAL_FUNCTION`, on the first call, or when the internal file pointer (f) is not yet open, the function attempts to open /etc/group for reading; if /etc/group cannot be opened, it saves that fopen error code and falls back to opening /etc/group_ext (preserving the caller's errno if /etc/group_ext opens). Each line in either file represents a group entry containing the group name, password placeholder, GID, and a comma-separated list of member usernames.

The caller must supply a buffer buf of size bytes. The function copies the parsed line content and the member pointer array into this buffer. The string fields of gr (gr_name, gr_passwd) and the member array (gr_mem) are adjusted to point into buf. The result pointer *res is set to gr on success.

The buffer must be large enough to hold both the line data and the member pointer array. The required size depends on the number of members in the group entry.

The function shares an internal file cursor (f) and fallback phase flag (grent_src) with the non-reentrant getgrent() and setgrent()/endgrent() functions. The reentrant getgrent_r() protects these shared states with an internal lock (grent_lock) so that concurrent calls to getgrent_r() are serialized. The non-reentrant getgrent(), setgrent(), endgrent(), and getgrgid()/getgrnam() do not acquire this lock and are not thread-safe.

The setgrent() function (defined in getgrent.c) closes the shared file pointer (f) and resets the fallback phase flag (grent_src), causing subsequent getgrent_r() calls to restart enumeration from /etc/group (falling back to /etc/group_ext if /etc/group cannot be opened). endgrent() is a weak alias of setgrent() and has the same effect.

When the end of /etc/group is reached without a read error after /etc/group opened cleanly (including when /etc/group is empty or contains only malformed lines), getgrent_r() closes /etc/group, opens /etc/group_ext, updates the saved file offset for ERANGE retries, and continues returning entries sequentially from /etc/group_ext without deduplicating entries across the two files.

If /etc/group could not be opened and the initial read from /etc/group_ext succeeds in returning an entry, the primary open error is ignored; otherwise—if /etc/group_ext cannot be opened, encounters a read or allocation error, or yields no valid entries on the initial read—getgrent_r() closes the stream (if open), resets the shared state (f and grent_src), sets *res to NULL, sets errno to ENOENT, and returns ENOENT.

If /etc/group opened cleanly and a read or allocation error occurs while reading /etc/group, getgrent_r() does not switch sources; it sets *res to NULL, sets errno to the error code, and returns that error code. A read or allocation error on /etc/group_ext is treated as end of enumeration: getgrent_r() returns ENOENT, and subsequent calls keep returning ENOENT until setgrent()/endgrent().

When /etc/group opened cleanly and /etc/group_ext cannot be opened after /etc/group reaches EOF, when the end of /etc/group_ext is reached after an earlier entry was returned, or when /etc/group cannot be opened and /etc/group_ext cannot supply an initial entry, getgrent_r() sets *res to NULL, sets errno to ENOENT, and returns ENOENT.

This function is the reentrant counterpart of getgrent(). While it does not store the result in static storage, the file cursor and fallback phase flag are shared static state. Access to this shared state from getgrent_r() is protected by grent_lock.

#### **RETURN VALUE**

​On success, getgrent_r() returns 0 and sets *res to point to gr.

When all entries in /etc/group and (if present) /etc/group_ext have been enumerated, when a read or allocation error occurs on /etc/group_ext, or when /etc/group cannot be opened and /etc/group_ext cannot be opened, fails on the initial read, or yields no valid entries on the initial read, it returns ENOENT, sets errno to ENOENT, and sets *res to NULL.

When the supplied buffer is too small to hold the result, it returns ERANGE and sets *res to NULL, restoring the file position in the active file (/etc/group or /etc/group_ext) so the caller can retry with a larger buffer.

On other errors (such as ESPIPE, or stream read/allocation errors from /etc/group), it returns the non-zero error code, sets errno to that value, and sets *res to NULL.

#### **ERRORS**

**ENOENT**: The end of /etc/group (and /etc/group_ext, if present) has been reached, or /etc/group could not be opened and /etc/group_ext could not provide an initial entry.

**ERANGE**: The supplied buffer buf is too small to hold the result, including the line data and the member pointer array. Increase size and retry.

**ESPIPE**: The file position could not be saved or restored during an ERANGE retry, making it impossible to re-read the current entry.

#### ATTRIBUTES

| Interface | Attribute     | Value          |
| --------- | ------------- | -------------- |
| getgrent_r() | Thread safety | MT-Safe (serialized, only within _r variants) |
|             | Signal safety | Not Safe       |

Although the function is reentrant in terms of result storage, the file cursor and fallback phase flag are shared internal state. Concurrent calls to getgrent_r() are serialized via an internal lock. The non-reentrant getgrent(), setgrent(), getgrgid(), and getgrnam() do not use the lock and are not thread-safe. These functions share static state (file pointer, fallback phase flag, and—for the non-reentrant functions—line buffer, member array, and group struct). Mixing any of getgrent(), getgrgid(), getgrnam(), setgrent() with getgrent_r() is strictly prohibited, as it will cause unpredictable results due to unsynchronized access to shared state.

#### EXAMPLES

```c
#include <grp.h>
#include <stdio.h>

int main(void)
{
    struct group gr;
    struct group *res;
    char buf[1024];
    int rv;

    while ((rv = getgrent_r(&gr, buf, sizeof(buf), &res)) == 0) {
        if (res)
            printf("group: %s, gid: %d\n",
                   res->gr_name, res->gr_gid);
    }
    return 0;
}
```

#### COLOPHON

​This page is part of the C library user-space interface documentation.
Information about the project can be found at (https://gitcode.com/openharmony/third_party_musl/blob/master/docs/).

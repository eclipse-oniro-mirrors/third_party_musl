## GETPWENT_R &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; OHOS Programmer's Manual



#### **NAME**

​       getpwent_r - enumerate passwd database entries (reentrant).

#### **SYNOPSIS**

```c
#define _GNU_SOURCE 1
#include <pwd.h>

int getpwent_r(struct passwd *pw, char *buf, size_t size, struct passwd **res);
```

#### **DESCRIPTION**

`getpwent_r()` reads the next valid user entry into the caller's `struct passwd` at `pw`. It skips malformed lines. The caller supplies `size` bytes in `buf` for the parsed line. The string fields `pw_name`, `pw_passwd`, `pw_gecos`, `pw_dir` and `pw_shell` point into this buffer. Keep `buf` intact while using the entry.

OpenHarmony declares `getpwent_r()` when `_GNU_SOURCE` or `_XOPEN_SOURCE` is defined before including `<pwd.h>`.

By default, enumeration reads only `/etc/passwd`. When OpenHarmony libc is built with `musl_extended_function = true` (`MUSL_EXTERNAL_FUNCTION`), enumeration also uses `/etc/passwd_ext`.

- After reaching the end of `/etc/passwd`, the function continues with `/etc/passwd_ext`, even if the primary file was empty or contained only malformed lines. It preserves file order and returns duplicate entries.
- If `/etc/passwd` cannot be opened, the function tries `/etc/passwd_ext` immediately. If the extension file cannot supply a first entry, the function returns `ENOENT` and resets the cursor. The next call tries the primary file again.
- A read or allocation error on `/etc/passwd` returns the underlying error code without switching files. A read or allocation error on `/etc/passwd_ext` ends enumeration with `ENOENT`. A small caller buffer is handled separately on both files (see `ERANGE` below).

`setpwent()` and `endpwent()` close the active stream and reset the shared cursor. The next call starts with `/etc/passwd`. If the primary file opened successfully or the extension file supplied an entry, reaching the end leaves the cursor at EOF until it is reset.

> **WARNING** Check the return value of `getpwent_r()` directly. OpenHarmony sets `errno` to every nonzero return value, including `ENOENT` and `ERANGE`. On glibc, `errno` can differ from the return value at the end of enumeration. A successful call can leave an earlier `errno` value in place.

#### **RETURN VALUE**

On success, `getpwent_r()` returns 0 and sets `*res` to `pw`.

The function returns `ENOENT` at the end of enumeration, when `/etc/passwd` cannot be opened and no extension entry is available, or when a read or allocation error occurs on `/etc/passwd_ext`. Other failures return the corresponding error number. On every nonzero return, the function sets `*res` to NULL and `errno` to the return value.

#### **ERRORS**

**ENOENT**　Enumeration has ended or no entry is available. This result alone cannot distinguish normal end of file from an unavailable or unreadable extension file.

**ERANGE**　The supplied buffer is too small. The function restored the position in the active file. Increase `size` and retry before another call advances the cursor.

**ESPIPE**　The buffer was too small and the function could not save or restore the file position. Retrying may skip the entry.

#### ATTRIBUTES

| Interface | Attribute | Value |
| --------- | --------- | ----- |
| getpwent_r() | Thread safety | MT-Safe (serialized calls to getpwent_r()) |
| | Signal safety | Not Safe |

Concurrent calls to `getpwent_r()` with separate result buffers advance one shared cursor. Each thread receives part of the sequence. Synchronize calls to `getpwent()`, `setpwent()` and `endpwent()` with enumeration because they access the same cursor without taking the lock used by `getpwent_r()`.

#### HISTORY

OpenHarmony added `getpwent_r()` in October 2026. In December 2026, builds with extended functions enabled began reading `/etc/passwd_ext` after the primary file reaches EOF.

#### **CONFORMING TO**

OpenHarmony provides the GNU-compatible form of `getpwent_r()`. POSIX.1-2008 does not specify this interface. The optional `/etc/passwd_ext` fallback is an OpenHarmony extension.

#### EXAMPLES

```c
#define _GNU_SOURCE 1
#include <errno.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    struct passwd pw;
    struct passwd *res;
    char buf[1024];
    int rv;

    setpwent();
    while ((rv = getpwent_r(&pw, buf, sizeof(buf), &res)) == 0) {
        printf("user: %s, uid: %d, home: %s\n",
               res->pw_name, res->pw_uid, res->pw_dir);
    }
    endpwent();
    if (rv != ENOENT) {
        fprintf(stderr, "getpwent_r failed (%s)\n", strerror(rv));
        return 1;
    }
    return 0;
}
```

#### COLOPHON

​This page is part of the C library user-space interface documentation.
Information about the project can be found at (https://gitcode.com/openharmony/third_party_musl/blob/master/docs/).

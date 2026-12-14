## FGETPWENT_R &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; OHOS Programmer's Manual



#### **NAME**

​       fgetpwent_r - read a passwd entry from a stream (reentrant).

#### **SYNOPSIS**

```c
#define _GNU_SOURCE 1
#include <pwd.h>
#include <stdio.h>

int fgetpwent_r(FILE *f, struct passwd *pw, char *buf, size_t size,
                struct passwd **res);
```

#### **DESCRIPTION**

`fgetpwent_r()` reads the next valid passwd entry from the caller's stream `f` into the `struct passwd` at `pw`. Define `_GNU_SOURCE` before including `<pwd.h>` to expose the declaration on OpenHarmony.

The caller controls the stream and its position. This function neither advances the shared `getpwent_r()` cursor nor opens `/etc/passwd_ext`, even when libc is built with `MUSL_EXTERNAL_FUNCTION`.

Each line in the stream is expected to follow the passwd file format, containing the username, password placeholder, UID, GID, GECOS field, home directory, and login shell, separated by colons.

The caller supplies `size` bytes in `buf` for the parsed line. The string fields `pw_name`, `pw_passwd`, `pw_gecos`, `pw_dir` and `pw_shell` point into this buffer. Keep `buf` intact while using the entry.

#### **RETURN VALUE**

On success, `fgetpwent_r()` returns 0 and sets `*res` to `pw`.

The function returns `ENOENT` at end of stream, `ERANGE` for an insufficient buffer, or the error number for a read or allocation failure. On every nonzero return, OpenHarmony sets `*res` to NULL and `errno` to the return value.

#### **ERRORS**

**ENOENT**　The end of the stream has been reached.

**ERANGE**　The supplied buffer is too small. The stream has already advanced past the entry. To retry on a seekable stream, save the position before the call and restore it before using a larger buffer.

#### ATTRIBUTES

| Interface | Attribute     | Value          |
| --------- | ------------- | -------------- |
| fgetpwent_r() | Thread safety | MT-Safe (provided the caller does not share the FILE stream concurrently) |
|             | Signal safety | Not Safe       |

The function itself does not use shared internal state. Thread safety depends on the caller not concurrently accessing the same FILE stream from multiple threads without external synchronization.

#### HISTORY

OpenHarmony added `fgetpwent_r()` in October 2026.

#### **CONFORMING TO**

OpenHarmony provides the GNU-compatible form of `fgetpwent_r()`. POSIX.1-2008 does not specify this interface.

#### EXAMPLES

```c
#define _GNU_SOURCE 1
#include <errno.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *f = fopen("/etc/passwd", "r");
    if (!f) {
        perror("/etc/passwd");
        return 1;
    }

    struct passwd pw;
    struct passwd *res;
    char buf[1024];
    int rv;

    while ((rv = fgetpwent_r(f, &pw, buf, sizeof(buf), &res)) == 0) {
        printf("user: %s, uid: %d, shell: %s\n",
               res->pw_name, res->pw_uid, res->pw_shell);
    }
    int status = 0;
    if (rv != ENOENT) {
        fprintf(stderr, "fgetpwent_r failed (%s)\n", strerror(rv));
        status = 1;
    }
    if (fclose(f) == EOF) {
        perror("fclose");
        status = 1;
    }
    return status;
}
```

#### COLOPHON

​This page is part of the C library user-space interface documentation.
Information about the project can be found at (https://gitcode.com/openharmony/third_party_musl/blob/master/docs/).

## GETGRENT_R &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; OHOS Programmer's Manual



#### **NAME**

​       getgrent_r - enumerate group database entries (reentrant).

#### **SYNOPSIS**

```c
#define _GNU_SOURCE 1
#include <grp.h>

int getgrent_r(struct group *gr, char *buf, size_t size, struct group **res);
```

#### **DESCRIPTION**

`getgrent_r()` reads the next valid group entry into the caller's `struct group` at `gr`. It skips malformed lines. The caller supplies `size` bytes in `buf` for the group name, password field, member names and the NULL-terminated `gr_mem` pointer array. The required space depends on the length of the line and the number of members. Keep `buf` intact while using the entry.

OpenHarmony declares `getgrent_r()` when `_GNU_SOURCE` or `_XOPEN_SOURCE` is defined before including `<grp.h>`.

By default, enumeration reads only `/etc/group`. When OpenHarmony libc is built with `musl_extended_function = true` (`MUSL_EXTERNAL_FUNCTION`), enumeration also uses `/etc/group_ext`.

- After reaching the end of `/etc/group`, the function continues with `/etc/group_ext`, even if the primary file was empty or contained only malformed lines. It preserves file order and returns duplicate entries.
- If `/etc/group` cannot be opened, the function tries `/etc/group_ext` immediately. If the extension file cannot supply a first entry, the function returns `ENOENT` and resets the cursor. The next call tries the primary file again.
- A read or allocation error on `/etc/group` returns the underlying error code without switching files. A read or allocation error on `/etc/group_ext` ends enumeration with `ENOENT`. A small caller buffer is handled separately on both files (see `ERANGE` below).

`setgrent()` and `endgrent()` close the active stream and reset the shared cursor. The next call starts with `/etc/group`. If the primary file opened successfully or the extension file supplied an entry, reaching the end leaves the cursor at EOF until it is reset.

> **WARNING** Check the return value of `getgrent_r()` directly. OpenHarmony sets `errno` to every nonzero return value, including `ENOENT` and `ERANGE`. On glibc, `errno` can differ from the return value at the end of enumeration. A successful call can leave an earlier `errno` value in place.

#### **RETURN VALUE**

On success, `getgrent_r()` returns 0 and sets `*res` to `gr`.

The function returns `ENOENT` at the end of enumeration, when `/etc/group` cannot be opened and no extension entry is available, or when a read or allocation error occurs on `/etc/group_ext`. Other failures return the corresponding error number. On every nonzero return, the function sets `*res` to NULL and `errno` to the return value.

#### **ERRORS**

**ENOENT**　Enumeration has ended or no entry is available. This result alone cannot distinguish normal end of file from an unavailable or unreadable extension file.

**ERANGE**　The supplied buffer is too small for the entry and member pointer array. The function restored the position in the active file. Increase `size` and retry before another call advances the cursor.

**ESPIPE**　The buffer was too small and the function could not save or restore the file position. Retrying may skip the entry.

#### ATTRIBUTES

| Interface | Attribute | Value |
| --------- | --------- | ----- |
| getgrent_r() | Thread safety | MT-Safe (serialized calls to getgrent_r()) |
| | Signal safety | Not Safe |

Concurrent calls to `getgrent_r()` with separate result buffers advance one shared cursor. Each thread receives part of the sequence. Synchronize calls to `getgrent()`, `setgrent()` and `endgrent()` with enumeration because they access the same cursor without taking the lock used by `getgrent_r()`.

#### HISTORY

OpenHarmony added `getgrent_r()` in October 2026. In December 2026, builds with extended functions enabled began reading `/etc/group_ext` after the primary file reaches EOF.

#### **CONFORMING TO**

OpenHarmony provides the GNU-compatible form of `getgrent_r()`. POSIX.1-2008 does not specify this interface. The optional `/etc/group_ext` fallback is an OpenHarmony extension.

#### EXAMPLES

```c
#define _GNU_SOURCE 1
#include <errno.h>
#include <grp.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    struct group gr;
    struct group *res;
    char buf[1024];
    int rv;

    setgrent();
    while ((rv = getgrent_r(&gr, buf, sizeof(buf), &res)) == 0) {
        printf("group: %s, gid: %d\n",
               res->gr_name, res->gr_gid);
    }
    endgrent();
    if (rv != ENOENT) {
        fprintf(stderr, "getgrent_r failed (%s)\n", strerror(rv));
        return 1;
    }
    return 0;
}
```

#### COLOPHON

​This page is part of the C library user-space interface documentation.
Information about the project can be found at (https://gitcode.com/openharmony/third_party_musl/blob/master/docs/).

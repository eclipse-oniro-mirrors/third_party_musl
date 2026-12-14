#include <grp.h>
#define T(t) (t*)0;
#define F(t,n) {t *y = &x.n;}
static void f(void)
{
T(gid_t)
T(size_t)
{
struct group x;
F(char*, gr_name)
F(char*, gr_passwd)
F(gid_t, gr_gid)
F(char**, gr_mem)
}
{struct group*(*p)(gid_t) = getgrgid;}
{int(*p)(gid_t,struct group*,char*,size_t,struct group**) = getgrgid_r;}
{struct group*(*p)(const char*) = getgrnam;}
{int(*p)(const char*,struct group*,char*,size_t,struct group**) = getgrnam_r;}
#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
{void(*p)(void) = endgrent;}
{struct group*(*p)(void) = getgrent;}
{void(*p)(void) = setgrent;}
#endif
#if defined(_XOPEN_SOURCE) || defined(_GNU_SOURCE)
{int(*p)(struct group*,char*,size_t,struct group**) = getgrent_r;}
#endif
#if defined(_GNU_SOURCE) || defined(_BSD_SOURCE)
{int(*p)(const char*,gid_t,gid_t*,int*) = getgrouplist;}
#endif
}

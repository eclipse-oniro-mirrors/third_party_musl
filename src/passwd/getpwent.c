#include "pwf.h"
#include "lock.h"

static FILE *f;
static char *line;
static struct passwd pw;
static size_t size;
static int pwent_lock[1];
#ifdef MUSL_EXTERNAL_FUNCTION
#define SRC_PRIMARY (0) /* 未打开，或当前 f 指向主文件 */
#define SRC_EXT     (1) /* 当前 f 指向已打开的副文件 */
#define SRC_DONE    (2) /* 枚举已结束 */

static int pwent_src;

static int __pwent_next(struct passwd *p, char **buf, size_t *sz,
	struct passwd **res, long *offset)
{
	int rv = 0, orig_errno = errno, saved_errno = 0;
	*res = 0;

	/* 阶段一：打开并读取主文件；主文件打不开或读完则交给阶段二。 */
	if (!f) {
		pwent_src = SRC_PRIMARY;
		f = fopen("/etc/passwd", "rbe");
		if (!f) {
			saved_errno = errno;
		}
	}
	if (pwent_src == SRC_PRIMARY && f) {
		if (offset) {
			*offset = ftell(f);
		}
		rv = __getpwent_a(f, p, buf, sz, res);
		if (*res || rv) {
			return rv; /* 主文件读到条目 / 主文件读错误（透传） */
		}
	}

	/* 枚举已结束：副文件读完/读错/打不开后的终态 */
	if (pwent_src == SRC_DONE) {
		return 0;
	}
	
	/* 阶段二：主文件已读完、主文件打不开，或当前已在副文件阶段。 */
	if (pwent_src != SRC_EXT) {
		FILE *ext = fopen("/etc/passwd_ext", "rbe");
		if (!ext) {
			if (!saved_errno) {
				pwent_src = SRC_DONE;
			}
			errno = saved_errno ? saved_errno : orig_errno;
			return 0;
		}
		if (f) {
			(void)fclose(f);
		}
		f = ext;
		pwent_src = SRC_EXT;
		errno = orig_errno;
	}
	if (offset) {
		*offset = ftell(f);
	}
	rv = __getpwent_a(f, p, buf, sz, res);
	if (!*res) {
		if (saved_errno) {
			/* 主文件打不开且副文件首读无果：关闭并复位，下次调用重试打开序列 */
			(void)fclose(f);
			f = 0;
			pwent_src = SRC_PRIMARY;
			errno = saved_errno;
			return 0;
		}
		/* 副文件正常 EOF 或读错误（不透传）：均按结束处理，保持 f 非空 */
		pwent_src = SRC_DONE;
		if (rv) {
			errno = orig_errno;
			rv = 0;
		}
	}
	return rv;
}
#endif

#define FIX(x) (pw->pw_##x = pw->pw_##x-rline+buf)

void setpwent()
{
	if (f) fclose(f);
	f = 0;
#ifdef MUSL_EXTERNAL_FUNCTION
	pwent_src = SRC_PRIMARY;
#endif
}

weak_alias(setpwent, endpwent);

struct passwd *getpwent()
{
	struct passwd *res;
#ifdef MUSL_EXTERNAL_FUNCTION
	(void)__pwent_next(&pw, &line, &size, &res, 0);
	return res;
#else
	if (!f) f = fopen("/etc/passwd", "rbe");
	if (!f) return 0;
	__getpwent_a(f, &pw, &line, &size, &res);
	return res;
#endif
}

struct passwd *getpwuid(uid_t uid)
{
	struct passwd *res;
	__getpw_a(0, uid, &pw, &line, &size, &res);
	return res;
}

struct passwd *getpwnam(const char *name)
{
	struct passwd *res;
	__getpw_a(name, 0, &pw, &line, &size, &res);
	return res;
}

int getpwent_r(struct passwd *pw, char *buf, size_t size, struct passwd **res)
{
	char *rline = 0;
	size_t len = 0;
	struct passwd *tmp;
	int rv = 0;

	LOCK(pwent_lock);

#ifdef MUSL_EXTERNAL_FUNCTION
	long orig_offset = 0;
	rv = __pwent_next(pw, &rline, &len, &tmp, &orig_offset);
#else
	if (!f) {
		f = fopen("/etc/passwd", "rbe");
		if (!f) {
			rv = ENOENT;
			*res = 0;
			goto done;
		}
	}

	long orig_offset = ftell(f);
	rv = __getpwent_a(f, pw, &rline, &len, &tmp);
#endif
	if (!tmp) {
		*res = 0;
		if (rv == 0) {
			rv = ENOENT;
		}
		goto done;
	}
	if (size < len) {
		*res = 0;
		rv = ERANGE;
		free(rline);
		if (orig_offset < 0 || fseek(f, orig_offset, SEEK_SET) != 0) {
			rv = ESPIPE;
		}
		goto done;
	}
	memcpy(buf, rline, len);
	FIX(name);
	FIX(passwd);
	FIX(gecos);
	FIX(dir);
	FIX(shell);
	*res = pw;
	free(rline);
done:
	UNLOCK(pwent_lock);
	if (rv) {
		errno = rv;
	}
	return rv;
}

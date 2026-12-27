#include <time.h>
#include <stdio.h>
//#include "atomic.h"

char *__asctime_r(const struct tm *restrict tm, char *restrict buf)
{
	/* The C locale is the only locale, so the abbreviations are kept
	 * here instead of being fetched through nl_langinfo. */
	static const char days[] = "SunMonTueWedThuFriSat";
	static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
	const char *day = (unsigned)tm->tm_wday < 7 ? days + 3*tm->tm_wday : "???";
	const char *month = (unsigned)tm->tm_mon < 12 ? months + 3*tm->tm_mon : "???";

	if (snprintf(buf, 26, "%.3s %.3s%3d %.2d:%.2d:%.2d %d\n",
		day, month,
		tm->tm_mday, tm->tm_hour,
		tm->tm_min, tm->tm_sec,
		1900 + tm->tm_year) >= 26)
	{
		/* ISO C requires us to use the above format string,
		 * even if it will not fit in the buffer. Thus asctime_r
		 * is _supposed_ to crash if the fields in tm are too large.
		 * We follow this behavior and crash "gracefully" to warn
		 * application developers that they may not be so lucky
		 * on other implementations (e.g. stack smashing..).
		 */
		//a_crash();
	}
	return buf;
}

weak_alias(__asctime_r, asctime_r);

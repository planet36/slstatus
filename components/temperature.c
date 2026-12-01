/* See LICENSE file for copyright and license details. */
#include "../slstatus.h"
#include "../util.h"

#include <math.h>
#include <stddef.h>

#if defined(__linux__)
	#include <stdint.h>

	const char *
	temp(const char *file)
	{
		intmax_t temp;

		if (pscanf(file, "%jd", &temp) != 1)
			return NULL;

		/* millidegree celsius to celsius */
		return bprintf("%ld", lround(temp / 1000.0));
	}
#elif defined(__OpenBSD__)
	#include <err.h>
	#include <stdio.h>
	#include <sys/time.h> /* before <sys/sensors.h> for struct timeval */
	#include <sys/sensors.h>
	#include <sys/sysctl.h>

	const char *
	temp(const char *unused)
	{
		int mib[5];
		size_t size;
		struct sensor temp;

		mib[0] = CTL_HW;
		mib[1] = HW_SENSORS;
		mib[2] = 0; /* cpu0 */
		mib[3] = SENSOR_TEMP;
		mib[4] = 0; /* temp0 */

		size = sizeof(temp);

		if (sysctl(mib, LEN(mib), &temp, &size, NULL, 0) < 0) {
			warn("sysctl 'SENSOR_TEMP'");
			return NULL;
		}

		/* microkelvin to celsius */
		return bprintf("%ld", lround((temp.value - 273150000) / 1E6));
	}
#elif defined(__FreeBSD__)
	#include <stdio.h>
	#include <sys/sysctl.h>

	#define ACPI_TEMP "hw.acpi.thermal.%s.temperature"

	const char *
	temp(const char *zone)
	{
		char buf[256];
		int temp;
		size_t len;

		len = sizeof(temp);
		snprintf(buf, sizeof(buf), ACPI_TEMP, zone);
		if (sysctlbyname(buf, &temp, &len, NULL, 0) < 0
				|| !len)
			return NULL;

		/* decikelvin to celsius */
		return bprintf("%ld", lround((temp - 2731) / 10.0));
	}
#endif

/*
 * Stub for the proprietary ciscan_monitor implementation.
 *
 * The GPL_GT-BN96X_3.0.0.6.102.42033 tarball enables RTCONFIG_CISCAN_MONITOR
 * for UI4 + BCMWL6 builds but does not include ciscan_monitor.o or its source.
 * Keep the build/link working until a matching prebuilt object is available.
 */
#include "rc.h"

#ifdef RTCONFIG_CISCAN_MONITOR
int ciscan_monitor_main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;
	return 0;
}

void start_ciscan_monitor(void)
{
}

void stop_ciscan_monitor(void)
{
}
#endif

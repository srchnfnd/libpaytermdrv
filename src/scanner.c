#include <sys/ioctl.h>
#include <stdio.h>

#include "payterm/drv/driver.h"

#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif

int scanner_trig_on()
{
#ifdef BOARD_CLT2300
	return CAT_DRV_NOTSUPPORT;
#else
	int ret, control = 1;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_TRIGGER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int scanner_trig_off()
{
#ifdef BOARD_CLT2300
	return CAT_DRV_NOTSUPPORT;
#else
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_TRIGGER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int scanner_power_on()
{
#ifdef BOARD_CLT2300
	return CAT_DRV_NOTSUPPORT;
#else
	int ret, control = 1;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_POWER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int scanner_power_off()
{
#ifdef BOARD_CLT2300
	return CAT_DRV_NOTSUPPORT;
#else
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_POWER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

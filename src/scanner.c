#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

int scanner_trig_on()
{
	int ret, control = 1;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_TRIGGER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
}

int scanner_trig_off()
{
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_TRIGGER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
}

int scanner_power_on()
{
	int ret, control = 1;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_POWER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
}

int scanner_power_off()
{
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_POWER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
}

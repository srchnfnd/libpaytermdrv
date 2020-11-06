#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

int scanner_trig_on()
{
#if defined(BOARD_ZE6350)
	int ret, control = 1;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_TRIGGER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	return CAT_DRV_NOTSUPPORT;
#endif
}

int scanner_trig_off()
{
#if defined(BOARD_ZE6350)
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;
	ret = ioctl(fd, CTRL_BAR_TRIGGER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	return CAT_DRV_NOTSUPPORT;
#endif
}

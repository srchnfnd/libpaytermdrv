#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

int power_off(void)
{
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_CAT_POWER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
}

int power_reset(void)
{
	int ret;
#ifdef DRV_SYSTEM_MONITOR
	int reboot_time_sec = 1;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_MON_REBOOT, &reboot_time_sec);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
#if 1
	ret = driver_system_call("reboot");
#else
	ret = system("reboot");
#endif

	return ret;
#endif
}

void power_suspend(void)
{
	lcd_backlight_onoff(0);

	// lte(cdma/gsm) sleep mode enable
	// emv-l1(icc) power off
	power_onoff_device(DEV_ID_ICC, 0);

	driver_system_call("echo mem > /sys/power/state");

	// lte(cdma/gsm) sleep mode disable
	// emv-l1(icc) power on
	power_onoff_device(DEV_ID_ICC, 1);

	lcd_backlight_onoff(1);
}

int power_onoff_device(int dev_id, int onoff)
{
	int ret = 0, control = onoff;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	switch(dev_id)
	{
	case DEV_ID_LTE:		//	0
	case DEV_ID_CDMA:		//	0
	case DEV_ID_GSM:		//	0
		if(control) {
			ret = ioctl(fd, CTRL_LTE_ONOFF, &control);
			ret = ioctl(fd, CTRL_LTE_POWER, &control);
		}
		else {
			ret = ioctl(fd, CTRL_LTE_ONOFF, &control);
			ret = ioctl(fd, CTRL_LTE_POWER, &control);
		}
		break;
	case DEV_ID_PSTN:		//	1
		ret = ioctl(fd, CTRL_PSTN_POWER, &control);
		break;
	case DEV_ID_ICC:		//	2
		ret = ioctl(fd, CTRL_ICC_POWER, &control);
		break;
	}

	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
}

int power_reset_device(int dev_id)
{
	if (dev_id == DEV_ID_ICC)
	{
		if (driver_get_pcb_version() > 3)
		{
			int fd = driver_get_file_descriptor();

			if (fd < 0)
				return CAT_DRV_FAILURE;

			ioctl(fd, CTRL_ICC_RESET);

			return CAT_DRV_SUCCESS;
		}
	}
	return CAT_DRV_NOTSUPPORT;
}

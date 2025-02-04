#include <sys/ioctl.h>
#include <stdio.h>
#include <unistd.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif

int power_off(void)
{
#ifdef BOARD_CLT2300
	ioctl(driver_get_file_descriptor(DRIVER_FD_GPIO),CTRL_GPIO_CAT_OFF,NULL);
	return CAT_DRV_SUCCESS;
#else
	int ret, control = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_CAT_POWER, &control);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int power_reset(void)
{
#ifdef BOARD_CLT2300
	driver_system_call("reboot");
	return CAT_DRV_FAILURE;
#else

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

#endif
}

static PowerSuspendCallback suspend_callback = NULL;

void power_suspend_callback_set(PowerSuspendCallback cb)
{
  suspend_callback = cb;
}

void power_suspend_callback_unset(PowerSuspendCallback cb)
{
  (void)cb;
  // 일단은 한 개만 등록/해제 가능
  suspend_callback = NULL;
}

void power_suspend(void)
{
#ifdef BOARD_CLT2300
//	int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
//	if(fd > -1)
//		ioctl(fd, CTRL_GPIO_LTE_SLEEP_ON, NULL);
  if(suspend_callback)
    suspend_callback(1);
  int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
  ioctl(fd,CTRL_GPIO_LTE_SLEEP_ON,NULL);
  sleep(1);
	driver_system_call("echo mem > /sys/power/state");
	sleep(1);
  ioctl(fd,CTRL_GPIO_LTE_SLEEP_OFF,NULL);
	if(suspend_callback)
	  suspend_callback(0);
//	if(fd > -1)
//		ioctl(fd, CTRL_GPIO_LTE_SLEEP_ON, NULL);
	return;
#else
	lcd_backlight_onoff(0);

	// lte(cdma/gsm) sleep mode enable
	// emv-l1(icc) power off
	power_onoff_device(DEV_ID_ICC, 0);

	driver_system_call("echo mem > /sys/power/state");

	// lte(cdma/gsm) sleep mode disable
	// emv-l1(icc) power on
	power_onoff_device(DEV_ID_ICC, 1);

	lcd_backlight_onoff(1);
#endif
}

int power_onoff_device(int dev_id, int onoff)
{
#ifdef BOARD_CLT2300
	switch(dev_id)
	{
	case DEV_ID_LTE:
	{
		int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
		if( onoff == 1 ) {
		  ioctl(fd, CTRL_GPIO_LTE_POWER_ENABLE, NULL);
		  sleep(1);
			ioctl(fd, CTRL_GPIO_LTE_PWR_KEY_ON, NULL);
		} else {
			ioctl(fd, CTRL_GPIO_LTE_PWR_KEY_OFF, NULL);
			sleep(2);
			ioctl(fd, CTRL_GPIO_LTE_POWER_DISABLE, NULL);
		}

		return CAT_DRV_FAILURE;
	}
		break;
	case DEV_ID_ICC:
	{
		int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
		if(onoff == 1) //XXX: 시원은 반대인 것들이 많음
			ioctl(fd,CTRL_GPIO_ALCOR_RESET_OFF,NULL);
		else
			ioctl(fd,CTRL_GPIO_ALCOR_RESET_ON,NULL);

		return CAT_DRV_SUCCESS;
	}
		break;
	default:
		fprintf(stderr, "%s: not yet implemented!\n", __func__);
		break;
	}
	return CAT_DRV_FAILURE;
#else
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
#endif
}

int power_reset_device(int dev_id)
{
#ifdef BOARD_CLT2300
	if(dev_id == DEV_ID_ICC)
	{
		power_onoff_device(DEV_ID_ICC, 1);
		power_onoff_device(DEV_ID_ICC, 0);
		usleep(10*1000);
		power_onoff_device(DEV_ID_ICC, 1);
		return CAT_DRV_SUCCESS;
	}
	return CAT_DRV_NOTSUPPORT;
#else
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
#endif
}

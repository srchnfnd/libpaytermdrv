#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif

static int driver_lcd_brightness = 80;

int lcd_set_brightness(int brightness)
{
#ifdef BOARD_CLT2300
	brightness /= 10;
	if(brightness < 0 || brightness > 10) brightness = 10;
	if(brightness > 0) driver_lcd_brightness = brightness;
	driver_system_call("echo %d > /sys/class/backlight/backlight/brightness", brightness);
	return CAT_DRV_SUCCESS;
#else
	FILE *fp;
	int val, percent = brightness;
	int max = 200, min = 0, range;
	char buf[128];

	chmod(LCD_BRIGHTNESS_MAX_FILE, 644);
	fp = fopen(LCD_BRIGHTNESS_MAX_FILE, "r");
	if(fp == NULL)
	{
		return CAT_DRV_FAILURE;
	}

	memset(buf, 0, sizeof(buf));
	fgets(buf, 8, fp);
	fclose(fp);

	max = atoi(buf);
	range = max - min;

	if(percent < 0) percent = 0;
	else
	if(percent > 100) percent = 100;

	val = (percent * range) / 100 + min;
	if(brightness > 0) driver_lcd_brightness = val;

#if 1
	driver_system_call("echo %d > %s", val, LCD_BRIGHTNESS_FILE);
	driver_system_call("echo %d > %s", val, LCD_BRIGHTNESS_FILE);
#else
	sprintf(buf, "echo %d > %s", val, LCD_BRIGHTNESS_FILE);
	system(buf);
	system(buf);
#endif
	return CAT_DRV_SUCCESS;
#endif
}

int lcd_backlight_onoff(int onoff)
{
	int ret;
#ifdef BOARD_CLT2300
	ret = lcd_set_brightness((onoff == 0) ? 0 : driver_lcd_brightness * 10);
#else
	ret = lcd_set_brightness((onoff == 0) ? 0 : driver_lcd_brightness);
#endif
	return ret;
}

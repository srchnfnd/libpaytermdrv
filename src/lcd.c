#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

#if !defined(BOARD_ZE1430)
static int driver_lcd_angle = 0;
#endif
static int driver_lcd_brightness = 80;

int lcd_flip(int flip)
{
#if !defined(BOARD_ZE1430)
	int ret;
	char *lcdfb_env;
	static int lcd_fd = -1;

	if(lcd_fd < 0)
	{
		lcdfb_env = getenv(DEFAULT_LCDENV);
		if(lcdfb_env)
		{
			lcd_fd = open(lcdfb_env, DRV_FILE_OPTION);
		}

		if(lcd_fd < 0)
		{
			lcd_fd = open(DEFAULT_LCDDEV, DRV_FILE_OPTION);
		}

		if(lcd_fd < 0)
		{
			return CAT_DRV_FAILURE;
		}
	}

	if(flip == 1) driver_lcd_angle = 180;
	else driver_lcd_angle = 0;

	ret = ioctl(lcd_fd, 0x4655, &driver_lcd_angle);
	close(lcd_fd);

	if(ret != 0 ) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	(void)flip;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int lcd_is_flipped(void)
{
#if !defined(BOARD_ZE1430)
	if(driver_lcd_angle == 180) return 1;

	return 0;
#else
	return CAT_DRV_NOTSUPPORT;
#endif
}

int lcd_set_brightness(int brightness)
{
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
}

int lcd_backlight_onoff(int onoff)
{
	int ret;

	ret = lcd_set_brightness((onoff == 0) ? 0 : driver_lcd_brightness);

	return ret;
}

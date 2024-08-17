#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/ioctl.h>
#include <sys/times.h>
#include <linux/rtc.h>
#include <linux/watchdog.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#include <linux/input.h>
#else
#include "driver_ioctl.h"
#endif

#define bcd_to_decimal(b)	(((b) & 0xf) + 10 * (((b) >> 4) & 0xf))
#define decimal_to_bcd(b)	((((b) / 10) << 4) | ((b) % 10))

int misc_ifd_check_contacted(void)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
	int ret;
	ret = ioctl(fd,CTRL_GPIO_GET_ICCCARD_DET,NULL);

	if(ret) {
		ret = 0;
	} else {
		usleep(1000);
		ret = 1;
	}

	return ret;
#else
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_ICC_GET_INS, &value);
	if(ret != 0 || value < 0) return CAT_DRV_FAILURE;

	if(value == 0) return 1;	// Active Low
	return 0;
#endif
}

int misc_select_sam_slot(int slot)
{
#ifdef BOARD_CLT2300
	(void)slot;
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
	return CAT_DRV_FAILURE;
#else
	int ret;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_ICC_SEL_SLOT, &slot);
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int misc_num_sam_slots(void)
{
#ifdef BOARD_CLT2300
	fprintf(stderr, "%s: not yet implemented!\n", __func__);
	return 0;
#else
	int ret, max_channel;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_ICC_GET_MAX_SLOTS, &max_channel);
	if(ret != 0) return CAT_DRV_FAILURE;

	return max_channel;
#endif
}

#define CASHDAW_MIN_WIDTH	10
#define CASHDAW_MAX_WIDTH	300

void misc_cashdrawer_open(int width)
{
#ifdef BOARD_CLT2300
	(void)width;
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
	return;
#else
	int pulse_width = width;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return;

	if(pulse_width < CASHDAW_MIN_WIDTH)
		pulse_width = CASHDAW_MIN_WIDTH;
	else
	if(pulse_width > CASHDAW_MAX_WIDTH)
		pulse_width = CASHDAW_MAX_WIDTH;

	ioctl(fd, CTRL_CASHDRAWER_OPEN, &pulse_width);
#endif
}

int keypad_backlight_onoff(int sel, int onoff)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
	if (sel == LED_KEY_ALL)
	{
		if (onoff)
			ioctl (fd, CTRL_GPIO_KEY_BL_ON, NULL);
		else
			ioctl (fd, CTRL_GPIO_KEY_BL_OFF, NULL);
		return CAT_DRV_SUCCESS;
	}

	return CAT_DRV_NOTSUPPORT;
#else
	int ret = -1, control = onoff;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	switch(sel)
	{
	case LED_KEY_ALL:
		ret = ioctl(fd, CTRL_LED_KEY, &control);
		if(ret != 0) break;
		ret = ioctl(fd, CTRL_LED_INPUT, &control);
		if(ret != 0) break;
		ret = ioctl(fd, CTRL_LED_END, &control);
		break;
	case LED_KEY_ENTER:
		ret = ioctl(fd, CTRL_LED_INPUT, &control);
		break;
	case LED_KEY_END:
		ret = ioctl(fd, CTRL_LED_END, &control);
		break;
	}
	if(ret != 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int misc_rtc_get(char *buff, int buffsize)
{
	int fd, len;
	struct tm tm;
	char datetime[32];

	fd = open("/dev/rtc", O_RDWR);
	if(fd < 0)
	{
		fd = open("/dev/rtc0", O_RDWR);
		if(fd < 0)
		{
			return CAT_DRV_FAILURE;
		}
	}

	ioctl(fd, RTC_RD_TIME, &tm);
	close(fd);

	memset(buff, 0, buffsize);

	if(tm.tm_year > 99)
		tm.tm_year -= 100;

	if(tm.tm_wday < 0 || tm.tm_wday > 6) tm.tm_wday = 0;

	sprintf(datetime, "%02d%02d%02d%02d%02d%02d%d",
		tm.tm_year, tm.tm_mon + 1, tm.tm_mday,
		tm.tm_hour, tm.tm_min, tm.tm_sec, tm.tm_wday);
	len = strlen(datetime);
	if(len > buffsize) len = buffsize;

	memcpy(buff, datetime, len);

	return CAT_DRV_SUCCESS;
}

int misc_rtc_set(const char *buff)
{
	int fd, ret;
	time_t c_time;
	struct tm tm;
	char *datetime = (char *)buff, rtc[8];

	fd = open("/dev/rtc", O_RDWR);
	if(fd < 0)
	{
		fd = open("/dev/rtc0", O_RDWR);
		if(fd < 0)
		{
			return CAT_DRV_FAILURE;
		}
	}

	rtc[5] = (datetime[0] - 0x30) << 4;
	rtc[5] = rtc[5] | (datetime[1] - 0x30);
	rtc[4] = (datetime[2] - 0x30) << 4;
	rtc[4] = rtc[4] | (datetime[3] - 0x30);
	rtc[3] = (datetime[4] - 0x30) << 4;
	rtc[3] = rtc[3] | (datetime[5] - 0x30);
	rtc[2] = (datetime[6] - 0x30) << 4;
	rtc[2] = rtc[2] | (datetime[7] - 0x30);
	rtc[1] = (datetime[8] - 0x30) << 4;
	rtc[1] = rtc[1] | (datetime[9] - 0x30);
	rtc[0] = (datetime[10] - 0x30) << 4;
	rtc[0] = rtc[0] | (datetime[11] - 0x30);

	tm.tm_year = bcd_to_decimal(rtc[5]);
	tm.tm_mon  = bcd_to_decimal(rtc[4]) - 1;
	tm.tm_mday = bcd_to_decimal(rtc[3]);
	tm.tm_hour = bcd_to_decimal(rtc[2]);
	tm.tm_min  = bcd_to_decimal(rtc[1]);
	tm.tm_sec  = bcd_to_decimal(rtc[0]);

	tm.tm_year += 100;
	ret = ioctl(fd, RTC_SET_TIME, &tm);
	close(fd);

	c_time = mktime(&tm);
	ret = stime(&c_time);

	if(ret != 0)
	{
		return CAT_DRV_FAILURE;
	}

	return CAT_DRV_SUCCESS;
}

int misc_adc_read(int ch)
{
#ifdef BOARD_CLT2300
	fprintf(stderr, "%s: not yet implemented!\n", __func__);
	return 0;
#else
	FILE *fp;
	int value;
	char buff[16];
	char adc_fname[128];

	memset(buff, 0, sizeof(buff));

	if(ch == 0)
	{
		sprintf(adc_fname, "/sys/bus/iio/devices/iio:device0/in_voltage%d_raw", ch);
//		sprintf(adc_fname, "/sys/class/power_supply/NUC970 Battery(ADC)/present");
//		sprintf(adc_fname, "/sys/class/power_supply/NUC970 Battery(ADC)/voltage_now");
//		sprintf(adc_fname, "/sys/class/power_supply/NUC970 Battery(ADC)/authentic");
	}
	else
	{
		sprintf(adc_fname, "/sys/bus/iio/devices/iio:device0/in_voltage%d_raw", ch);
	}

	fp = fopen(adc_fname, "rt");
	if(fp == NULL)
	{
		return -1;
	}
	fread(buff, 5, 1, fp);
	fclose(fp);

	value = atoi(buff);

	//if(ch == 0) driver_printf("%s(%d) %d %03x\n", __func__, ch, value, value);

	return value;
#endif
}

#ifndef BOARD_CLT2300
#define DEFAULT_ICCENV			"CAT_IFD_EVENT_DEV"

#define DEFAULT_ICCDEV			"/dev/input/event4"
#include <linux/input.h>
#endif

static int driver_ifd_event_fd = -1;
int misc_ifd_get_contact_event_fd()
{
#ifdef BOARD_CLT2300
	driver_ifd_event_fd = driver_get_file_descriptor(DRIVER_FD_ICC_EVT);
	return driver_ifd_event_fd;
#else
	char *env;
	if(driver_ifd_event_fd < 0)
	{
		env = getenv(DEFAULT_ICCENV);
		if(env)
		{
			driver_ifd_event_fd = open(env, DRV_FILE_OPTION);
		}
		if(driver_ifd_event_fd < 0)
		{
			driver_ifd_event_fd = open(DEFAULT_ICCDEV, DRV_FILE_OPTION);
		}

		if(driver_ifd_event_fd < 0)
		{
			driver_ifd_event_fd = -1;
		}
	}

	return driver_ifd_event_fd;
#endif
}

int misc_ifd_read_contact_event(int event_fd, int *status)
{
	int ret;
	struct input_event ev;
	struct timeval tout;
	fd_set read_fds;
	int success = 0;
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_ICC_EVT);
#else
	int fd = driver_get_file_descriptor();
#endif
	if(fd < 0) return CAT_DRV_FAILURE;

	while (1)
	{
		FD_ZERO(&read_fds);
		FD_SET(event_fd, &read_fds);

		tout.tv_sec = 0;
		tout.tv_usec = 1000;

		ret = select(event_fd + 1, &read_fds, NULL, NULL, &tout);
		if (ret <= 0)
			break;

		if (FD_ISSET(event_fd, &read_fds))
		{
			memset(&ev, 0, sizeof(ev));
			ret = read(event_fd, (char *) &ev, sizeof(ev));
			if (ret <= 0)
				break;
			else
			{
				if(ev.type == EV_MSC)
				{
					if (status)
						*status = ev.value;
					success = 1;
				}
			}
		}
	}

	if(success)
		return CAT_DRV_SUCCESS;

	return CAT_DRV_FAILURE;
}

static int wd_fd = -1;
static int wd_enabled = 0;
int misc_watchdog_open(void)
{
#ifdef BOARD_CLT2300
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
	return 0;
#else
	if (wd_fd == -1)
	{
		fprintf(stderr, "opening watchdog...\n");
		wd_fd = open("/dev/watchdog", O_WRONLY);
		if (wd_fd == -1)
		{
			fprintf(stderr, "Watchdog device not enabled.\n");
			return 0;
		}
	}

	if (wd_fd != -1)
	{
		fprintf(stderr, "watchdog opened\n");

		int flags = WDIOS_DISABLECARD;
		ioctl(wd_fd, WDIOC_SETOPTIONS, &flags);
		wd_enabled = 0;
	}

	return 1;
#endif
}

void misc_watchdog_keepalive(void)
{
#ifdef BOARD_CLT2300
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
#else
	if (wd_enabled)
	{
		if (wd_fd != -1)
		{
			int dummy;
			ioctl(wd_fd, WDIOC_KEEPALIVE, &dummy);
			//fprintf(stderr, "watchdog keepalive\n");
		}
	}
#endif
}

int misc_watchdog_get_enabled(void)
{
	return wd_enabled;
}

void misc_watchdog_set_enabled(int enable)
{
#ifdef BOARD_CLT2300
	(void)enable;
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
#else
	if (wd_fd != -1)
	{
		if (enable)
		{
			int flags = WDIOS_ENABLECARD;
			ioctl(wd_fd, WDIOC_SETOPTIONS, &flags);
		    int tout = 9;
		    ioctl(wd_fd, WDIOC_SETTIMEOUT, &tout);
		    wd_enabled = 1;
		}
		else
		{
			int flags = WDIOS_DISABLECARD;
			ioctl(wd_fd, WDIOC_SETOPTIONS, &flags);
			wd_enabled = 0;
		}
		// close(wd_fd); 한 번 close하면 그 이후로는 동작 않음

		fprintf(stderr, "watchdog enabled=%d\n", enable);
	}
#endif
}

int misc_set_usb_switch(int module)
{
#ifdef BOARD_CLT2300
	(void)module;
	fprintf(stderr, "%s: not supported by hardware!\n", __func__);
	return CAT_DRV_FAILURE;
#else
	int ret = 0, control = module;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_USB_SW, &control);

	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int misc_get_keydrv_version(char *version, int buff_size)
{
#ifdef BOARD_CLT2300
	if(buff_size > 0)
		version[0] = '\0';
	fprintf(stderr, "%s: not yet implemented!\n", __func__);
	return CAT_DRV_FAILURE;
#else
	int ret;
	int fd = driver_get_file_descriptor();
	char version_temp[32] = {0};

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_KEY_GET_VERSION, version_temp);
	if(ret != 0) return CAT_DRV_FAILURE;

	int len = MIN((unsigned)(buff_size-1), strlen(version_temp));

	memcpy(version, version_temp, len);
	version[len] = '\0';

	if(strlen(version)) return 0;
	else return CAT_DRV_NOTSUPPORT;
#endif
}

int misc_get_prtdrv_version(char *version, int buff_size)
{
#ifdef BOARD_CLT2300
	if (buff_size > 0)
	{
		int fd = driver_get_file_descriptor (DRIVER_FD_PRT);
		char tmp[128] =	{ 0 };
		ioctl (fd, CTRL_PRT_VERSION, tmp);
		strncpy (version, tmp, buff_size);
		version[buff_size - 1] = '\0';
		return 0;
	}
	return CAT_DRV_FAILURE;
#else
	int ret;
	int fd = driver_get_file_descriptor();
	char version_temp[32] = {0};

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_GET_VERSION, version_temp);
	if(ret != 0) return CAT_DRV_FAILURE;

	int len = MIN((unsigned)buff_size-1, strlen(version_temp));

	memcpy(version, version_temp, len);
	version[len] = '\0';

	if(strlen(version)) return 0;
	else return CAT_DRV_NOTSUPPORT;
#endif
}

int misc_get_battery_version(char *version, int buff_size)
{
	if (buff_size > 0)
	{
#ifdef BOARD_CLT2300
		int fd = driver_get_file_descriptor (DRIVER_FD_ADC);
		char tmp[128] =	{ 0 };
		ioctl (fd, ADC_VERSION, tmp);
		strncpy (version, tmp, buff_size);
		version[buff_size - 1] = '\0';
		return 0;
#else
#endif
	}
	return CAT_DRV_FAILURE;
}

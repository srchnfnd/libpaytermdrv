#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/input.h>
#include <errno.h>
#include <stdio.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

typedef struct _PrinterData {
	unsigned int	direction;
	unsigned int	steps;
	unsigned int	height;
	unsigned char	*data;
} PrinterData;

#if !defined(BOARD_ZE1430)
static int driver_prt_event_fd = -1;
static PrinterOptions opt_save;
#endif


#if defined(BOARD_ZE6350)
extern int misc_adc_read(int ch);
#endif

int printer_get_event_fd(void)
{
#if !defined(BOARD_ZE1430)
	char *printer_env;

	if(driver_prt_event_fd < 0)
	{
		printer_env = getenv(DEFAULT_PRTENV);
		if(printer_env)
		{
			driver_prt_event_fd = open(printer_env, DRV_FILE_OPTION);
		}

		if(driver_prt_event_fd < 0)
		{
			driver_prt_event_fd = open(DEFAULT_PRTDEV, DRV_FILE_OPTION);
		}

		if(driver_prt_event_fd < 0)
		{
			driver_prt_event_fd = -1;
		}
	}

	return driver_prt_event_fd;
#else
	return -1;
#endif
}

int printer_get_status(PrinterStatus *st)
{
#if !defined(BOARD_ZE1430)
	int ret;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

#if !defined(BOARD_ZE5300)
	misc_adc_read(2);
#endif

	ret = ioctl(fd, CTRL_PRT_GET_STATUS, &st->error);
	if(ret < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_GET_TEMP, &st->temperature);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	(void)st;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int printer_get_status_event(int event_fd, PrinterStatus *st)
{
#if !defined(BOARD_ZE1430)
	int ret;
	struct input_event ev;
	struct timeval tout;
	fd_set read_fds;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

#if !defined(BOARD_ZE5300)
//	misc_adc_read(2);
#endif

	FD_ZERO(&read_fds);
	FD_SET(event_fd, &read_fds);

	tout.tv_sec = 0;
	tout.tv_usec = 1000;

	ret = select(event_fd + 1, &read_fds, NULL, NULL, &tout);
	if(ret <= 0)
	{
		return CAT_DRV_FAILURE;
	}

	ret = CAT_DRV_FAILURE;

	if(FD_ISSET(event_fd, &read_fds))
	{
		ret = read(event_fd, (char *)&ev, sizeof(struct input_event));
		if(ret < 0)
		{
			ret = CAT_DRV_FAILURE;
		}
		else
		{
			ret = printer_get_status(st);
		}
	}

	return ret;
#else
	(void)event_fd;
	(void)st;
	return -2;
#endif
}

void printer_init_options(PrinterOptions *opt)
{
#if !defined(BOARD_ZE1430)
	int ret;
	int fd = driver_get_file_descriptor();

	memset(&opt_save, 0, sizeof(PrinterOptions));

	opt->speed    = PRN_SPEED_DEFAULT;
	opt->density  = PRN_DENSITY_DEFAULT;
	opt->scale    = PRN_SCALE_DEFAULT;
	opt->linespace= PRN_LINESPACE_DEFAULT;

	if(fd < 0) return;

#if !defined(BOARD_ZE5300)
	misc_adc_read(2);
#endif

	ret = ioctl(fd, CTRL_PRT_FLUSH, NULL);
//	if(ret < 0) return;

	ret = printer_set_options(opt);
	if(ret < 0) return;
#else
	(void)opt;
#endif
}

int printer_set_options(PrinterOptions *opt)
{
#if !defined(BOARD_ZE1430)
	int ret = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

#if defined(BOARD_ZE6350)
	misc_adc_read(2);
#endif

//	driver_printf("speed   = %d -> %d\n", opt_save.speed, opt->speed);
//	driver_printf("density = %d -> %d\n", opt_save.density, opt->density);
//	driver_printf("scale   = %d -> %d\n", opt_save.scale, opt->scale);

	if(opt_save.speed != opt->speed)
	{
		opt_save.speed = opt->speed;

		ret = ioctl(fd, CTRL_PRT_SET_SPEED, &opt_save.speed);
//		if(ret < 0) return CAT_DRV_FAILURE;
	}

	if(opt_save.density != opt->density)
	{
		opt_save.density = opt->density;

		ret = ioctl(fd, CTRL_PRT_SET_DENSITY, &opt_save.density);
//		if(ret < 0) return CAT_DRV_FAILURE;
	}

	if(opt_save.scale != opt->scale)
	{
		opt_save.scale = opt->scale;

		ret = ioctl(fd, CTRL_PRT_SET_SCALE, &opt_save.scale);
//		if(ret < 0) return CAT_DRV_FAILURE;
	}

	if(opt_save.linespace != opt->linespace)
	{
		opt_save.linespace = opt->linespace;
	}

	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	(void)opt;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int printer_move_paper(int direction, int steps)
{
#if !defined(BOARD_ZE1430)
	int ret;
	PrinterData control;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	control.direction = direction;
	control.steps = steps;

	ret = ioctl(fd, CTRL_PRT_LINE_FEED, &control);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	(void)direction;
	(void)steps;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int printer_cut_paper(int mode)
{
#if !defined(BOARD_ZE1430)
	int ret, cut = mode;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_CUT_MODE, &cut);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	(void)mode;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int printer_get_pixel_width(void)
{
#if !defined(BOARD_ZE1430)
	int ret, width;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_GET_WIDTH, &width);
	if(ret < 0) return CAT_DRV_FAILURE;

	return width;
#else
	return 0;
#endif
}

int printer_print_image(unsigned char *data, unsigned int height)
{
#if !defined(BOARD_ZE1430)
	int ret;
	PrinterData image;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	image.data = data;
	image.height = height;

	ret = ioctl(fd, CTRL_PRT_BUFFER_WRITE, &image);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#else
	(void)data;
	(void)height;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int printer_get_cut_margin(void)
{
#if defined(BOARD_ZE6350)
	return 100;
#else
	return 80;
#endif
}

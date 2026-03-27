#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/input.h>
#include <errno.h>
#include <stdio.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
typedef struct _PrinterData {
	unsigned int	direction;
	unsigned int	steps;
	unsigned int	height;
	unsigned char	*data;
} PrinterData;

static int driver_prt_event_fd = -1;
#endif

static PrinterOptions opt_save;

int printer_get_event_fd(void)
{
#ifdef BOARD_CLT2300
	return driver_get_file_descriptor(DRIVER_FD_PRT_EVT);
#else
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
#endif
}

int printer_get_status(PrinterStatus *st)
{
	st->error = 0;
	st->temperature = 0;
#ifdef BOARD_CLT2300
	int result = 0;
	int rc = ioctl (driver_get_file_descriptor (DRIVER_FD_PRT),
					CTRL_PRT_GET_STATUS, &result);
	if (rc > -1)
	{
		union PrtBitField prt;
		prt.Status = (unsigned char) result;

		if (prt.B.Printing)
			st->error |= PRN_ERR_PRINTING;

		if (prt.B.NoPaper == 0)
			st->error |= PRN_ERR_OUT_OF_PAPER;

		if (prt.B.CoverOpen)
			st->error |= PRN_ERR_COVER_OPEN;

		if (prt.B.TempHigh)
			st->error |= PRN_ERR_OVERHEAT;

		if (prt.B.BufferFull)
			st->error |= PRN_ERR_BUFFER_FULL;

		return CAT_DRV_SUCCESS;
	}
	else
	{
		return CAT_DRV_FAILURE;
	}
#else
	int ret;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	misc_adc_read(2);

	ret = ioctl(fd, CTRL_PRT_GET_STATUS, &st->error);
	if(ret < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_GET_TEMP, &st->temperature);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int printer_get_status_event(int event_fd, PrinterStatus *st)
{
	int ret;
	struct input_event ev;
	struct timeval tout;
	fd_set read_fds;

#ifdef BOARD_CLT2300
#else
	int fd = driver_get_file_descriptor();
	if(fd < 0) return CAT_DRV_FAILURE;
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
}

void printer_prepare(void)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);
	fprintf(stderr, "%s: printer power on\n", __func__);
	ioctl(fd, CTRL_PRT_PWR_ON, NULL);
	ioctl(fd, CTRL_PRT_INIT);
	ioctl(fd, CTRL_PRT_FLUSH, NULL);
#endif
}

void printer_release(void)
{
#ifdef BOARD_CLT2300
	fprintf(stderr, "%s: printer power off\n", __func__);
	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);
	ioctl(fd, CTRL_PRT_PWR_OFF, NULL);
#endif
}

void printer_init_options(PrinterOptions *opt)
{
	int ret;
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);
#else
	int fd = driver_get_file_descriptor();
#endif

	memset(&opt_save, 0, sizeof(PrinterOptions));

	opt->speed    = PRN_SPEED_DEFAULT;
	opt->density  = PRN_DENSITY_DEFAULT;
	opt->scale    = PRN_SCALE_DEFAULT;
	opt->linespace= PRN_LINESPACE_DEFAULT;

	if(fd < 0) return;
#ifdef BOARD_CLT2300
#else
	misc_adc_read(2);
#endif

//	if(ret < 0) return;

	ret = printer_set_options(opt);
	if(ret < 0) return;
}

int printer_set_options(PrinterOptions *opt)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);
	if(fd < 0) return CAT_DRV_FAILURE;

	// *6350
	//   speed: 30 ~ 100
	//   density: 40 ~ 100
	// *clt2300
	//   speed: 50 ~ 120
	//   density: 40 ~ 100

	if(opt_save.speed != opt->speed)
	{
		opt_save.speed = opt->speed;
		ioctl(fd, CTRL_PRT_SET_SPEED, &opt_save.speed);
	}

	if(opt_save.density != opt->density)
	{
		opt_save.density = opt->density;
		ioctl(fd, CTRL_PRT_SET_DENSITY, &opt_save.density);
	}
	ioctl(fd, CTRL_PRT_INIT);
	return CAT_DRV_FAILURE;
#else
	int ret = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	misc_adc_read(2);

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
#endif
}

int printer_move_paper(int direction, int steps)
{
#ifdef BOARD_CLT2300
	steps *= 300;
	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);

	if(direction == 0)
		ioctl(fd,  CTRL_PRT_FEED_BACKWARD_CNT, &steps);
	else
		ioctl(fd,  CTRL_PRT_FEED_FOWARD_CNT, &steps);

	usleep(1000);

	return CAT_DRV_SUCCESS;
#else
	int ret;
	PrinterData control;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	control.direction = direction;
	control.steps = steps;

	ret = ioctl(fd, CTRL_PRT_LINE_FEED, &control);
	if(ret < 0) return CAT_DRV_FAILURE;

	usleep(1000);

	return CAT_DRV_SUCCESS;
#endif
}

int printer_cut_paper(int mode)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);
	ioctl(fd, CTRL_PRT_SET_CUTMODE, &mode);
	ioctl(fd, CTRL_PRT_CUT, NULL);
	return CAT_DRV_SUCCESS;
#else
	int ret, cut = mode;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_CUT_MODE, &cut);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int printer_get_pixel_width(void)
{
#ifdef BOARD_CLT2300
	return 384;
#else
	int ret, width;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_PRT_GET_WIDTH, &width);
	if(ret < 0) return CAT_DRV_FAILURE;

	return width;
#endif
}

int printer_print_image(unsigned char *data, unsigned int height)
{
#ifdef BOARD_CLT2300

	int fd = driver_get_file_descriptor(DRIVER_FD_PRT);
	BUF_DATA_Type DataBuf;
	PrinterStatus status;

	int off = 0;
	while(height > 0)
	{
		int lines;

		if(height >= MAX_PLINE)
			lines = MAX_PLINE;
		else
			lines = height;

		memcpy(DataBuf.data, data + off, lines * PRT_MAX_COL);
		DataBuf.lines = lines;
		ioctl(fd, CTRL_PRT_BUFFER_WRITE, &DataBuf);
		off += lines * PRT_MAX_COL;
		height -= lines;

		printer_get_status (&status);
		while (status.error == PRN_ERR_PRINTING && height > 0)
		{
			usleep (20 * 1000);
			printer_get_status (&status);
		}

		if(status.error != PRN_ERR_PRINTING)
		{
			// 기타 에러 = 중단
			return CAT_DRV_FAILURE;
		}
	}

	return CAT_DRV_SUCCESS;
#else
	int ret;
	PrinterData image;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	image.data = data;
	image.height = height;

	ret = ioctl(fd, CTRL_PRT_BUFFER_WRITE, &image);
	if(ret < 0) return CAT_DRV_FAILURE;

	return CAT_DRV_SUCCESS;
#endif
}

int printer_get_cut_margin(void)
{
#ifdef BOARD_CLT2300
	fprintf(stderr, "%s: not yet implemented!\n", __func__);
#endif
	return 100;
}

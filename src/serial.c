#include <fcntl.h>
#include <termios.h>
#include <string.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

int serial_icc_open(void)
{
	int fd = -1;

	fd = open(DEFAULT_SERIAL_ICC, DRV_UART_FILE_OPTION);
	if(fd >= 0)
	{
		serial_config(fd, B38400, CS8, 0, 0);
	}

	return fd;
}

int serial_modem_open(void)
{
#if !defined(BOARD_ZE1430)
	int fd = -1;

	fd = open(DEFAULT_SERIAL_MODEM, DRV_UART_FILE_OPTION);
	if(fd >= 0)
	{
		serial_config(fd, B115200, CS8, 0, 0);
	}

	return fd;
#else
	return -1;
#endif
}

int serial_signpad_open(void)
{
#if !defined(BOARD_ZE1430)
	int fd = -1;

	fd = open(DEFAULT_SERIAL_PINPAD, DRV_UART_FILE_OPTION);
	if(fd >= 0)
	{
		serial_config(fd, B38400, CS8, 0, 0);
	}

	return fd;
#else
	return -1;
#endif
}

int serial_scanner_open(void)
{
#if defined(BOARD_ZE6350)
	int fd = -1;

	fd = open(DEFAULT_SERIAL_SCANNER, DRV_UART_FILE_OPTION);
	if(fd >= 0)
	{
		serial_config(fd, B9600, CS8, 0, 0);
	}

	return fd;
#else
	return -1;
#endif
}

int serial_open(const char *dev_path, unsigned int /*speed_t */ baud, int bits, int parity, int stop)
{
	(void) parity;
	(void) stop;
	int fd = -1;
	fd = open(dev_path, DRV_UART_FILE_OPTION);
	if(fd >= 0)
	{
		serial_config(fd, baud, bits, 0, 0);
	}
	return fd;
}

int serial_config(int fd, int baud, int bits, int parity, int stop)
{
	struct termios newtio;

	if(fd < 0) return CAT_DRV_FAILURE;

	memset(&newtio, 0, sizeof(newtio));

	newtio.c_cflag = baud | bits | parity | CLOCAL | CREAD;
	if(stop)
	{
		newtio.c_cflag |= CSTOPB;
	}

	newtio.c_iflag = 0;
	newtio.c_oflag = 0;
	newtio.c_lflag = 0;

	newtio.c_cc[VSTART] = newtio.c_cc[VSTOP] = 0;
	newtio.c_cc[VMIN] = 0;
	newtio.c_cc[VTIME] = 0;	// 0 = no wait, 1 = 100ms wait(2 = 200ms)

	fcntl(fd, F_SETFL, FASYNC);
	fcntl(fd, F_SETFL, O_NONBLOCK);
	tcsetattr(fd, TCSANOW, &newtio);

	tcflush(fd, TCIFLUSH);

	return CAT_DRV_SUCCESS;
}

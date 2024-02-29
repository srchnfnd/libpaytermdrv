/*
 * nfc.c
 *
 *  Created on: Feb 12, 2024
 *      Author: yhkim
 */

#include <stdint.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <linux/spi/spidev.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif

#define NFC_SPI_SPEED_HZ		6000000

#define	GPIO_LOW		0
#define	GPIO_HIGH 		1
#define NFC_BUSY		GPIO_HIGH
#define NFC_READY		GPIO_LOW
#define SPI_IOC_NFC_RESET		_IOW(SPI_IOC_MAGIC, 50, __u32)
#define SPI_IOC_NFC_RDBUSY		_IOR(SPI_IOC_MAGIC, 51, __u32)
#define SPI_IOC_NFC_RDIRQ		_IOR(SPI_IOC_MAGIC, 52, __u32)

int nfc_spi_init()
{
#ifdef BOARD_CLT2300
	int ret = 0;
	uint8_t bits = 8;
	uint32_t speed = NFC_SPI_SPEED_HZ;

	int fd = driver_get_file_descriptor(DRIVER_FD_NFC);

	/*
	 * bits per word
	 */
	ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
	if (ret == -1)
		driver_printf("can't set bits per word\n");

	ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &bits);
	if (ret == -1)
		driver_printf("can't get bits per word\n");

	/*
	 * max speed hz
	 */
	ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
	if (ret == -1)
		driver_printf("can't set max speed hz\n");

	ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed);
	if (ret == -1)
		driver_printf("can't get max speed hz\n");

	driver_printf("bits per word: %d\n", bits);
	driver_printf("max speed: %d Hz (%d KHz)\n", speed, speed/1000);

	return CAT_DRV_SUCCESS;
#else
	return CAT_DRV_NOTSUPPORT;
#endif
}

int nfc_spi_reset()
{
#ifdef BOARD_CLT2300
	int ret = 0;
	uint32_t val = 0;

	int fd = driver_get_file_descriptor(DRIVER_FD_NFC);

	ret = ioctl(fd, SPI_IOC_NFC_RESET, &val);
	if (ret == -1)
		driver_printf("can't set Reset Low\n");
	usleep(5000);

	val = 1;
	ret = ioctl(fd, SPI_IOC_NFC_RESET, &val);
	if (ret == -1)
		driver_printf("can't set Reset High\n");
	usleep(5000);

	return CAT_DRV_SUCCESS;
#else
	return CAT_DRV_NOTSUPPORT;
#endif
}

int nfc_spi_read(char *buff, int len)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_NFC);
	return read(fd, buff, len);
#else
	(void)buff;
	(void)len;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int nfc_spi_write(char *buff, int len)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_NFC);
	return write(fd, buff, len);
#else
	(void)buff;
	(void)len;
	return CAT_DRV_NOTSUPPORT;
#endif
}

int nfc_spi_is_busy(void)
{
#ifdef BOARD_CLT2300
	int ret = -1;
	uint32_t val = 0;

	int fd = driver_get_file_descriptor(DRIVER_FD_NFC);

	ret = ioctl(fd, SPI_IOC_NFC_RDBUSY, &val);
	if (ret == -1)
		driver_printf("can't get busy status\n");

	if(val == NFC_BUSY)
		return 1;
	else
		return 0;
#else
	return 0;
#endif
}

int nfc_spi_is_irq(void)
{
#ifdef BOARD_CLT2300
	int ret;
	uint32_t gpio = GPIO_LOW;

	int fd = driver_get_file_descriptor(DRIVER_FD_NFC);

	ret = ioctl(fd, SPI_IOC_NFC_RDIRQ, &gpio);
	if (ret == -1)
		driver_printf("can't get irq status\n");

	if(gpio == GPIO_HIGH)
		return 1;
	else
		return 0;
#else
	return 0;
#endif
}

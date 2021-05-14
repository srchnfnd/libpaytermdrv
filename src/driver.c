#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/ioctl.h>
#include <regex.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"
#ifdef USE_SPAWN
// libpayterm쪽의 spawn.h에서 가져옴
int spawn_init(void);
void spawn_sync(char *cmdline, int shell, char **std_output, int *output_len);
#endif

static int driver_fd = -1;

int driver_init(void)
{
#ifdef USE_SPAWN
	spawn_init();
#endif

	if(driver_fd < 0)
	{
		driver_fd = open(CAT_DRIVER_PATH, DRV_FILE_OPTION);
		if(driver_fd < 0)
		{
			driver_printf("Failed to open %s(%d) : errno %s(%d)\r\n",
				CAT_DRIVER_PATH, driver_fd, strerror(errno), errno);
			return CAT_DRV_FAILURE;
		}

//		fcntl(driver_fd, F_SETFD, fcntl(driver_fd, F_GETFD) | FD_CLOEXEC);
//		driver_printf("%s(%s:%d)\r\n", __func__, CAT_DRIVER_PATH, driver_fd);
	}

	return CAT_DRV_SUCCESS;
}

int driver_get_version(ZecModel *zec_model, int *pcb_ver, int *drv_ver)
{
	char version[128] = {0};
	int ret = 0;
	regex_t regex;
	const int nmatch = 4;
	regmatch_t pmatch[4];
	const char * pattern = "(^[0-9A-Za-z]+) v([0-9]{1}).([0-9]*)";

	ret = ioctl(driver_fd, CTRL_GET_VERSION, &version);
	if(ret != 0)
	{
		return CAT_DRV_FAILURE;
	}

	ret = regcomp(&regex, pattern, REG_EXTENDED);
	if (ret != 0)
	{
		return CAT_DRV_FAILURE;
	}

	ret = regexec(&regex, version, nmatch, pmatch, 0);
	if (ret != 0)
	{
		regfree(&regex);
		return CAT_DRV_FAILURE;
	}
	else
	{
		// 모델 구분
		char model_loc[32] = {0};
		strncpy(model_loc, &version[pmatch[1].rm_so],
				pmatch[1].rm_eo - pmatch[1].rm_so);

		if (strncmp(model_loc, "ZE6350", 6) == 0)
		{
			*zec_model = ZE6350;
		}
		else if (strncmp(model_loc, "ZE7240", 6) == 0)
		{
			*zec_model = ZE7240;
		}

		// PCB 버전
		char pcb_ver_loc[4] = {0};
		strncpy(pcb_ver_loc, &version[pmatch[2].rm_so],
				pmatch[2].rm_eo - pmatch[2].rm_so);

		*pcb_ver = atoi(pcb_ver_loc);

		// 드라이버 버전
		char drv_ver_loc[4] = {0};
		strncpy(drv_ver_loc, &version[pmatch[3].rm_so],
				pmatch[3].rm_eo - pmatch[3].rm_so);
		*drv_ver = atoi(drv_ver_loc);

		regfree(&regex);
		return CAT_DRV_SUCCESS;
	}
}

//int driver_get_option(unsigned int *option, int option_no)
//{
//	int ret;
//	unsigned int value = option_no;
//
//	ret = ioctl(driver_fd, CTRL_GET_OPTIONS, &value);
//	if(ret != 0)
//	{
//		return CAT_DRV_FAILURE;
//	}
//
//	*option = value;
//
//	return CAT_DRV_SUCCESS;
//}

/*---------------------------------------------------------------------------*/
int driver_get_file_descriptor(void)
{
	return driver_fd;
}

int driver_get_pcb_version(void)
{
	static int driver_pcb_version = -1;

	if (driver_pcb_version < 0)
	{
		ZecModel model;
		int pcb_ver, drv_ver;

		if (driver_get_version(&model, &pcb_ver, &drv_ver)
				== CAT_DRV_SUCCESS)
		{
			driver_pcb_version = pcb_ver;
		}
	}

	return driver_pcb_version;
}

int driver_printf(const char *format, ...)
{
    va_list ap;
    char str[1024];

    va_start(ap, format);
    vsprintf(str, format, ap);
    va_end(ap);

	fprintf(stderr, "%s", str);

	return 0;
}

int drv_strlen(const char *buff)
{
	int len = 0;

	while(*buff)
	{
		if(*buff++ == 0x0a) len = 0;
		else len++;
	}

	return len;
}

void driver_dump(const char *title, void *buff, int len)
{
	char temp[128];
	unsigned char *data = (unsigned char *)buff;
	int i, j, p = 7;

	if(strlen(title))
	{
		sprintf(temp, "%s(%3d): ", title, len);
		p = drv_strlen(temp);
	}
	else
	{
		sprintf(temp, "(%3d): ", len);
		p = drv_strlen(temp);
	}
	driver_printf("%s", temp);

	for(i = 0; i < len; i += 16)
	{
		if(i > 0)
		{
			driver_printf("\n");
			for(j = 0; j < p; j++)
				driver_printf(" ");
		}
		for(j = i; j < (i+16); j++)
		{
			if(j < len) driver_printf("%02X ", data[j]);
			else driver_printf("   ");
		}
		driver_printf("  ");
		for(j = i; j < (i+16); j++)
		{
			if(j < len) driver_printf("%c", (data[j] >= 0x20) ? data[j] : '.');
			else driver_printf(" ");
		}
		driver_printf(" ");
	}
	driver_printf("\n");
}

int driver_system_call(const char *format, ...)
{
    va_list ap;
    char cmd[256];

    va_start(ap, format);
    vsprintf(cmd, format, ap);
    va_end(ap);

	driver_printf("***>%s\n", cmd);
#ifdef USE_SPAWN
	char *output;
	int output_len;
	spawn_sync(cmd, 1, &output, &output_len);
	if(output_len)
	{
		fwrite(output, 1, output_len, stdout);
		free(output);
	}
#else
	system(cmd);
#endif

	return 0;
}
//
//int driver_get_hwoption(unsigned int *option)
//{
//#if defined (BOARD_ZE1430)
//	int ret;
//	unsigned int value;
//
//	ret = ioctl(driver_fd, CTRL_GET_HW_VER, &value);
//	if(ret != 0)
//	{
//		return CAT_DRV_FAILURE;
//	}
//
//	*option = value;
//
//	return CAT_DRV_SUCCESS;
//#else
//	(void)option;
//	return CAT_DRV_NOTSUPPORT;
//#endif
//}


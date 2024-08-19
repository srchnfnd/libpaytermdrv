#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/ioctl.h>
#include <regex.h>
#include <unistd.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif

#ifdef USE_SPAWN
int spawn_init(void);
#endif

#ifdef BOARD_CLT2300
static int  driver_fd[DRIVER_FD_NUM] = {-1};
static int find_input_dev_no_by_name(const char *name);
#else
static int driver_fd = -1;
#endif

int driver_init(void)
{
#ifdef USE_SPAWN
	spawn_init();
#endif

#ifdef BOARD_CLT2300
	if(driver_fd[DRIVER_FD_GPIO] == -1)
	{
		int i=0;
		for(i = 0; i < DRIVER_FD_NUM; i++)
		{
			driver_fd[i] = -1;
		}

		int fd = open(GPIO_DEV_PATH, DRV_FILE_OPTION);
		if(fd < 0)
		{
			driver_printf("Failed to open %s\n", GPIO_DEV_PATH);
			return CAT_DRV_FAILURE;
		}

		ioctl(fd,CTRL_GPIO_CAT_ON,NULL);

		driver_fd[DRIVER_FD_GPIO] = fd;

	}

	if(driver_fd[DRIVER_FD_ADC] == -1)
	{
		int fd = open(CHKBAT_DEV_PATH, O_RDWR);
		if(fd < 0)
		{
			driver_printf("Failed to open %s\n", CHKBAT_DEV_PATH);
			return CAT_DRV_FAILURE;
		}
		driver_fd[DRIVER_FD_ADC] = fd;
	}

	if(driver_fd[DRIVER_FD_PRT] == -1)
	{
		int fd = open(PRT_DEV_PATH, DRV_FILE_OPTION);
		if(fd < 0)
		{
			driver_printf("Failed to open %s\n", PRT_DEV_PATH);
			return CAT_DRV_FAILURE;
		}
		driver_fd[DRIVER_FD_PRT] = fd;

		ioctl(fd, CTRL_PRT_INIT);
		ioctl(fd, CTRL_PRT_PWR_ON, NULL);
	}

	if(driver_fd[DRIVER_FD_PRT_EVT] == -1)
	{
		int devno = find_input_dev_no_by_name ("event-PRT");
		if (devno < 0)
		{
			driver_printf ("Unable to find \"event-PRT\" device file\n");
			driver_fd[DRIVER_FD_PRT_EVT] = -1;
		}
		else
		{

			char devpath[64];
			snprintf (devpath, sizeof(devpath), "/dev/input/event%d", devno);

			int fd = open (devpath, DRV_FILE_OPTION);
			if (fd < 0)
			{
				driver_printf ("Failed to open %s\n", devpath);
				driver_fd[DRIVER_FD_PRT_EVT] = -1;
			}
			else
			{
				driver_fd[DRIVER_FD_PRT_EVT] = fd;
			}
		}
	}

	if(driver_fd[DRIVER_FD_LCD] == -1)
	{
		int fd = open(LCD_DEV_PATH, O_RDWR);
		if(fd < 0)
		{
			driver_printf("Failed to open %s\n", LCD_DEV_PATH);
			return CAT_DRV_FAILURE;
		}
		driver_fd[DRIVER_FD_LCD] = fd;
	}


	if(driver_fd[DRIVER_FD_MSR] == -1)
	{
		int fd = open(MSR_DEV_PATH, O_RDWR);
		if(fd < 0)
		{
			driver_printf("Failed to open %s\n", MSR_DEV_PATH);
			return CAT_DRV_FAILURE;
		}
		driver_fd[DRIVER_FD_MSR] = fd;
		ioctl(fd, CTRL_MSR_DEBUG_OFF, NULL);
		ioctl(fd, CTRL_MSR_INIT, NULL);
	}

	if(driver_fd[DRIVER_FD_MSR_EVT] == -1)
	{
		int devno = find_input_dev_no_by_name ("event-MSR");
		if (devno < 0)
		{
			driver_printf ("Unable to find \"event-MSR\" device file\n");
			driver_fd[DRIVER_FD_MSR_EVT] = -1;
			return CAT_DRV_FAILURE;
		}
		else
		{

			char devpath[64];
			snprintf (devpath, sizeof(devpath), "/dev/input/event%d", devno);

			int fd = open (devpath, DRV_FILE_OPTION);
			if (fd < 0)
			{
				driver_printf ("Failed to open %s\n", devpath);
				driver_fd[DRIVER_FD_MSR_EVT] = -1;
				return CAT_DRV_FAILURE;
			}
			else
			{
				driver_fd[DRIVER_FD_MSR_EVT] = fd;
			}
		}
	}

	if (driver_fd[DRIVER_FD_NFC] == -1)
	{

		int fd = open(NFC_IF_DEV_PATH, O_RDWR);
		if (fd < 0)
		{
			driver_printf("Failed to open %s\n", NFC_IF_DEV_PATH);
			driver_fd[DRIVER_FD_NFC] = -1;
			return CAT_DRV_FAILURE;
		}
		else
		{
			driver_fd[DRIVER_FD_NFC] = fd;
		}
	}

	if(driver_fd[DRIVER_FD_ICC_EVT] == -1)
	{
		int devno = find_input_dev_no_by_name ("event-ICC");
		if (devno < 0)
		{
			driver_printf ("Unable to find \"event-ICC\" device file\n");
			driver_fd[DRIVER_FD_ICC_EVT] = -1;
			return CAT_DRV_FAILURE;
		}
		else
		{

			char devpath[64];
			snprintf (devpath, sizeof(devpath), "/dev/input/event%d", devno);

			int fd = open (devpath, DRV_FILE_OPTION);
			if (fd < 0)
			{
				driver_printf ("Failed to open %s\n", devpath);
				driver_fd[DRIVER_FD_ICC_EVT] = -1;
				return CAT_DRV_FAILURE;
			}
			else
			{
				driver_fd[DRIVER_FD_ICC_EVT] = fd;
			}
		}
	}

#else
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
#endif
	return CAT_DRV_SUCCESS;
}

int driver_get_version(ZecModel *zec_model, int *pcb_ver, int *drv_ver)
{
#ifdef BOARD_CLT2300
	*zec_model = CLT2300;
	*pcb_ver = 0;
	*drv_ver = 0;
/*
  	char buf[128];
	memset(buf, 0x00, sizeof(buf));
	int ret = ioctl(driver_fd[DRIVER_FD_GPIO], GPIO_VERSION, &buf);
	if(ret < 0){
		buf[0] = 0; // memcpy(DRIVER_Version,"Version fail",sizeof("Version fail"));
	}
	printf("%s : ret %s\n",__func__,buf);
	*/

	return CAT_DRV_SUCCESS;
#else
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
		else
		{
			*zec_model = INVALID_MODEL;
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
#endif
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
#ifdef BOARD_CLT2300
int driver_get_file_descriptor(DriverFdEnum drv_type)
{
	return driver_fd[drv_type];
}
#else
int driver_get_file_descriptor(void)
{
	return driver_fd;
}
#endif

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

extern void spawn_sync(const char *cmdline, int shell, char **std_output, int *output_len);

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
#ifdef BOARD_CLT2300
static int find_input_dev_no_by_name(const char *name)
{
	FILE *fp = fopen("/proc/bus/input/devices", "r");
	int ret = -1;
	if(fp)
	{
		char buf[8192];
		int interested = 0;
		int nmatch = 0;
		while(fgets(buf, sizeof(buf), fp))
		{
			char needle[2][128];
			if (!interested && sscanf (buf, "N: Name=\"%127[^\"]s", needle[0])
				&& !strcmp (name, needle[0]))
			{
				interested = 1;
			}
			else if (interested)
			{
				if(buf[0] == '\n' || buf[0] == 'I')
				{
					interested = 0;
					continue;
				}

				nmatch = sscanf (buf, "H: Handlers=%127s %127s", needle[0],	needle[1]);
				if (nmatch > 0)
				{
					if (sscanf (needle[nmatch - 1], "event%d", &ret) > 0)
					{
						break;
					}
				}
			}
		}
		fclose(fp);
	}
	return ret;
}
#endif

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/input.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

// Driver에서 Margin이 define되어 driver source 맞춤.
#define MSR_POLL_TRACK1_OK		0x1
#define MSR_POLL_TRACK2_OK		0x2
#define MSR_POLL_TRACK3_OK		0x4
#define MSR_POLL_TRACK_OK_MASK (MSR_POLL_TRACK1_OK | MSR_POLL_TRACK2_OK | MSR_POLL_TRACK3_OK)

#define MSR_POLL_TRACK1_ERR		0x10
#define MSR_POLL_TRACK2_ERR		0x20
#define MSR_POLL_TRACK3_ERR		0x40
#define MSR_POLL_TRACK_ERR_MASK	(MSR_POLL_TRACK1_ERR | MSR_POLL_TRACK2_ERR | MSR_POLL_TRACK3_ERR)

#define TRK_MAX_MARGIN	50
typedef struct
{
	int		track1_status;
	int		track2_status;
	int		track3_status;
	int		track1_len;
	int		track2_len;
	int		track3_len;
	char	track1_data[TRACK1_MAX_LEN + TRK_MAX_MARGIN];
	char	track2_data[TRACK2_MAX_LEN + TRK_MAX_MARGIN];
	char	track3_data[TRACK3_MAX_LEN + TRK_MAX_MARGIN];
} tDriverCardInfo;

static int driver_msr_event_fd = -1;
static int driver_msr_which = MSR_TRACK_2 | MSR_TRACK_3;

int msr_get_event_fd(void)
{
	char *msr_env;

	if(driver_msr_event_fd < 0)
	{
		msr_env = getenv(DEFAULT_MSRENV);
		if(msr_env)
		{
			driver_msr_event_fd = open(msr_env, DRV_FILE_OPTION);
		}

		if(driver_msr_event_fd < 0)
		{
			driver_msr_event_fd = open(DEFAULT_MSRDEV, DRV_FILE_OPTION);
		}

		if(driver_msr_event_fd < 0)
		{
			driver_msr_event_fd = -1;
		}
	}

	return driver_msr_event_fd;
}

int msr_enable(int which)
{
	int ret;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_MSR_INIT, NULL);

	if(which & MSR_TRACK_1) driver_msr_which |= MSR_TRACK_1;
	else driver_msr_which &= ~MSR_TRACK_1;

	if(which & MSR_TRACK_2) driver_msr_which |= MSR_TRACK_2;
	else driver_msr_which &= ~MSR_TRACK_2;

	if(which & MSR_TRACK_3) driver_msr_which |= MSR_TRACK_3;
	else driver_msr_which &= ~MSR_TRACK_3;

	ret = ioctl(fd, CTRL_MSR_ENABLE, NULL);

	return ret;
}

int msr_disable(int which)
{
	int ret = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	if(which & MSR_TRACK_1) driver_msr_which &= ~MSR_TRACK_1;
	if(which & MSR_TRACK_2) driver_msr_which &= ~MSR_TRACK_2;
	if(which & MSR_TRACK_3) driver_msr_which &= ~MSR_TRACK_3;

	if(driver_msr_which == 0)
	{
		ret = ioctl(fd, CTRL_MSR_DISABLE, NULL);
	}

	return ret;
}

int msr_get_enabled_status(void)
{
	return driver_msr_which;
}

int msr_has_data(void)
{
	int flag = 0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return MSR_READING_SYSERR;

	ioctl(fd, CTRL_MSR_POLL, &flag);
	if(!(flag & MSR_POLL_TRACK_OK_MASK) && !(flag & MSR_POLL_TRACK_ERR_MASK))
	{
		return MSR_READING_NONE;
	}
	else
	{
		return MSR_READING_EVENT;
	}
}

int msr_read_event(int event_fd, MsrCardData *data)
{
	int ret;
	struct input_event ev;
	struct timeval tout;
	fd_set read_fds;
	int success = 0;

	int fd = driver_get_file_descriptor();

	if(fd < 0) return MSR_READING_SYSERR;

	while(1)
	{
		FD_ZERO(&read_fds);
		FD_SET(event_fd, &read_fds);

		tout.tv_sec = 0;
		tout.tv_usec = 1000;

		ret = select(event_fd + 1, &read_fds, NULL, NULL, &tout);
		if(ret <= 0)
			break;
		if(FD_ISSET(event_fd, &read_fds))
		{
			ret = read(event_fd, (char *)&ev, sizeof(struct input_event));
			if(ret <= 0)
				break;
			else
			{
				if (ev.type == EV_MSC)
				{
					ret = msr_read(data);
					success = 1;
				}
			}
		}
	}

	if(success)
		return MSR_READING_OK;

	return MSR_READING_NONE;
}

int msr_read(MsrCardData *data)
{
	int ret, flag = 0;
	tDriverCardInfo rdata;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return MSR_READING_SYSERR;

	ret = ioctl(fd, CTRL_MSR_POLL, &flag);
	if(!(flag & MSR_POLL_TRACK_OK_MASK) && !(flag & MSR_POLL_TRACK_ERR_MASK))
	{
		return MSR_READING_NONE;
	}

	ret = ioctl(fd, CTRL_MSR_READ, &rdata);
	if(ret < 0) return MSR_READING_SYSERR;

	flag = MSR_READING_NONE;
	if(driver_msr_which & MSR_TRACK_1)
	{
	 	data->track1_status = rdata.track1_status;
	 	if(rdata.track1_status == MSR_READING_OK)
	 	{
		 	data->track1_len    = rdata.track1_len;
	 		memcpy(data->track1_data, rdata.track1_data, rdata.track1_len);
		}
	 	flag = MSR_READING_EVENT;
	}

	if(driver_msr_which & MSR_TRACK_2)
	{
	 	data->track2_status = rdata.track2_status;
	 	if(rdata.track2_status == MSR_READING_OK)
	 	{
		 	data->track2_len    = rdata.track2_len;
	 		memcpy(data->track2_data, rdata.track2_data, rdata.track2_len);
	 	}
	 	flag |= MSR_READING_EVENT;
	}

	if(driver_msr_which & MSR_TRACK_3)
	{
	 	data->track3_status = rdata.track3_status;
	 	if(rdata.track3_status == MSR_READING_OK)
	 	{
		 	data->track3_len    = rdata.track3_len;
	 		memcpy(data->track3_data, rdata.track3_data, rdata.track3_len);
	 	}
	 	flag |= MSR_READING_EVENT;
	}

	return flag;
}

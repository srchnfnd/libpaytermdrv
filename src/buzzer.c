#include <unistd.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"

static unsigned int buzzer_enable_ = 1;

typedef struct _BuzzerControl {
	unsigned int time;
	unsigned int frequency;
	unsigned int duty_cycle;
} BuzzerControl;

void buzzer_sound(int frequency, int duty_cycle, int time)
{
	BuzzerControl control;

	if(!buzzer_enable_)
		return;

	int fd = driver_get_file_descriptor();

	if(fd < 0) return;

	control.time = time;
	control.frequency = frequency;
	control.duty_cycle = duty_cycle;
	ioctl(fd, CTRL_BUZ_SET_FREQ, &control);
}

void buzzer_enable(int enable)
{
	buzzer_enable_ = enable;
}

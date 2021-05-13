#include <stdio.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#include "driver_ioctl.h"
#include <time.h>

#if defined(BOARD_ZE6350)
extern int misc_adc_read(int ch);
#endif

int battery_is_attached(void)
{
#if defined(BOARD_ZE5300) || defined(BOARD_ZE6350)
	/*
	#ifdef BOARD_ZE5300
		int ret = 1;
	#else
		int ret, value;

		value = misc_adc_read(3);
		ret = (value > 3000) ? 0 : 1;
	#endif
		return ret;
	*/
	return 1;
#else
	return -1;
#endif

}

int battery_is_charging(void)
{
#if !defined(BOARD_ZE1430)
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_GET_CHARGING_STAT, &value);
	if(ret != 0 || value != 1) return 0;

	return 1;	// Charging...
#else
	return -1;
#endif
}

int battery_is_adapter_connected(void)
{
#if !defined(BOARD_ZE1430)
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_GET_ADAPTER_STAT, &value);
	if(ret != 0 || value != 0) return 0;

	return 2;	// Connected.
#else
	return -1;
#endif
}

int charging_ic_st = 0;
int is_charger = 0;
typedef struct timespec tick_time;
tick_time tick_start;
int qc_chg		= 1;

static void
start_ticks(tick_time *start)
{
	/* Set first ticks value */
	clock_gettime(CLOCK_MONOTONIC, start);
}

static unsigned int
get_ticks(tick_time *start)
{
	unsigned int	ticks;
	struct timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	ticks=(now.tv_sec-start->tv_sec)*1000+(now.tv_nsec-start->tv_nsec)/1000000;
	return(ticks);
}

int adapter_or_usb_connected(void)
{
#if !defined(BOARD_ZE1430)
	int ret, value, vbus=0;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	// TODO: 모델별, pcb 버전 별 구분
#if 1
	value = 1;
#else
	ret = ioctl(fd, CTRL_GET_HW_VERSION, &value);
	if(ret != 0) return 0;
#endif

	//USB충전 기능 추가 하면서 001버전으로 올라감. 000버전은 어댑터만 체크.
	if(value > 0)
	{
		ret = ioctl(fd, CTRL_GET_ADAPTER_STAT, &value);
		if(ret == 0 && value == 0) return 2;

		ret = ioctl(fd, CTRL_GET_CHARGING_IC, &value);
		if(ret != 0 || value != 1)
		{
			if(qc_chg == 1)
			{
				charging_ic_st = 0;
				return 0;
			}
		}

		if (charging_ic_st == 0)
		{
			qc_chg = 0;
			ret = ioctl(fd, CTRL_QC_CHG, &qc_chg);
			if(ret != 0) return 0;

			charging_ic_st = 1;
			start_ticks(&tick_start);
			return 1;
		}
		else if(charging_ic_st == 1)
		{
			if(get_ticks(&tick_start) < 500 )
			{
				driver_printf("Time too short! - check fail\n");
				return 1;
			}

			ret = ioctl(fd, CTRL_GET_VBUS, &vbus);
			if(ret != 0)
			{
				driver_printf("Read err(VBUS)!\n");
				return 1;
			}

			qc_chg = 1;
			ret = ioctl(fd, CTRL_QC_CHG, &qc_chg);
			if(ret != 0) return 1;

			if(vbus == 0)
			{
				is_charger = 0;
				charging_ic_st = 2;
				return 0;
			}
			else
			{
				is_charger = 1;
				charging_ic_st = 2;
				return 2;
			}
		}
		else//(charging_ic_st == 2)
		{
			if(is_charger)
				return 2;
			else
				return 0;
		}
	}
	else
	{
		return battery_is_adapter_connected();
	}
#else
	return -1;
#endif
}

int usb_qc_change(int qc_chg)
{
#if !defined(BOARD_ZE1430)
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	// TODO: 모델별, pcb 버전 별 구분
#if 1
	value = 1;
#else
	ret = ioctl(fd, CTRL_GET_HW_VERSION, &value);
	if(ret != 0) return 0;
#endif

	//USB충전 기능 추가 하면서 001버전으로 올라감. 000버전은 어댑터만 체크.
	if(value > 0)
	{
		ret = ioctl(fd, CTRL_QC_CHG, &qc_chg);
		if(ret != 0) return 0;

		return 1;	// Connected.
	}
	else
	{
		return 1;
	}
#else
	return -1;
#endif
}

static int batt_adc_ = 0;

int battery_get_level(void)
{
#if defined(BOARD_ZE1430)
	return -1;
#else
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

#if !defined(BOARD_ZE5300)
	ret = misc_adc_read(0);

	value = (ret < 0) ? 0 : ret;
	value >>= 1;

	//adc 값이 500미만 이면 쓰레기값이라고 보고 에러를 리턴한다.
	if(value < 500)
	{
		//driver_printf("ADC is out of range(%d)\n", value);
		return CAT_DRV_FAILURE;
	}
	batt_adc_ = value;
#else
	ret = ioctl(fd, CTRL_GET_BATTERY, &value);
	if(ret != 0 || value < 0)
	{
		driver_printf("Battery Status - check fail\n");
		return CAT_DRV_FAILURE;
	}
#endif

#if defined(BOARD_ZE6350)

	if (!value)
		return 0;

	// 배터리 모델별로 데이터를 수집하여 기울기와 절편을 구한다음 소스에
	// slope, intercept 고정값으로 넣는다.
	// battery_stats.py참조
	static const float slope = 0.888771146422;
	static const float intercept = -730.611516007;

	//driver_printf("Battery ADC value(%d)\n",value);

	ret = value * slope + intercept;

	if(ret > 100)
		return 100;
	if(ret < 0)
		return 0;
	return ret;
#else
	//driver_printf("%s(%4d)\n", __func__, value);
	for(i = 1; i < 100; i++)
	{
		batt_spend = battery_spend[i];

		if(batt_spend > value)
		{
			charging_state = i;
			break;
		}
	}
	if(i == 100) charging_state = 100;

	return charging_state;
#endif
#endif
}

int battery_get_adc(void)
{
	return batt_adc_;
}


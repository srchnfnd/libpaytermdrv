#include <stdio.h>
#include <sys/ioctl.h>

#include "payterm/drv/driver.h"
#ifdef BOARD_CLT2300
#include "driver_ioctl_clt2300.h"
#else
#include "driver_ioctl.h"
#endif


extern int misc_adc_read(int ch);

#ifdef BOARD_CLT2300
static int apiCHKBAT_getStatus(int *volt, int *adc, int *adaptr);
#endif

int battery_is_charging(void)
{
#ifdef BOARD_CLT2300
	int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
	return (ioctl(fd,CTRL_GPIO_GET_CHARGING_STAT,NULL) > 0);
#else
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_GET_CHARGING_STAT, &value);
	if(ret != 0 || value != 1) return 0;

	return 1;	// Charging...
#endif
}

int battery_is_full(void)
{
#ifdef BOARD_CLT2300
  int fd = driver_get_file_descriptor(DRIVER_FD_GPIO);
  return (ioctl(fd,CTRL_GPIO_GET_ADAPTER_STAT,NULL) > 0);
#else
  fprintf(stderr, "%s: not supported by hardware!\n", __func__);
  return 0;
#endif
}


int battery_is_adapter_connected(void)
{
#ifdef BOARD_CLT2300
  // 만충인 경우 충전중이 아님이 뜨므로 아답터 연결상태를 반영하지 못하여
  // 둘 중 하나가 참이면 아답터 연결로 추정.(25.06.20 나이스 정지연)
	return battery_is_full() || battery_is_charging();
#else
	int ret, value;
	int fd = driver_get_file_descriptor();

	if(fd < 0) return CAT_DRV_FAILURE;

	ret = ioctl(fd, CTRL_GET_ADAPTER_STAT, &value);
	if(ret != 0 || value != 1) return 0;

	return 1;	// Connected.
#endif
}

static int batt_adc_ = 0;

int battery_get_level(void)
{
#ifdef BOARD_CLT2300
	int volt, adc, adaptr;
	int per = apiCHKBAT_getStatus(&volt, &adc, &adaptr);
	return per;
#else
	int ret, value;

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
#endif
}

int battery_get_adc(void)
{
#ifdef BOARD_CLT2300
  // 나이스API에서만 씀. 전압을 리턴.
  int volt, adc, adapter;
  apiCHKBAT_getStatus(&volt, &adc, &adapter);
  return volt;
#else
	return batt_adc_;
#endif
}
#ifdef BOARD_CLT2300
static int apiCHKBAT_getStatus(int *volt, int *adc, int *adaptr)
{
	int ret = 0, i = 0, adc_;
	int percent = 0, adaptor, gap = 0, cQuick;
	float voltage = 0;
	// Terry@20231108 Battery ADC Table Change
	static unsigned short AdcCharge[100] = {
		1989, 2258, 2307, 2337, 2360, 2369, 2372, 2375, 2379, 2382,		// 00 ~ 09
		2388, 2392, 2397, 2401, 2405, 2409, 2413, 2416, 2419, 2421, 	// 10 ~ 19
		2423, 2425, 2427, 2428, 2428, 2430, 2430, 2432, 2434, 2434, 	// 20 ~ 29
		2434, 2435, 2439, 2439, 2440, 2442, 2443, 2445, 2447, 2449, 	// 30 ~ 39
		2451, 2453, 2456, 2458, 2459, 2461, 2464, 2467, 2470, 2473, 	// 40 ~ 49
		2475, 2478, 2482, 2485, 2488, 2491, 2495, 2498, 2503, 2507, 	// 50 ~ 59
		2510, 2514, 2517, 2521, 2526, 2529, 2534, 2538, 2544, 2550, 	// 60 ~ 69
		2557, 2565, 2573, 2581, 2589, 2591, 2591, 2591, 2591, 2591, 	// 70 ~ 79
		2592, 2592, 2592, 2592, 2592, 2593, 2593, 2593, 2593, 2593, 	// 80 ~ 89
		2594, 2594, 2594, 2594, 2594, 2595, 2595, 2595, 2595, 2596, 	// 90 ~ 99
	};

	static unsigned short AdcDischarge[100] = {
		2138, 2182, 2213, 2234, 2246, 2252, 2256, 2259, 2261, 2264,		// 00 ~ 09
		2268, 2272, 2276, 2279, 2283, 2286, 2289, 2293, 2294, 2296,		// 10 ~ 19
		2299, 2300, 2303, 2305, 2307, 2309, 2311, 2313, 2314, 2315,		// 20 ~ 29
		2316, 2317, 2319, 2320, 2321, 2322, 2323, 2324, 2326, 2327,		// 30 ~ 39
		2329, 2331, 2332, 2334, 2336, 2337, 2340, 2341, 2343, 2346,		// 40 ~ 49
		2348, 2351, 2354, 2358, 2361, 2365, 2368, 2373, 2377, 2382,		// 50 ~ 59
		2387, 2391, 2395, 2399, 2404, 2407, 2412, 2415, 2419, 2423,		// 60 ~ 69
		2428, 2430, 2435, 2437, 2440, 2442, 2446, 2450, 2455, 2461,		// 70 ~ 79
		2468, 2475, 2483, 2489, 2495, 2498, 2503, 2507, 2512, 2517,		// 80 ~ 89
		2522, 2528, 2533, 2540, 2546, 2552, 2559, 2566, 2577, 2587,		// 90 ~ 99
	};

	*volt = 0;
	*adaptr = 0;

	int adc_fd = driver_get_file_descriptor(DRIVER_FD_ADC);
	ret = ioctl(adc_fd, CTRL_CHKBAT_GET_STATUS, &adc_);	// PD26
	if(ret < 0){
		driver_printf("Battery Status - check fail\n");
		return -1;
	}
	*adc = adc_;		// org read value
	// voltage = ((float)adc*82 / 25.2);
	voltage = ((float)adc_*82 / 25.1);	// 2022.12.21_yhs
	i = (int)(voltage);
	*volt = i;		// 4자리

	// adaptor = apiGpio_getAdapterStatus(&apiAdaptorVoltage);
	adaptor = battery_is_adapter_connected();
	int gpio_fd = driver_get_file_descriptor(DRIVER_FD_GPIO);

	*adaptr = adaptor;
	if(adaptor)
	{
		cQuick = ioctl(gpio_fd,CTRL_GPIO_BAT_CHARGE_SPD,NULL);

		if(adc_ <= AdcCharge[0]) {
			percent = 0;
		} else if(adc_ >= AdcCharge[99]) {
			percent = 99;
		} else {
			for(i = 0; i < 100; i++) {
				if(AdcCharge[i] > adc_) {
					percent = i;

					// Terry@20231113 Charger 보정
					if(cQuick == 1) {	// Quick Charge
						if(percent <5 ) gap = 6;							// 11
						else if(percent >= 5 && percent < 10 ) gap = 8;		// 13~18
						else if(percent >= 10 && percent < 20 ) gap = 10;	// 20~30
						else if(percent >= 20) gap = 12;					// 32~
						percent += gap;
					}
					else {	// Normal Charge
						if(percent >= 75 && percent < 100) gap = 13;		// 88~
						else if(percent >= 70 && percent < 75) gap = 14;	// 84~88
						else if(percent >= 65 && percent < 70) gap = 15;	// 81~84
						else if(percent >= 60 && percent < 65) gap = 16;	// 76~80
						else if(percent >= 55 && percent < 60) gap = 17;	// 72~76
						else if(percent >= 50 && percent < 55) gap = 19;	// 69~73
						else if(percent >= 45 && percent < 50) gap = 21;	// 66~70
						else if(percent >= 40 && percent < 45) gap = 23;	// 63~67
						else if(percent >= 35 && percent < 40) gap = 27;	// 62~66
						else if(percent >= 30 && percent < 35) gap = 29;	// 59~63
						else if(percent >= 25 && percent < 30) gap = 31;	// 56~60
						else if(percent >= 20 && percent < 25) gap = 33;	// 53~57
						else if(percent >= 15 && percent < 20) gap = 35;	// 50~54
						else if(percent >= 10 && percent < 15) gap = 35;	// 45~49
						else if(percent >= 7 && percent < 10) gap = 33;		// 40~42
						else if(percent >= 5 && percent < 7) gap = 30;		// 35~36
						else if(percent >= 4 && percent < 5) gap = 21;		// 25~25
						else if(percent >= 3 && percent < 4) gap = 12;		// 15~16
						else gap = 7;										// 7~9
						percent += gap;
					}

					if(percent >= 100) percent = 99;
					break;
				}
			}
		}
	}
	else {
		if(adc_ <= AdcDischarge[0]) {
			percent = 0;
		} else if(adc_ >= AdcDischarge[99]) {
			percent = 99;
		} else {
			for(i = 0; i < 100; i++) {
				if(AdcDischarge[i] > adc_) {
					percent = i;
					break;
				}
			}
		}
	}

	int is_full = ioctl(gpio_fd,CTRL_GPIO_GET_ADAPTER_STAT,NULL);
	if(adaptor && is_full == 1) percent = 100;

	return percent;
}
#endif

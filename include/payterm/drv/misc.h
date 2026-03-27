/**
 * @addtogroup grp_misc 기타
 * GPIO를 사용하여 여러가지 주변장치의 동작을 제어할 수 있다.
 * @{
 */
#ifndef GPIO_H_
#define GPIO_H_
#ifdef __cplusplus
extern "C" {
#endif
//키패드의 모든 키
#define LED_KEY_ALL		0
//키패드의 엔터 키
#define LED_KEY_ENTER		1
//키패드의 종료 키
#define LED_KEY_END		2

#define MODEM_ENABLE		0
#define WIFI_ENABLE		1

/**
 * @brief   특정 SAM slot 을 선택된 상태로 설정한다.
 * @details 카드단말기는 하나 이상의 SAM(Secure Access Module) 카드 슬롯을 가지고
 *          있을 수 있다.
 *          이들 중 어느 슬롯에 액세스 할 것인지를 slot 파라메터를 사용하여 지정한다.
 *
 * 선택된 슬롯 번호는 내부적으로 기억돼 있다가 serial_sam_open() 함수 호출시에 적용된다.
 *
 * 기억된 슬롯 번호는 프로그램 재실행시 초기화되며 디폴트 값은 0이다.
 *
 * @param slot SAM slot number
 * @return 0 는 성공, -1 은 실패, 미지원 -2
 */
int misc_select_sam_slot(int slot);

/**
 * @brief   단말기가 가지고 있는 SAM슬롯의 갯수를 리턴한다.
 * @return  갯수, -1은 에러, 미지원 -2
 */
int misc_num_sam_slots(void);

/**
 * @brief   금전함을 열도록 신호를 내보낸다.
 * @param	width 금전함을 여는 펄스폭(10 ~ 300 ms)
 * @details 금전함의 신호는 GPIO를 거쳐서 단말기 후면의 특정 Serial Port로 신호가 나가게
 *          된다. 금전함 제어용 시리얼포트가 없는 단말에서는 아무런 작용도 일어나지 않는다.
 */
void misc_cashdrawer_open(int width);

/**
 * @brief   키패드의 백라이트를 켜거나 끈다.
 * @param   sel LED_KEY_ALL, LED_KEY_ENTER, LED_KEY_END
 * @param   onoff
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int keypad_backlight_onoff(int sel, int onoff);

/**
 * @brief 하드웨어 시계로부터 현재 시각을 가져온다.
 * @details		문자열 형식은 "yymmddHHMMSSW"
 * @param buff		시간정보를 받아올 버퍼
 * @param buffsize	buff에 할당된 메모리 크기
 * @return  성공시 0, 실패시 -1
 */
int misc_rtc_get(char *buff, int buffsize);

/**
 * @brief 하드웨어 시계에 현재 시각을 세팅한다.
 * @details		문자열 형식은 "yymmddHHMMSS"
 * @param buff	문자열로 표현된 시각
 * @return  성공시 0, 실패시 -1
 */
int misc_rtc_set(const char *buff);

/**
 * @brief	IC 카드 삽입상태를 파악한다(폴링방식)
 *
 * @return  1이면 삽입되어 있음, 0이면 없음
 */
int misc_ifd_check_contacted(void);

/**
 * @brief	IC 카드 삽입상태 이벤트를 모니터링하기
 * 			위한 파일디스크립터를 가져온다.
 * @details 읽기 가능 이벤트는 카드 꽂거나 빼는 동작이 발생시 발생한다.
 * @return  파일디스크립터. 성공시 0보다 크거나 같음. 실패면 -1.
 */
int misc_ifd_get_contact_event_fd();

/**
 * @brief			IC카드 삽입상태 이벤트를 소비한다.
 * @param event_fd 	misc_ifd_get_contact_event_fd()를 통해 가져온 파일디스크립터
 * @param status	출력변수로서 카드 삽입상태를 나타낸다. 1이면 삽입됨, 0이면 빠짐.
 *
 * @return			성공시 CAT_DRV_SUCCESS, 실패시 CAT_DRV_FAILURE를 리턴한다.
 * 					CAT_DRV_SUCCESS을 리턴하는 경우 이외의 경우 status의 값은
 * 					미정이다.
 */
int misc_ifd_read_contact_event(int event_fd, int *status);

/**
 * @brief		Watch Dog Timer 장치를 열고 Disable 상태로 설정한다. 활성화 하려면
 *              misc_watchdog_set_enabled()를 호출한다.
 * 				이 함수를 여러 번 호출해도 기존에 열렸던 파일디스크립터를 사용하고
 * 				새로 열지 않는다.
 * 				_close()함수는 존재하지 않는다. 왜냐하면 Watch Dog을 한 번 close()
 * 				하고 나면 두번 다시 활성화가 안되기 때문.
 *
 * @return		0 on failure, 1 on success
 */
int misc_watchdog_open(void);

/**
 * @brief		send keepalive to watchdog
 */
void misc_watchdog_keepalive(void);

/**
 * @brief			enable/disable watchdog
 * @@param enable	enable if not 0. disable if 0.
 */
void misc_watchdog_set_enabled(int enable);

int misc_watchdog_get_enabled(void);

/**
 * @brief		enable watchdog. open device file if not open.
 * @details		CLT2300 프린터 발열문제 때문에 추가 260325
 * @param msec  watchdog timeout in second
 */
void misc_watchdog_enable(int sec);

/**
 * @brief		disable watchdog. close open device if open.
 * @details		CLT2300 프린터 발열문제 때문에 추가 260325
 */
void misc_watchdog_disable(void);


/**
 * @brief   USB Switcher를 사용한 경우 USB장치를 스위칭 한다.
 * @details 예컨대, MODEM과 WIFI장치가 Switcher로 연결되어있는 경우 사용
 * @param   module	0: MODEM, 1:WIFI
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int misc_set_usb_switch(int module);

int misc_adc_read(int ch);

/**
 * @brief   Key Driver 버전 획득.
 * @param   version KeyDriver 버전
 * @param   buff_size buffer사이즈
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int misc_get_keydrv_version(char *version, int buff_size);

/**
 * @brief   Printer Driver 버전 획득.
 * @param   version PrtDriver 버전
 * @param   buff_size buffer사이즈
 * @return  성공시 0, 실패시 -1, 미지원 -2
 */
int misc_get_prtdrv_version(char *version, int buff_size);

int misc_get_battery_version(char *version, int buff_size);

/**
 * @brief   모뎀 부팅상태 확인
 * @return  1: 부팅됨, 0: 안됨, -2: 미지원
 */
int misc_get_modem_boot_stat(void);

#ifdef __cplusplus
}
#endif
#endif  /* GPIO_H_ */
/*! @} */

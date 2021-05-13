/**
 * @addtogroup grp_battery 배터리
 * 배터리 관련 정보를 가져온다. 배터리기반이 아닌 단말기에서는 -1이 리턴된다.
 * @{
 */
#ifndef BATTERY_H_
#define BATTERY_H_
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief   배터리의 장착 여부를 감지한다.
 * @return  1 장착, 0 미장착, -1 해당 없음
 */
int battery_is_attached(void);

/**
 * @brief   현재 충전중인지 여부를 감지한다. 어댑터가 연결돼 있더라도 조건에 따라 충전이 안될 수
 *          있다.
 * @return  1 충전중, 0 이면 완충(아답터가 꽂혀있으면 아니면 아무것도 아님), -1 해당 없음.
 */
int battery_is_charging(void);

/**
 * @brief   현재 AC 아답타가 연결돼있는지 여부를 감지한다.
 * @return  1 연결됨, 0 연결 안됨, -1 해당 없음
 */
int battery_is_adapter_connected(void);

/**
 * @brief   현재 AC 아답타 또는 USB가 연결 되어 있는지 감지한다.
 * @return  0 연결 안됨, 1 감지중, 2 충전중, -1 해당업음
 * @warning 감지중(1)이 리턴된 경우 클라이언트 코드에서는 이 함수를 한번 더 호출해서 최종 상태를 파악해야한다.
 * 			이때 호출 간격은 0.5초보다 커야한다.
 */
int adapter_or_usb_connected(void);

/**
 * @brief   USB QC CHANGE.
 */
int usb_qc_change(int qc_chg);

/**
 * @brief   배터리의 잔량을 백분율로 가져온다.
 * @return  -1 이면 해당 없음, 0-100 배터리 레벨.
 */
int battery_get_level(void);

/**
 * @brief		배터리의 잔량의 adc값을 가져온다.
 * 				misc_adc_read를 자주 호출할 경우 터치 및 프린터등에 영향을 줄수 있기 때문에
 * 				호출을 최소화 하기 위해 battery_get_level에서 읽은 adc값을 재활용한다.
 * @return		adc값.
 */
int battery_get_adc(void);
#ifdef __cplusplus
}
#endif
#endif  /* BATTERY_H_ */
/*! @} */

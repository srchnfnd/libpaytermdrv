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
 * @brief   배터리의 잔량을 백분율로 가져온다.
 * @return  -1 이면 해당 없음, 0-100 배터리 레벨.
 */
int battery_get_level(void);

#ifdef __cplusplus
}
#endif
#endif  /* BATTERY_H_ */
/*! @} */

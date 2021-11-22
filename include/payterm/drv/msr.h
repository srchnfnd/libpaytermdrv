/**
 * @addtogroup grp_msr MSR
 * MSR(Magnetic Stripe Reader)로부터 카드 정보를 읽어온다.
 *
 * @{
 */
#ifndef MSR_H_
#define MSR_H_

#ifdef __cplusplus
extern "C" {
#endif

#define MSR_TRACK_1 0x1     /**< 트랙 1 */
#define MSR_TRACK_2 0x2     /**< 트랙 2 */
#define MSR_TRACK_3 0x4     /**< 트랙 3 */

#define TRACK1_MAX_LEN 79   /**< 트랙 1 버퍼 크기*/
#define TRACK2_MAX_LEN 40   /**< 트랙 2 버퍼 크기*/
#define TRACK3_MAX_LEN 107  /**< 트랙 3 버퍼 크기*/

#define MSR_READING_SYSERR	-1	/**< msr_read_event(), msr_read() 함수내에서
								시스템콜 실패 */
#define MSR_READING_NONE	0	/**< 트랙 데이터 없음: 개별적인 트랙당 상태정보 */
#define MSR_READING_OK		1	/**< 트랙 데이터 있음: 개별적인 트랙당 상태정보 */
#define MSR_READING_ERR		2	/**< 트랙 데이터 에러: 개별적인 트랙당 상태정보 */
#define MSR_READING_EVENT	3	/**< 트랙 데이터 READ EVENT 발생: 각 트랙별 Status를
								참조하여 상태를 파악후 재시도 등의 조치를 취해야한다. */

/**
 * 카드 데이터
 */
typedef struct _MsrCardData {
	int		track1_status;					/**< 트랙 1 상태: MSR_READING_OK,
												MSR_READING_ERR */
	int		track2_status;					/**< 트랙 2 상태 */
	int		track3_status;					/**< 트랙 3 상태 */
	int		track1_len;                     /**< 트랙 1 길이 */
	int		track2_len;                     /**< 트랙 2 길이 */
	int		track3_len;                     /**< 트랙 3 길이 */
	char	track1_data[TRACK1_MAX_LEN];    /**< 트랙 1 데이터 */
	char	track2_data[TRACK2_MAX_LEN];    /**< 트랙 2 데이터 */
	char	track3_data[TRACK3_MAX_LEN];    /**< 트랙 3 데이터 */
} MsrCardData;

/**
 * @brief   MSR 장치의 입력이벤트 전달을 위한 파일디스크립터를 가져온다.
 * @details 리턴된 파일디스크립터에 입력이벤트 발생시에는 반드시 msr_read_event()를 사용하여
 *          이벤트를 처리한 후, msr_read()를 사용하여 카드 데이터를 가져온다.
 * @return  파일디스크립터. 실패시 -1.
 */
int msr_get_event_fd(void);

/**
 * @brief   MSR 장치를 읽기 준비상태에 놓는다.
 * @details 이 함수 호출시 입력버퍼에 남아있는 기존 데이터는 정리된다.
 *          msr_enable()이 안된 상태에서는 사용자가 카드를 읽혀도 읽기 이벤트가 발생하지
 *          않는다.
 * @param   which OR'd value of MSR_TRACK_1, MSR_TRACK_2, MSR_TRACK_3
 * @return  0: 성공, -1: 실패
 */
int msr_enable(int which);

/**
 * @brief   MSR 장치의 읽기 준비상태를 해제한다.
 * @param	which OR'd value of MSR_TRACK_1, MSR_TRACK_2, MSR_TRACK_3
 * @return  0: 성공, -1: 실패
 */
int msr_disable(int which);

/**
 * @brief	MSR 장치의 읽기 준비상태에 있는 TRACK 번호를 가져온다.
 * @return	TRACK1 활성화 여부 : ret & MSR_TRACK_1
 * 			TRACK2 활성화 여부 : ret & MSR_TRACK_2
 * 			TRACK3 활성화 여부 : ret & MSR_TRACK_3
 */
int msr_get_enabled_status(void);

/**
 * @brief	MSR 장치로부터 읽어드릴 데이터가 있는지 확인한다.
 * @return	읽어드린 데이터가 있는 경우 MSR_READING_EVENT, 이외 MSR_READING_NONE
 */
int msr_has_data(void);

/**
 * @brief	MSR 장치로부터 카드정보를 읽어온다.
 * @details msr_get_event_fd()로 얻어진 파일디스크립터에 입력이벤트 발생즉시 이 함수를
 *          호출하여 카드정보를 가져온다.
 * @return  MSR_READING_OK, MSR_READING_SYSERR
 * 			성공을 리턴했다 하더라도 실제 트랙데이터의 정상유무는 어플에서
 * 			검사하여 판단을 해야한다.
 */
int msr_read_event(int event_fd, MsrCardData *data);

/**
 * @brief   MSR 장치로부터 카드정보를 읽어온다.
 * @details	성공시에는 data 버퍼에 카드정보를 채운다. 실패시에는 data 버퍼는 변화 없다.
 *          이 함수는 호출스레드를 대기시키지 않으며 데이타가 없거나 에러가 있을 경우
 *          곧바로 리턴한다.
 * @param   data    출력변수
 * @return  실패시 0, 성공시 OR'ed value of MSR_READING_*'s
 *
 */
int msr_read(MsrCardData *data);

#ifdef __cplusplus
}
#endif


#endif  /* MSR_H_ */
/*! @} */

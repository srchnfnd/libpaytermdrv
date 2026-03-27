/**
 * @addtogroup grp_printer 프린터
 * 프린터에 출력데이터를 내보내거나 상태를 알아온다.
 * @{
 */
#ifndef PRINTER_H_
#define PRINTER_H_

#ifdef __cplusplus
extern "C" {
#endif

#define PRN_ERR_PRINTING		1						/**< 인쇄중    */
#define PRN_ERR_OUT_OF_PAPER	2                       /**< 용지 없음 */
#define PRN_ERR_COVER_OPEN		4                       /**< 덮개 열림 */
#define PRN_ERR_CUTTER			8                       /**< 용지 자르개 준비상태 아님 */
#define PRN_ERR_OVERHEAT		16                      /**< 헤드 과열 */
#define PRN_ERR_BUFFER_FULL		32

#define PRN_SPEED_MIN			60
#define PRN_SPEED_DEFAULT		80
#define PEN_SPEED_MAX			100

#define PRN_DENSITY_MIN			40
#define PRN_DENSITY_DEFAULT		80
#define PEN_DENSITY_MAX			100

#define PRN_SCALE_MIN			1
#define PRN_SCALE_DEFAULT		2
#define PRN_SCALE_MAX			5

#define PRN_LINESPACE_MIN		1
#define PRN_LINESPACE_DEFAULT	6
#define PRN_LINESPACE_MAX		10

#define PRN_CUT_HALF			0						/**< 용지 부분절단 */
#define PRN_CUT_FULL			1						/**< 용지 완전절단 */

//TODO: 프린터 이벤트 전달 안되는 문제, printer_move_paper() 파라메터 반응 안하는 문제

/**
 * 프린터 상태
 */
typedef struct _PrinterStatus {
	/** 상태값: OR'ed value of  PRN_ERR_OUT_OF_PAPER, PRN_ERR_COVER_OPEN,
	 *  PRN_ERR_CUTTER, PRN_ERR_OVERHEAT */
	int error;
	/** 프린터 헤드의 온도(섭씨): 온도값은 참고용. 에러는 에러코드 참조*/
	int temperature;
} PrinterStatus;

/**
 * 프린터 옵션
 */
typedef struct _PrinterOptions {
	int speed;      /**< 인쇄속도: 60~100, 기본값 80 */
	int density;    /**< 진하기: 40~100, 기본값 80 */
	int scale;		/**< 세로 scale: 1~5, 기본값 2-inch:2, 3-inch:1 */
	int linespace;	/**< 라인 간격 : 1~10, 기본값 6 */
} PrinterOptions;

/**
 * @brief   프린터 장치에서 발생하는 상태변화나 에러 정보를 이벤트로 통보받고자 할 경우 이 함수를 사용한다.
 *          응용프로그램에서는 리턴된 파일 디스크립터에 대해 select, poll 등을 적용할 수 있다.
 * @details 리턴된 파일디스크립터에 입력이벤트 발생시에는 반드시
 *          printer_get_status_event()를 사용하여 이벤트를 처리한다.
 * @return  파일디스크립터. 실패시 -1.
 */
int printer_get_event_fd(void);

/**
 * @brief   프린터 상태를 가져온다.
 * @details 이 함수는 호출스레드를 대기시키지 않으며 데이터가 없을 경우 -1을 리턴한다.
 *          함수 시작시 인자로 주어진 PrinterStatus의 멤버는 모두 0으로 초기화하고 시작함.
 * @return  실패면 -1, 성공이면 0 보다 큰 값. 미지원 -2
 */
int printer_get_status(PrinterStatus *st);

/**
 * @brief   프린터 상태를 가져온다. 이 함수는 데이터가 없어도 즉시 리턴한다.
 * @details 프린터의 상태변화 이벤트는 printer_get_event_fd()로 열린 파일디스크립터를 통해
 *          전달된다.
 *          어플리케이션에서는 프린터 이벤트 발생시 printer_get_status_event()를 호출하여
 *          상세한 상태변화 내용을 파악한다.
 * @warning 에러 발생시 출력변수 st의 멤버는 미정의된 값.
 * @return  실패면 -1, 성공이면 0 보다 큰 값. 미지원 -2
 */
int printer_get_status_event(int event_fd, PrinterStatus *st);

/**
 * @brief PrinterOptions 구조체를 기본값으로 초기화한다.
 * @param opt
 */
void printer_init_options(PrinterOptions *opt);

/**
 * @brief 주어진 옵션 데이터를 적용한다.
 * @param opt
 * @return 실패면 -1, 성공이면 0
 */
int printer_set_options(PrinterOptions *opt);

/**
 * @brief 픽셀 개수로 표현된 프린터 가로폭을 가져온다.
 * @return pixel_width 픽셀로 표현된 가로폭 (예컨대 2인치 프린터의 경우 384픽셀이 나온다)
 */
int printer_get_pixel_width(void);

/**
 * @brief   지정된 길이만큼 용지를 밀어낸다.
 * @details 뒤로 감는 동작에는 주의를 요한다. 안전한 거리가 확인된 경우에만 사용할 것.
 *          보통 출력 후 여백을 절약하기 위해 용지를 절단한 후 여백의 일부만큼을 감아들인다.
 * @param   direction   0이면 뒤로, 1이면 앞으로
 * @param   steps       픽셀단위로서의 거리
 * @return  실패면 -1, 성공이면 0
 */
int printer_move_paper(int direction, int steps);

/**
 * @brief   용지를 절단한다.
 * @details 용지 절단 기능이 있는 프린터만 기능한다.
 * @param   mode 0: 부분절단, 1: 완전절단
 * @return  실패면 -1, 성공이면 0
 */
int printer_cut_paper(int mode);

/**
 * @brief   프린터에 출력할 데이터를 보낸다.
 * @details 프린터쪽 버퍼가 차 있는 경우 이 함수는 호출스레드를 대기시킬 수 있다.
 * @param   data    흑백 B/W 비트맵 이미지 raw 데이터. 폭은 pixel_width로
 *                  고정됨. 프린터의 pixel_width는
 *                  @ref printer_get_pixel_width() 로 가져올 수 있다.\n
 *                  data의 길이는 반드시 pixel_width * pixel_height / 8 과 같아야 한다.\n
 *                  하나의 바이트는 8개의 pixel을 표현한다.
 * @param height 이미지의 높이. 단위는 pixel.
 */
int printer_print_image(unsigned char *data, unsigned int height);

/**
 * @brief	인쇄 완료후 추가할 여백부분의 height 정보를 가져온다.
 * @details 보통 프린터 헤드와 용지 노출부 사이의 거리가 된다.
 * 			인쇄 완료후 용지를 얼마만큼 밀어내야 하는지 응용프로그램에서
 * 			판단하고자 할 때 사용된다.
 * @return 픽셀단위로서 height 값.
 */
int printer_get_cut_margin(void);

/**
 * @brief  인쇄 준비
 * @details 전원 제어 등 프린터 초기화를 어플에 의존하는 모델의 경우 사용
 */
void printer_prepare(void);

/**
 * @brief 인쇄 마침
 * @details 전원 제어 등 프린터 초기화를 어플에 의존하는 모델의 경우 사용
 */
void printer_release(void);

#ifdef __cplusplus
}
#endif

#endif  /* PRINTER_H_ */
/*! @} */

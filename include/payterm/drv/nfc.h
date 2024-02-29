/*
 * nfc.h
 *
 *  Created on: Feb 12, 2024
 *      Author: yhkim
 */

#ifndef _NFC_H_
#define _NFC_H_

#ifdef __cplusplus
extern "C" {
#endif

int nfc_spi_init();

int nfc_spi_reset();

int nfc_spi_read(char *buff, int len);

int nfc_spi_write(char *buff, int len);

int nfc_spi_is_busy(void);

int nfc_spi_is_irq(void);

#ifdef __cplusplus
}
#endif

#endif /* _NFC_H_ */

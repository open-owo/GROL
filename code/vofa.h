#ifndef VOFA_H
#define VOFA_H

#include "zf_common_headfile.h"

#define VOFA_MAX_CH     10U
#define VOFA_BUF_SIZE   (VOFA_MAX_CH * 4U + 4U)

void vofa_send(float *ch, uint8 n);
void vofa_init(uart_index_enum u, uint32 baud, uart_tx_pin_enum tx, uart_rx_pin_enum rx);
void vofa_rx_irq_handler(void);
uint8 vofa_rx_read(uint8 *data);


#endif
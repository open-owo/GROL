#include "vofa.h"

static uint8 big_endian = 0;
static uart_index_enum uart;

static void check_endian() {
	uint16 i = 1;
	uint8* p = (uint8*)&i;
	big_endian = *p ? 0:1;
}

void vofa_init(uart_index_enum u, uint32 baud, uart_tx_pin_enum tx, uart_rx_pin_enum rx){
    uart = u;
	uart_init(u, baud, tx, rx);
    uart_rx_interrupt(uart, 1);
	check_endian();
}

void vofa_send(float *ch, uint8 n)
{
    uint8 buf[VOFA_BUF_SIZE];
    uint8 i;

    if ((ch == 0) || (n == 0U) || (n > VOFA_MAX_CH)) {
        return;
    }
		
		if(big_endian){
			for (i = 0; i < n; i++) {
				uint8* f = (uint8*)&ch[i];
				buf[i * 4U + 0U] = (uint8)(f[3]);
				buf[i * 4U + 1U] = (uint8)(f[2]);
				buf[i * 4U + 2U] = (uint8)(f[1]);
				buf[i * 4U + 3U] = (uint8)(f[0]);
			}
    }else{
			for (i = 0; i < n; i++) {
				uint8* f = (uint8*)&ch[i];
				buf[i * 4U + 0U] = (uint8)(f[0]);
				buf[i * 4U + 1U] = (uint8)(f[1]);
				buf[i * 4U + 2U] = (uint8)(f[2]);
				buf[i * 4U + 3U] = (uint8)(f[3]);
			}
		}

    buf[n * 4U + 0U] = 0x00;
    buf[n * 4U + 1U] = 0x00;
    buf[n * 4U + 2U] = 0x80;
    buf[n * 4U + 3U] = 0x7F;

    uart_write_buffer(uart,  buf, (uint16)(n * 4U + 4U));
}

#define RX_BUF_SIZE  64
static volatile uint8 rx_buf[RX_BUF_SIZE];

static volatile uint8 rx_head;//п╢
static volatile uint8 rx_tail;//дц

static volatile uint8 rx_fault = 0;
static volatile uint8 rx_buf_overflow_count = 0;

uint8 vofa_rx_read(uint8 *data){
    uint8 result;

    if (data == 0)
    {
        return 0;
    }
    if (rx_fault != 0U)
    {
			rx_tail = rx_head;
			rx_fault = 0U;
			result = -1;
    }
    else if (rx_tail == rx_head)
    {
        result = 0;
    }
    else
    {
        *data = rx_buf[rx_tail];
        rx_tail = (uint8)((rx_tail + 1U) % RX_BUF_SIZE);
        result = 1;
    }
    return result;
}

void vofa_rx_irq_handler(void)
{
    uint8 data;
    uint8 next;

    while (uart_query_byte(uart, &data))
    {
        if (rx_fault != 0U)
        {
            continue;
        }

        next = (uint8)((rx_head + 1U) % RX_BUF_SIZE);
        if (next == rx_tail)
        {
            rx_buf_overflow_count++;
            rx_fault = 1U;
        }
        else
        {
            rx_buf[rx_head] = data;
            rx_head = next;
        }
    }
}

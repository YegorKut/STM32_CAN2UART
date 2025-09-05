#ifndef MY_UART_INCLUDED
#define MY_UART_INCLUDED
#include "stdint.h"
#include "stdbool.h"
#include "stdio.h"
#include "stdarg.h"
#include "stm32f1xx_hal.h"

#define MY_UART_TX_BUF_SIZE 512

typedef struct
{
	UART_HandleTypeDef *huart;
	char buf[2][MY_UART_TX_BUF_SIZE];
	size_t len[2];
	bool cur;
} MyUartTx;

void my_uart_tx_init(MyUartTx *tx, UART_HandleTypeDef *huart);
int my_uart_tx_printf(MyUartTx *tx, char *fmt, ...) __attribute__ (( format( printf, 2, 3 ) ));
#endif //MY_UART_INCLUDED
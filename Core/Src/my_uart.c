#include "my_uart.h"

void my_uart_tx_init(MyUartTx *tx, UART_HandleTypeDef *huart)
{
	tx->huart = huart;
	tx->len[0] = 0;
	tx->len[1] = 0;
	tx->cur = false;
}

int my_uart_tx_printf(MyUartTx *tx, char *fmt, ...)
{
	int ret = 0;
	va_list args;
	va_start(args, fmt);
	
	ret = vsnprintf(tx->buf[tx->cur] + tx->len[tx->cur], MY_UART_TX_BUF_SIZE - tx->len[tx->cur], fmt, args);
	tx->len[tx->cur] += ret;
	if(tx->len[tx->cur] == MY_UART_TX_BUF_SIZE)
	{
		HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
	}
	
	int uart_state = HAL_UART_GetState(tx->huart);
	if(uart_state == HAL_UART_STATE_READY || uart_state == HAL_UART_STATE_BUSY_RX)
	{
		HAL_UART_Transmit_IT(tx->huart, (unsigned char *)tx->buf[tx->cur], tx->len[tx->cur]);
		tx->cur = !tx->cur;
		tx->len[tx->cur] = 0;
	}
	
	va_end(args);
	return ret;
}
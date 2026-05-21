#ifndef USART_H
#define USART_H

#include "stm32f1xx_hal.h"

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

#define ESP8266_TX_BUF_SIZE  512
#define ESP8266_RX_BUF_SIZE  512

extern uint8_t ESP8266_TX_Buffer[ESP8266_TX_BUF_SIZE];
extern uint8_t ESP8266_RX_Buffer[ESP8266_RX_BUF_SIZE];
extern uint16_t ESP8266_TX_Length;
extern uint16_t ESP8266_RX_Length;
extern uint8_t ESP8266_RX_Updated;

void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void Debug_Print(const char *msg);
void ESP8266_SaveTX(const uint8_t *data, uint16_t len);
void ESP8266_SaveRX(const uint8_t *data, uint16_t len);

#endif

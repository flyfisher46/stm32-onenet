#ifndef DHT11_H
#define DHT11_H

#include "stm32f1xx_hal.h"

#define DHT11_PIN    GPIO_PIN_8
#define DHT11_PORT   GPIOA

typedef struct {
    float humidity;       // 湿度（带小数）
    float temperature;    // 温度（带小数）
} DHT11_Data;

void PA8_Input(void);
void PA8_Output(void);
void Delay_us(uint32_t us);
void Delay_ms(uint32_t ms);

void DHT11_Init(void);
int DHT11_Read(DHT11_Data *data);

#endif

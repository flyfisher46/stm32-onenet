#ifndef ESP8266_H
#define ESP8266_H

#include "stm32f1xx_hal.h"
#include "mqtt_config.h"

#define ESP8266_RST_PIN    GPIO_PIN_11
#define ESP8266_RST_PORT   GPIOA

void ESP8266_Init(void);
void ESP8266_ConnectWiFi(void);
void ESP8266_ConnectMQTT(void);
void ESP8266_Publish(float temp, float humidity);

#endif

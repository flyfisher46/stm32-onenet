#include "esp8266.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>

extern UART_HandleTypeDef huart2;

void ESP8266_Send(const char *str) {
    uint16_t len = strlen(str);
    ESP8266_SaveTX((uint8_t*)str, len);
    HAL_UART_Transmit(&huart2, (uint8_t*)str, len, 200);
}

void ESP8266_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = ESP8266_RST_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(ESP8266_RST_PORT, &GPIO_InitStruct);
    
    HAL_GPIO_WritePin(ESP8266_RST_PORT, ESP8266_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(500);
    HAL_GPIO_WritePin(ESP8266_RST_PORT, ESP8266_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(3000);
}

void ESP8266_ConnectWiFi(void) {
    char cmd[128];
    
    ESP8266_Send("AT\r\n");
    HAL_Delay(2000);
    
    ESP8266_Send("AT+CWMODE=1\r\n");
    HAL_Delay(2000);
    
    sprintf(cmd, "AT+CWJAP=\"%s\",\"%s\"\r\n", WIFI_SSID, WIFI_PASSWORD);
    ESP8266_Send(cmd);
    HAL_Delay(3000);
}

void ESP8266_ConnectMQTT(void) {
    char cmd[512];
    
    sprintf(cmd, "AT+MQTTUSERCFG=0,1,\"%s\",\"%s\",\"%s\",0,0,\"\"\r\n", MQTT_CLIENT_ID, MQTT_USER, MQTT_PASS);
    ESP8266_Send(cmd);
    HAL_Delay(3000);
    
    sprintf(cmd, "AT+MQTTCONN=0,\"%s\",%d,1\r\n", MQTT_BROKER, MQTT_PORT);
    ESP8266_Send(cmd);
    HAL_Delay(4000);
}

void ESP8266_Publish(float temp, float humidity) {
    char payload[150];
    char cmd[512];
    static int id = 1;
    
    // 构建标准OneNET JSON格式
    sprintf(payload, "{\"id\":\"%d\",\"version\":\"1.0\",\"params\":{\"temperature\":{\"value\":%.1f},\"humidity\":{\"value\":%.1f}}}", id++, temp, humidity);
    
    int len = strlen(payload);
    
    // 使用MQTT_TOPIC宏，确保主题正确
    sprintf(cmd, "AT+MQTTPUBRAW=0,\"%s\",%d,0,0\r\n", MQTT_TOPIC, len);
    ESP8266_Send(cmd);
    
    // 等待ESP8266准备接收数据
    HAL_Delay(2000);
    
    // 直接发送JSON数据（不带换行）
    ESP8266_Send(payload);
    
    // 等待响应
    HAL_Delay(3000);
}

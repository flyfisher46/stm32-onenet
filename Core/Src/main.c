#include "main.h"
#include "esp8266.h"
#include "dht11.h"
#include "usart.h"
#include "oled.h"
#include <string.h>
#include "stm32f1xx_hal_i2c.h"
#include "iic.h"
#include "bsp_fonts.h"

void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int main(void) {
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART1_UART_Init();
    MX_USART2_UART_Init();
    MX_I2C1_Init();
    
    HAL_Delay(100);
    
    Debug_Print("=== System Initialized ===\r\n");
    Debug_Print("USART1: Debug Port (PA9/PA10)\r\n");
    Debug_Print("USART2: ESP8266 Port (PA2/PA3)\r\n");
    Debug_Print("I2C1: OLED Port (PB6/PB7)\r\n");
    Debug_Print("============================\r\n");
    
    // 初始化OLED
    OLED_Init();
    OLED_CLS();
    OLED_ShowString(0, 0, "STM32 DHT11", TEXTSIZE_F8X16);
    OLED_ShowString(2, 0, "Initializing...", TEXTSIZE_F8X16);
    HAL_Delay(2000);
    
    ESP8266_Init();
    
    ESP8266_ConnectWiFi();
    
    ESP8266_ConnectMQTT();
    
    DHT11_Init();
    
    OLED_CLS();
    OLED_ShowString(0, 0, "System Ready", TEXTSIZE_F8X16);
    
    DHT11_Data dht_data;
    
    while (1) {      
        if (DHT11_Read(&dht_data) == 0) {
            ESP8266_Publish(dht_data.temperature, dht_data.humidity);
            
            // 更新OLED显示
            OLED_CLS();
            OLED_ShowTemperature(0, 1, dht_data.temperature, TEXTSIZE_F8X16); // 示例温度
            OLED_ShowHumidity(2, 1, dht_data.humidity, TEXTSIZE_F8X16);    // 示例湿度"

        }
        HAL_Delay(3000);
     }
}

void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
}

static void MX_GPIO_Init(void) {
    __HAL_RCC_GPIOC_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

void Error_Handler(void) {
    while (1);
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line) {
}
#endif

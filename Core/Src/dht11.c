#include "dht11.h"

void PA8_Input(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
}

void PA8_Output(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
}

void Delay_us(uint32_t us) {
    for (uint32_t i = 0; i < us * 12; i++) {
        __NOP();
    }
}

void Delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms; i++) {
        Delay_us(1000);
    }
}

void DHT11_Init(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    PA8_Output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
}

int DHT11_Read(DHT11_Data *data) {
    uint8_t buffer[5] = {0};
    uint8_t i, j;
    
    // 主机发送起始信号
    PA8_Output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    Delay_ms(18);
    
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    Delay_us(30);
    
    // 等待响应
    PA8_Input();
    
    uint32_t timeout = 0;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET) {
        Delay_us(1);
        if (timeout++ > 100) return -1;
    }
    
    timeout = 0;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_RESET) {
        Delay_us(1);
        if (timeout++ > 100) return -1;
    }
    
    timeout = 0;
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET) {
        Delay_us(1);
        if (timeout++ > 100) return -1;
    }
    
    // 读取40位数据
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 8; j++) {
            timeout = 0;
            while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_RESET) {
                Delay_us(1);
                if (timeout++ > 100) return -1;
            }
            
            Delay_us(26);
            
            if (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET) {
                buffer[i] |= (1 << (7 - j));
            }
            
            timeout = 0;
            while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET) {
                Delay_us(1);
                if (timeout++ > 100) return -1;
            }
        }
    }
    
    // 恢复引脚状态
    PA8_Output();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    
    // 校验数据
    if (buffer[0] + buffer[1] + buffer[2] + buffer[3] != buffer[4]) {
        return -1;
    }
    
    // ==== 支持小数格式 ====
    // DHT11的小数部分始终为0，但保留格式以便兼容DHT22
    data->humidity = (float)buffer[0] + (float)buffer[1] / 10.0f;
    data->temperature = (float)buffer[2] + (float)buffer[3] / 10.0f;
    
    return 0;
}

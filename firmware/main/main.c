#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

// ===== GPIO 引脚定义（后续阶段统一用） =====
#define LED_GPIO         2    // 外接 LED（面包板测试用）
#define RELAY_GPIO       4    // 继电器控制
#define SHT40_SDA_GPIO    8    // I2C SDA
#define SHT40_SCL_GPIO    9    // I2C SCL
#define FLOAT_SW_GPIO    10   // 满水浮球开关
#define TILT_SW_GPIO     11    // 倾倒开关
#define BUZZER_GPIO       12   // 蜂鸣器
#define BTN_UP_GPIO      13   // 按键-上
#define BTN_DOWN_GPIO    14   // 按键-下
#define BTN_OK_GPIO      15   // 按键-确认

void app_main(void)
{
    // 1. 初始化 LED GPIO
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, 0);

    printf("=== DH-Lite 除湿机固件启动 ===\n");
    printf("板型: ESP32-S3 N16R8\n");
    printf("Flash: 16MB / PSRAM: 8MB Octal\n");
    printf("LED 测试: GPIO%d\n", LED_GPIO);

    int led_state = 0;
    int counter = 0;

    // 2. 主循环：每秒翻转 LED + 串口打印
    while (1) {
        led_state = !led_state;
        gpio_set_level(LED_GPIO, led_state);

        printf("[%d] LED %s | 系统运行中...\n",
               counter, led_state ? "ON " : "OFF");
        counter++;

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

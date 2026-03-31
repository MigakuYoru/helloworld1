/*
 * Onboard LED blink for Seeed Studio XIAO ESP32-S3.
 * Seeed Studio XIAO ESP32-S3 板载 LED 闪烁示例。
 *
 * Board note:
 * 开发板说明：
 * - The programmable user LED is connected to GPIO21.
 * - 可编程的用户 LED 连接在 GPIO21 上。
 * - This LED is active-low:
 * - 这颗 LED 为低电平点亮：
 *   - output 0 -> LED ON
 *   - 输出 0 -> 灯亮
 *   - output 1 -> LED OFF
 *   - 输出 1 -> 灯灭
 *
 * This program toggles the LED every 500 ms, so the LED
 * stays ON for 0.5 s and OFF for 0.5 s.
 * 本程序每隔 500 毫秒切换一次 LED 状态，
 * 因此 LED 会亮 0.5 秒、灭 0.5 秒。
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "blink";

/* GPIO used by the onboard user LED on XIAO ESP32-S3.
 * XIAO ESP32-S3 板载用户 LED 使用的 GPIO。
 */
#define BLINK_GPIO_NUM   GPIO_NUM_21

/* Delay between state changes:
 * 状态切换之间的延时：
 * 500 ms ON + 500 ms OFF = 1 second per full blink cycle.
 * 亮 500 毫秒 + 灭 500 毫秒 = 1 秒完整闪烁周期。
 */
#define BLINK_PERIOD_MS  500

/* The LED is wired as active-low on this board.
 * 这块板子的 LED 是低电平有效。
 */
#define LED_ON_LEVEL     0
#define LED_OFF_LEVEL    1

void app_main(void)
{
    /* Reset the pin to a known default state before configuring it.
     * 配置前先把引脚恢复到已知的默认状态。
     */
    gpio_reset_pin(BLINK_GPIO_NUM);

    /* Configure GPIO21 as a normal digital output pin.
     * 将 GPIO21 配置为普通数字输出引脚。
     */
    gpio_set_direction(BLINK_GPIO_NUM, GPIO_MODE_OUTPUT);

    /* Start with the LED turned off so boot behavior is predictable.
     * 程序启动时先让 LED 熄灭，保证上电行为可预期。
     */
    gpio_set_level(BLINK_GPIO_NUM, LED_OFF_LEVEL);

    /* Software state variable:
     * 软件状态变量：
     * false -> next output will turn the LED off
     * false -> 下一次输出会让 LED 熄灭
     * true  -> next output will turn the LED on
     * true  -> 下一次输出会让 LED 点亮
     */
    bool on = false;

    /* Print one startup message to the serial monitor so we know:
     * 在串口监视器中打印一条启动日志，方便确认：
     * - which GPIO is being used
     * - 当前使用的是哪个 GPIO
     * - how long each ON/OFF state lasts
     * - 每次亮 / 灭状态持续多久
     */
    ESP_LOGI(TAG, "Blinking onboard LED (GPIO %d), period %d ms per state", BLINK_GPIO_NUM, BLINK_PERIOD_MS);

    /* Main loop:
     * 主循环：
     * 1. write the correct voltage level to the LED pin
     * 1. 向 LED 引脚写入正确的电平
     * 2. print the current logical LED state
     * 2. 打印当前 LED 的逻辑状态
     * 3. flip the state for the next loop iteration
     * 3. 为下一轮循环翻转状态
     * 4. wait 500 ms
     * 4. 等待 500 毫秒
     */
    while (1) {
        /* Because the LED is active-low, turning it ON means writing 0,
         * and turning it OFF means writing 1.
         * 因为这颗 LED 是低电平点亮，
         * 所以点亮时输出 0，熄灭时输出 1。
         */
        gpio_set_level(BLINK_GPIO_NUM, on ? LED_ON_LEVEL : LED_OFF_LEVEL);

        /* This log helps verify that the firmware is running even if the
         * physical LED is hard to see.
         * 即使实体灯不容易看清，这条日志也能帮助确认固件正在运行。
         */
        ESP_LOGI(TAG, "LED %s", on ? "ON" : "OFF");

        /* Prepare the opposite state for the next pass through the loop.
         * 为下一次循环准备相反的状态。
         */
        on = !on;

        /* Sleep without busy-waiting so FreeRTOS can schedule other tasks.
         * 这里使用延时而不是忙等待，这样 FreeRTOS 可以调度其他任务。
         */
        vTaskDelay(pdMS_TO_TICKS(BLINK_PERIOD_MS));
    }
}

#include "tasks.h"
#include "scheduler.h"
#include "traffic_light.h"
#include "led_7_seg.h"

void task_toggle_led_red() {
    HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
}

void task_read_buttons() {
    getKeyInput(&button0);
    getKeyInput(&button1);
    getKeyInput(&button2);
    getKeyInput(&button3);
}

void task_fsm_traffic_light() {
    fsm_traffic_light();
}

void task_display_7seg() {
    display_4digits();
}

void task_update_counter() {
    --counter_way0;
    --counter_way1;
    update_led_7seg_buffer();
}

void task_blink_250ms() {
    HAL_GPIO_TogglePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin);
    HAL_GPIO_TogglePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin);
}

void task_blink_amber_250ms() {
    HAL_GPIO_TogglePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin);
    HAL_GPIO_TogglePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin);
}

void task_blink_green_250ms() {
    HAL_GPIO_TogglePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin);
    HAL_GPIO_TogglePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin);
}

void task_blink_amber_500ms() {
    HAL_GPIO_TogglePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin);
    HAL_GPIO_TogglePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin);
}

void task_status_update() {
    if (status_4digits[0] == LED_ON) {
        status_4digits[0] = LED_OFF;
        status_4digits[1] = LED_OFF;
    } else {
        status_4digits[0] = LED_ON;
        status_4digits[1] = LED_ON;
    }
}

void task_traffic_light_transition() {
    traffic_light_state_changed = 1;
}

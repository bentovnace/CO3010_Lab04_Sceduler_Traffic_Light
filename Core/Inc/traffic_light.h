#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "main.h"
#include "button.h"
#include "common.h"
#include "led_7_seg.h"


// Enum cho FSM Cha (Các Mode chính)
typedef enum {
    MODE_INIT,     // Khởi tạo hệ thống
    MODE_AUTO,     // Chế độ tự động (FSM con: fsm_auto_sub_run)
    MODE_MANUAL,   // Chế độ thủ công (FSM con: fsm_manual_sub_run)
    MODE_CONFIG,   // Chế độ cài đặt (FSM con: fsm_config_sub_run)
    MODE_BLINKY    // Chế độ cảnh báo (Vàng nhấp nháy)
} ModeState_t;

// Enum cho FSM Con của Mode AUTO
typedef enum {
    STATE_AUTO_RED_GREEN,
    STATE_AUTO_RED_AMBER,
    STATE_AUTO_GREEN_RED,
    STATE_AUTO_AMBER_RED
} AutoState_t;

// Enum cho FSM Con của Mode MANUAL
typedef enum {
    STATE_MAN_RED_GREEN,
    STATE_MAN_RED_AMBER,
    STATE_MAN_GREEN_RED,
    STATE_MAN_AMBER_RED
} ManualState_t;

// Enum cho FSM Con của Mode CONFIG
typedef enum {
    STATE_CONFIG_RED,
    STATE_CONFIG_RED_CHANGE,
    STATE_CONFIG_AMBER,
    STATE_CONFIG_AMBER_CHANGE,
    STATE_CONFIG_GREEN,
    STATE_CONFIG_GREEN_CHANGE
} ConfigState_t;


extern ModeState_t    current_mode;
extern AutoState_t    current_auto_state;
extern ManualState_t  current_manual_state;
extern ConfigState_t  current_config_state;

extern uint8_t traffic_light_state_changed;



void clear_periodic_tasks();
void task_traffic_light_transition();

void fsm_traffic_light();
void fsm_auto_sub_run();
void fsm_manual_sub_run();
void fsm_config_sub_run();



void turn_red_on();
void turn_amber_on();
void turn_green_on();

void turn_on_red_green();
void turn_on_red_amber();
void turn_on_green_red();
void turn_on_amber_red();

void init_auto_red_green();
void auto_red_green();

void init_auto_red_amber();
void auto_red_amber();

void init_auto_green_red();
void auto_green_red();

void init_auto_amber_red();
void auto_amber_red();

void init_manual_red_green();
void manual_red_green();

void init_manual_red_amber();
void manual_red_amber();

void init_manual_green_red();
void manual_green_red();

void init_manual_amber_red();
void manual_amber_red();

void init_red_time_config();
void red_time_config();

void init_red_time_config_change();
void red_time_config_change();

void init_amber_time_config();
void amber_time_config();

void init_amber_time_config_change();
void amber_time_config_change();

void init_green_time_config();
void green_time_config();

void init_green_time_config_change();
void green_time_config_change();

void init_amber_blinky();
void amber_blinky();

#endif /* INC_TRAFFIC_LIGHT_H_ */
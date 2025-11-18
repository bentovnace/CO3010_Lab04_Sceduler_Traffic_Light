#ifndef INC_TASKS_H_
#define INC_TASKS_H_

#include "main.h"
#include "button.h"

void get4ButtonInput();
void task_toggle_led_red(void);
void task_read_buttons(void);
void task_fsm_traffic_light(void);
void task_display_7seg(void);
void task_update_counter(void);
void task_blink_250ms(void);
void task_blink_amber_250ms(void);
void task_blink_green_250ms(void);
void task_blink_amber_500ms(void);
void task_status_update(void);
void task_traffic_light_transition(void);

#endif /* INC_TASKS_H_ */
#include "traffic_light.h"
#include "scheduler.h"
#include "tasks.h"

// Define the state variables
ModeState_t    current_mode = MODE_INIT;
AutoState_t    current_auto_state = STATE_AUTO_RED_GREEN;
ManualState_t  current_manual_state = STATE_MAN_RED_GREEN;
ConfigState_t  current_config_state = STATE_CONFIG_RED;

// State change flags
uint8_t traffic_light_state_changed = 0;

// Helper function to clear periodic tasks
void clear_periodic_tasks() {
	if (task_id_7seg != NO_TASK_ID) {
		SCH_Delete_Task(task_id_7seg);
		task_id_7seg = NO_TASK_ID;
	}
	if (task_id_1sec != NO_TASK_ID) {
		SCH_Delete_Task(task_id_1sec);
		task_id_1sec = NO_TASK_ID;
	}
	if (task_id_250ms != NO_TASK_ID) {
		SCH_Delete_Task(task_id_250ms);
		task_id_250ms = NO_TASK_ID;
	}
	if (task_id_500ms != NO_TASK_ID) {
		SCH_Delete_Task(task_id_500ms);
		task_id_500ms = NO_TASK_ID;
	}
	if (task_id_status != NO_TASK_ID) {
		SCH_Delete_Task(task_id_status);
		task_id_status = NO_TASK_ID;
	}
	if (task_id_traffic_light != NO_TASK_ID) {
		SCH_Delete_Task(task_id_traffic_light);
		task_id_traffic_light = NO_TASK_ID;
	}
}

void fsm_traffic_light()
{
    switch (current_mode) {
        case MODE_INIT:
        	if (1) // -> AUTO_RED_GREEN
			{
				init_auto_red_green();
				current_auto_state = STATE_AUTO_RED_GREEN;
				current_mode = MODE_AUTO;

			}
			break;
        case MODE_AUTO:
            fsm_auto_sub_run();
            if (isButtonPressed(&button0)) // Chuyển sang CONFIG
            {
                init_red_time_config();
                current_config_state = STATE_CONFIG_RED;
                current_mode = MODE_CONFIG;
            }
            else if (isButtonPressed(&button1)) // Chuyển sang BLINKY
            {
                init_amber_blinky();
                current_mode = MODE_BLINKY;
            }
            else if (isButtonPressed(&button2)) // Chuyển sang MANUAL
            {

                if (current_auto_state == STATE_AUTO_RED_GREEN)
                {
                    init_manual_red_green();
                    current_manual_state = STATE_MAN_RED_GREEN;
                    current_mode = MODE_MANUAL;
                }
                else if (current_auto_state == STATE_AUTO_GREEN_RED)
                {
                    init_manual_green_red();
                    current_manual_state = STATE_MAN_GREEN_RED;
                    current_mode = MODE_MANUAL;
                }
                else if (current_auto_state == STATE_AUTO_RED_AMBER)
				{
					init_manual_red_amber();
					current_manual_state = STATE_MAN_RED_AMBER;
					current_mode = MODE_MANUAL;
				}
                else if (current_auto_state == STATE_AUTO_AMBER_RED)
				{
					init_manual_amber_red();
					current_manual_state = STATE_MAN_AMBER_RED;
					current_mode = MODE_MANUAL;
				}
            }
            break;

        case MODE_MANUAL:
            fsm_manual_sub_run();
            if (isButtonPressed(&button2))
            {
                if(current_manual_state == STATE_MAN_GREEN_RED || current_manual_state == STATE_MAN_AMBER_RED)
                {
                    init_auto_red_green();
                    current_auto_state = STATE_AUTO_RED_GREEN;
                }
                else
                {
                    init_auto_green_red();
                    current_auto_state = STATE_AUTO_GREEN_RED;
                }
                current_mode = MODE_AUTO;
            }
            break;

        case MODE_CONFIG:
            fsm_config_sub_run();
            break;

        case MODE_BLINKY:
            amber_blinky();
            if (isButtonPressed(&button1))
            {
                init_auto_red_green();
                current_auto_state = STATE_AUTO_RED_GREEN;
                current_mode = MODE_AUTO;
            }
            break;

        default:
            current_mode = MODE_INIT;
            break;
    }
}

void fsm_auto_sub_run()
{
    switch (current_auto_state)
    {
        case STATE_AUTO_RED_GREEN:
            auto_red_green();

            if (traffic_light_state_changed)
            {
                traffic_light_state_changed = 0;
                init_auto_red_amber();
                current_auto_state = STATE_AUTO_RED_AMBER;
            }
            break;

        case STATE_AUTO_RED_AMBER:
            auto_red_amber();
            if (traffic_light_state_changed)
            {
                traffic_light_state_changed = 0;
                init_auto_green_red();
                current_auto_state = STATE_AUTO_GREEN_RED;
            }
            break;

        case STATE_AUTO_GREEN_RED:
            auto_green_red();
            if (traffic_light_state_changed)
            {
                traffic_light_state_changed = 0;
                init_auto_amber_red();
                current_auto_state = STATE_AUTO_AMBER_RED;
            }
            break;

        case STATE_AUTO_AMBER_RED:
            auto_amber_red();
            if (traffic_light_state_changed)
            {
                traffic_light_state_changed = 0;
                init_auto_red_green();
                current_auto_state = STATE_AUTO_RED_GREEN;
            }
            break;
    }
}


void fsm_manual_sub_run()
{
    switch (current_manual_state)
    {
        case STATE_MAN_RED_GREEN:
            manual_red_green();

            if (isButtonPressed(&button1))
            {
                init_manual_red_amber();
                current_manual_state = STATE_MAN_RED_AMBER;
            }
            break;

        case STATE_MAN_RED_AMBER:
            manual_red_amber();
            if (traffic_light_state_changed)
            {
                traffic_light_state_changed = 0;
                init_manual_green_red();
                current_manual_state = STATE_MAN_GREEN_RED;
            }
            break;

        case STATE_MAN_GREEN_RED:
            manual_green_red();
            if (isButtonPressed(&button1))
            {
                init_manual_amber_red();
                current_manual_state = STATE_MAN_AMBER_RED;
            }
            break;

        case STATE_MAN_AMBER_RED:
            manual_amber_red();
            if (traffic_light_state_changed)
            {
                traffic_light_state_changed = 0;
                init_manual_red_green();
                current_manual_state = STATE_MAN_RED_GREEN;
            }
            break;
    }
}


void fsm_config_sub_run()
{
    switch (current_config_state)
    {
        case STATE_CONFIG_RED:
            red_time_config();

            if (isButtonPressed(&button0))
            {
                init_amber_time_config();
                current_config_state = STATE_CONFIG_AMBER;
            }
            else if (red_temp_time != red_time)
            {
                init_red_time_config_change();
                current_config_state = STATE_CONFIG_RED_CHANGE;
            }
            break;

        case STATE_CONFIG_RED_CHANGE:
            red_time_config_change();

            if (isButtonPressed(&button0))
            {
                init_amber_time_config();
                current_config_state = STATE_CONFIG_AMBER;
            }
            else if (red_temp_time == red_time)
            {
                init_red_time_config();
                current_config_state = STATE_CONFIG_RED;
            }
            break;

        case STATE_CONFIG_AMBER:
            amber_time_config();

            if (isButtonPressed(&button0))
            {
                init_green_time_config();
                current_config_state = STATE_CONFIG_GREEN;
            }
            else if (amber_temp_time != amber_time)
            {
                init_amber_time_config_change();
                current_config_state = STATE_CONFIG_AMBER_CHANGE;
            }
            break;

        case STATE_CONFIG_AMBER_CHANGE:
            amber_time_config_change();

            if (isButtonPressed(&button0))
            {
                init_green_time_config();
                current_config_state = STATE_CONFIG_GREEN;
            }
            else if (amber_temp_time == amber_time)
            {
                init_amber_time_config();
                current_config_state = STATE_CONFIG_AMBER;
            }
            break;

        case STATE_CONFIG_GREEN:
            green_time_config();

            if (isButtonPressed(&button0))
            {
                init_auto_red_green();
                current_auto_state = STATE_AUTO_RED_GREEN;
                current_mode = MODE_AUTO;
            }
            else if (green_temp_time != green_time)
            {
                init_green_time_config_change();
                current_config_state = STATE_CONFIG_GREEN_CHANGE;
            }
            break;

        case STATE_CONFIG_GREEN_CHANGE:
            green_time_config_change();

            if (isButtonPressed(&button0))
            {
                init_auto_red_green();
                current_auto_state = STATE_AUTO_RED_GREEN;
                current_mode = MODE_AUTO;
            }
            else if (green_temp_time == green_time)
            {
                init_green_time_config();
                current_config_state = STATE_CONFIG_GREEN;
            }
            break;
    }
}

void turn_red_on(){
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_OFF);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_OFF);
}

void turn_amber_on(){
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_OFF);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_OFF);
}

void turn_green_on(){
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_ON);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_ON);
}


void turn_on_red_green()
{
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_OFF);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_ON);
}

void turn_on_red_amber()
{
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_OFF);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_OFF);
}

void turn_on_green_red()
{
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_ON);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_OFF);
}

void turn_on_amber_red()
{
	HAL_GPIO_WritePin(LED_RED_0_GPIO_Port, LED_RED_0_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_YEL_0_GPIO_Port, LED_YEL_0_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_GRN_0_GPIO_Port, LED_GRN_0_Pin, LED_OFF);

	HAL_GPIO_WritePin(LED_RED_1_GPIO_Port, LED_RED_1_Pin, LED_ON);
	HAL_GPIO_WritePin(LED_YEL_1_GPIO_Port, LED_YEL_1_Pin, LED_OFF);
	HAL_GPIO_WritePin(LED_GRN_1_GPIO_Port, LED_GRN_1_Pin, LED_OFF);
}


void init_auto_red_green(){
	clear_periodic_tasks();
	task_id_traffic_light = SCH_Add_Task(task_traffic_light_transition, green_time*1000, 0);
	resetButton(&button0);
	resetButton(&button1);
	resetButton(&button2);

	set_on_4digits();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
	task_id_1sec = SCH_Add_Task(task_update_counter, TIME_1SEC, TIME_1SEC);

	counter_way0 = red_time;
	counter_way1 = green_time;

	update_led_7seg_buffer();
}

void auto_red_green(){
	if (1){
		turn_on_red_green();
	}
}

void init_auto_red_amber(){
	clear_periodic_tasks();
	task_id_traffic_light = SCH_Add_Task(task_traffic_light_transition, amber_time*1000, 0);
	resetButton(&button0);
	resetButton(&button1);
	resetButton(&button2);

	set_on_4digits();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
	task_id_1sec = SCH_Add_Task(task_update_counter, TIME_1SEC, TIME_1SEC);

	counter_way1 = amber_time;

	update_led_7seg_buffer();
}

void auto_red_amber(){
	if (1){
		turn_on_red_amber();
	}
}

void init_auto_green_red(){
	clear_periodic_tasks();
	task_id_traffic_light = SCH_Add_Task(task_traffic_light_transition, green_time*1000, 0);
	resetButton(&button0);
	resetButton(&button1);
	resetButton(&button2);

	set_on_4digits();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
	task_id_1sec = SCH_Add_Task(task_update_counter, TIME_1SEC, TIME_1SEC);

	counter_way0 = green_time;
	counter_way1 = red_time;

	update_led_7seg_buffer();
}

void auto_green_red(){
	if (1){
		turn_on_green_red();
	}
}

void init_auto_amber_red(){
	clear_periodic_tasks();
	task_id_traffic_light = SCH_Add_Task(task_traffic_light_transition, amber_time*1000, 0);
	resetButton(&button0);
	resetButton(&button1);
	resetButton(&button2);

	set_on_4digits();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
	task_id_1sec = SCH_Add_Task(task_update_counter, TIME_1SEC, TIME_1SEC);

	counter_way0 = amber_time;

	update_led_7seg_buffer();
}

void auto_amber_red(){
	if (1){
		turn_on_amber_red();
	}
}

void init_manual_red_green(){
	clear_periodic_tasks();
	resetButton(&button1);
	resetButton(&button2);
}

void manual_red_green(){
	if (1){
		unable_4digit();
		turn_on_red_green();
	}
}

void init_manual_red_amber(){
	clear_periodic_tasks();
	task_id_traffic_light = SCH_Add_Task(task_traffic_light_transition, amber_time * 1000, 0);
}

void manual_red_amber()
{
	if (1)
	{
		unable_4digit();
		turn_on_red_amber();
	}
}

void init_manual_green_red(){
	clear_periodic_tasks();
	resetButton(&button1);
	resetButton(&button2);
}
void manual_green_red(){
	if (1){
		unable_4digit();
		turn_on_green_red();
	}
}

void init_manual_amber_red(){
	clear_periodic_tasks();
	task_id_traffic_light = SCH_Add_Task(task_traffic_light_transition, amber_time * 1000, 0);
}

void manual_amber_red(){
	if (1){
		unable_4digit();
		turn_on_amber_red();
	}
}

void init_red_time_config(){
	clear_periodic_tasks();
	resetButton(&button0);
	resetButton(&button3);
	red_temp_time = red_time;

	turn_red_on();
	task_id_250ms = SCH_Add_Task(task_blink_250ms, TIME_250MS, TIME_250MS);
	set_on_4digits();
	counter_way0 = red_temp_time;
	counter_way1 = 9;
	update_led_7seg_buffer();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
}

void red_time_config(){
	if (1){
		if (isButtonPressed(&button1)){
			++red_temp_time;
			if (red_temp_time > MAX_COUNTER){
				red_temp_time = MIN_COUNTER;
			}
		}
		if (isButtonLongPressed(&button1)){
			red_temp_time = red_temp_time + 5;
			if (red_temp_time > MAX_COUNTER){
				red_temp_time = MAX_COUNTER;
			}
		}

		if (isButtonPressed(&button2)){
			--red_temp_time;
			if (red_temp_time < MIN_COUNTER){
				red_temp_time = MAX_COUNTER;
			}
		}
		if (isButtonLongPressed(&button2)){
			red_temp_time = red_temp_time - 5;
			if (red_temp_time < MIN_COUNTER){
				red_temp_time = MIN_COUNTER;
			}
		}

		counter_way0 = red_temp_time;
		update_led_7seg_buffer();
	}
}

void init_red_time_config_change(){
	clear_periodic_tasks();
	resetButton(&button0);
	resetButton(&button2);
	resetButton(&button3);

	turn_red_on();
	task_id_250ms = SCH_Add_Task(task_blink_250ms, TIME_250MS, TIME_250MS);

	set_on_4digits();
	counter_way0 = red_time;
	counter_way1 = 10;
	update_led_7seg_buffer();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);

	task_id_status = SCH_Add_Task(task_status_update, TIME_STATUS, TIME_STATUS);
}


void red_time_config_change(){
	if (1){
		if (isButtonPressed(&button3)){
			if (red_temp_time > amber_time){
				red_time = red_temp_time;
				green_time = red_time - amber_time;
			}
		}

		if (isButtonPressed(&button1)){
			++red_temp_time;
			if (red_temp_time > MAX_COUNTER){
				red_temp_time = MIN_COUNTER;
			}
		}
		if (isButtonLongPressed(&button1)){
			red_temp_time = red_temp_time + 5;
			if (red_temp_time > MAX_COUNTER){
				red_temp_time = MAX_COUNTER;
			}
		}

		if (isButtonPressed(&button2)){
			--red_temp_time;
			if (red_temp_time < MIN_COUNTER){
				red_temp_time = MAX_COUNTER;
			}
		}
		if (isButtonLongPressed(&button2)){
			red_temp_time = red_temp_time - 5;
			if (red_temp_time < MIN_COUNTER){
				red_temp_time = MIN_COUNTER;
			}
		}


		counter_way0 = red_temp_time;
		update_led_7seg_buffer();
	}
}

void init_amber_time_config(){
	clear_periodic_tasks();
	resetButton(&button0);
	resetButton(&button3);
	amber_temp_time = amber_time;

	turn_amber_on();
	task_id_250ms = SCH_Add_Task(task_blink_amber_250ms, TIME_250MS, TIME_250MS);
	set_on_4digits();
	counter_way0 = amber_temp_time;
	counter_way1 = 11;
	update_led_7seg_buffer();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
}
void amber_time_config(){
	if (1){
		if(isButtonPressed(&button1)){
			++amber_temp_time;
			if(amber_temp_time > MAX_COUNTER) amber_temp_time = MIN_COUNTER;
		}
		if(isButtonLongPressed(&button1)){
			amber_temp_time = amber_temp_time + 5;
			if(amber_temp_time > MAX_COUNTER) amber_temp_time = MAX_COUNTER;
		}

		if(isButtonPressed(&button2)){
			--amber_temp_time;
			if(amber_temp_time < MIN_COUNTER) amber_temp_time = MAX_COUNTER;
		}
		if(isButtonLongPressed(&button2)){
			amber_temp_time = amber_temp_time - 5;
			if(amber_temp_time < MIN_COUNTER) amber_temp_time = MIN_COUNTER;
		}

		counter_way0 = amber_temp_time;
		update_led_7seg_buffer();
	}
}

void init_amber_time_config_change(){
	clear_periodic_tasks();
	resetButton(&button0);
	resetButton(&button2);
	resetButton(&button3);

	turn_amber_on();
	task_id_250ms = SCH_Add_Task(task_blink_amber_250ms, TIME_250MS, TIME_250MS);

	set_on_4digits();
	counter_way0 = amber_time;
	counter_way1 = 12;
	update_led_7seg_buffer();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);

	task_id_status = SCH_Add_Task(task_status_update, TIME_STATUS, TIME_STATUS);
}

void amber_time_config_change(){
	if (1){
		if (isButtonPressed(&button3)){
			if(amber_temp_time < red_time){
				amber_time = amber_temp_time;
				green_time = red_time - amber_time;
			}
		}

		if(isButtonPressed(&button1)){
			++amber_temp_time;
			if(amber_temp_time > MAX_COUNTER) amber_temp_time = MIN_COUNTER;
		}
		if(isButtonLongPressed(&button1)){
			amber_temp_time = amber_temp_time + 5;
			if(amber_temp_time > MAX_COUNTER) amber_temp_time = MAX_COUNTER;
		}

		if(isButtonPressed(&button2)){
			--amber_temp_time;
			if(amber_temp_time < MIN_COUNTER) amber_temp_time = MAX_COUNTER;
		}
		if(isButtonLongPressed(&button2)){
			amber_temp_time = amber_temp_time - 5;
			if(amber_temp_time < MIN_COUNTER) amber_temp_time = MIN_COUNTER;
		}


		counter_way0 = amber_temp_time;
		update_led_7seg_buffer();
	}
}

void init_green_time_config()
{
	clear_periodic_tasks();
	resetButton(&button0);
	resetButton(&button3);
	green_temp_time = green_time;

	turn_green_on();
	task_id_250ms = SCH_Add_Task(task_blink_green_250ms, TIME_250MS, TIME_250MS);
	set_on_4digits();
	counter_way0 = green_temp_time;
	counter_way1 = 13;
	update_led_7seg_buffer();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);
}
void green_time_config(){
	if (1){
		if(isButtonPressed(&button1)){
			++green_temp_time;
			if(green_temp_time > MAX_COUNTER) green_temp_time = MIN_COUNTER;
		}
		if(isButtonLongPressed(&button1)){
			green_temp_time = green_temp_time + 5;
			if(green_temp_time > MAX_COUNTER) green_temp_time = MAX_COUNTER;
		}

		if(isButtonPressed(&button2)){
			--green_temp_time;
			if(green_temp_time < MIN_COUNTER) green_temp_time = MAX_COUNTER;
		}
		if(isButtonLongPressed(&button2)){
			green_temp_time = green_temp_time - 5;
			if(green_temp_time < MIN_COUNTER) green_temp_time = MIN_COUNTER;
		}

		counter_way0 = green_temp_time;
		update_led_7seg_buffer();
	}
}


void init_green_time_config_change(){
	clear_periodic_tasks();
	resetButton(&button0);
	resetButton(&button2);
	resetButton(&button3);

	turn_green_on();
	task_id_250ms = SCH_Add_Task(task_blink_green_250ms, TIME_250MS, TIME_250MS);

	set_on_4digits();
	counter_way0 = green_time;
	counter_way1 = 14;
	update_led_7seg_buffer();
	task_id_7seg = SCH_Add_Task(task_display_7seg, TIME_7SEG, TIME_7SEG);

	task_id_status = SCH_Add_Task(task_status_update, TIME_STATUS, TIME_STATUS);
}

void green_time_config_change(){
	if (1){
		if (isButtonPressed(&button3)){
			if(green_temp_time < red_time){
				green_time = green_temp_time;
				amber_time = red_time - green_time;
			}
		}

		if(isButtonPressed(&button1)){
			++green_temp_time;
			if(green_temp_time > MAX_COUNTER) green_temp_time = MIN_COUNTER;
		}
		if(isButtonLongPressed(&button1)){
			green_temp_time = green_temp_time + 5;
			if(green_temp_time > MAX_COUNTER) green_temp_time = MAX_COUNTER;
		}

		if(isButtonPressed(&button2)){
			--green_temp_time;
			if(green_temp_time < MIN_COUNTER) green_temp_time = MAX_COUNTER;
		}
		if(isButtonLongPressed(&button2)){
			green_temp_time = green_temp_time - 5;
			if(green_temp_time < MIN_COUNTER) green_temp_time = MIN_COUNTER;
		}


		counter_way0 = green_temp_time;
		update_led_7seg_buffer();
	}
}

void init_amber_blinky(){
	clear_periodic_tasks();
	resetButton(&button1);
	turn_amber_on();
	unable_4digit();
	task_id_500ms = SCH_Add_Task(task_blink_amber_500ms, TIME_500MS, TIME_500MS);
}

void amber_blinky(){
	// Blinking is handled by scheduler task
}

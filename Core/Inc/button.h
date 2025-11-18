#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"
#include "common.h"


struct ButtonStruct {
	int keyBuffer[4];
	int timeOutForPressed;
	int isPressed;
	int isLongPressed;
	GPIO_TypeDef* Port;
	uint16_t Pin;
};



extern struct ButtonStruct button0;
extern struct ButtonStruct button1;
extern struct ButtonStruct button2;
extern struct ButtonStruct button3;

void getKeyInput(struct ButtonStruct* button);
int  isButtonPressed(struct ButtonStruct* button);
int  isButtonLongPressed(struct ButtonStruct* button);
void resetButton(struct ButtonStruct* button);
void subKeyProcess(struct ButtonStruct* button);


#endif /* INC_BUTTON_H_ */

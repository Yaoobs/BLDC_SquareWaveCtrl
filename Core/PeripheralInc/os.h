#ifndef __OS_H
#define __OS_H

#include "main.h"
#include "tim.h"

#define SD_CTR(PIN)   HAL_GPIO_WritePin(GPIOF,GPIO_PIN_10,PIN);
void UpperBridageCtrl(float U_PWM,float V_PWM,float W_PWM);
void LowerBridageCtrl(uint8_t U,uint8_t V,uint8_t W);
extern uint32_t  HallTIMUpdateCnt; 

#endif

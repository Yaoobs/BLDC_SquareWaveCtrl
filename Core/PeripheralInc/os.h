#ifndef __OS_H
#define __OS_H

#include "main.h"
#include "tim.h"

#define SD_CTR(PIN)   HAL_GPIO_WritePin(GPIOF,GPIO_PIN_10,PIN);
#define KEY0_GPIO_PORT                  GPIOE
#define KEY0_GPIO_PIN                   GPIO_PIN_2

#define KEY1_GPIO_PORT                  GPIOE
#define KEY1_GPIO_PIN                   GPIO_PIN_3

#define KEY2_GPIO_PORT                  GPIOE
#define KEY2_GPIO_PIN                   GPIO_PIN_4

#define KEY0        HAL_GPIO_ReadPin(KEY0_GPIO_PORT, KEY0_GPIO_PIN)     /* 读取KEY0引脚 */
#define KEY1        HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN)     /* 读取KEY1引脚 */
#define KEY2        HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN)     /* 读取KEY2引脚 */

#define KEY0_PRES    1              /* KEY0按下 */
#define KEY1_PRES    2              /* KEY1按下 */
#define KEY2_PRES    3              /* KEY2按下 */

void UpperBridageCtrl(float U_PWM,float V_PWM,float W_PWM);
void LowerBridageCtrl(uint8_t U,uint8_t V,uint8_t W);
extern uint32_t  HallTIMUpdateCnt; 
extern void os_init(void);
extern uint8_t key_scan(uint8_t mode);     /* 按键扫描函数 */



#endif

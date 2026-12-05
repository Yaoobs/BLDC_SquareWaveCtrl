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

#define ADC_CH_NUM                          5                                                   /* 需要转换的通道数目 */
#define ADC_COLL                            50                                                  /* 单采集次数 */
#define ADC_SUM                             ADC_CH_NUM * ADC_COLL                               /* 总采集次数 */

#define ADC2CURT    (float)(3.3f/4.096f/0.12f)
#define ADC2VBUS    (float)(3.3f*25/4096)
#define NUM_CLEAR(para,val)     {if(para >= val){para=0;}}
#define FirstOrderRC_LPF(Yn_1,Xn,a) Yn_1 = (1-a)*Yn_1 + a*Xn;   /* Yn:out;Xn:in;a:系数 */

void UpperBridageCtrl(float U_PWM,float V_PWM,float W_PWM);
void LowerBridageCtrl(uint8_t U,uint8_t V,uint8_t W);
extern uint32_t  HallTIMUpdateCnt; 
extern int16_t adc_amp_un[3];
extern float adc_amp_bus;
extern void os_init(void);
extern uint8_t key_scan(uint8_t mode);     /* 按键扫描函数 */
extern uint16_t g_adc_val[ADC_CH_NUM];
extern float get_temp(uint16_t para);                                  /* 获取温度值 */


#endif

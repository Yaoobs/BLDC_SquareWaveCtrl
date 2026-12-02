
#include "os.h"

uint32_t PWMUpdateCnt = 0;                  /* PWM 更新中断计数 */

/* 设置三相上桥 PWM 占空比函数 */
void UpperBridageCtrl(float U_PWM, float V_PWM, float W_PWM)
{
    uint16_t U_ccr;
    uint16_t V_ccr;
    uint16_t W_ccr;

    U_ccr = (uint16_t)((U_PWM) * 10499);                            /* 缩放到 CCR 值，ARR = 10499，62.5us */
    V_ccr = (uint16_t)((V_PWM) * 10499);
    W_ccr = (uint16_t)((W_PWM) * 10499);

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, U_ccr);   /* 更新 U 相 CCR */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, V_ccr);   /* 更新 V 相 CCR */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, W_ccr);   /* 更新 W 相 CCR */
}



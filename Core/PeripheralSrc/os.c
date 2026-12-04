
#include "os.h"
#include "BLDC_MC.h"

uint32_t PWMUpdateCnt = 0;                  /* PWM 更新中断计数 */

void os_init()
{
	/* 启动 TIM1 计数 + 更新中断（输出仍按 SD_MosCtr 控制） */
	HAL_TIM_Base_Start_IT(&htim1);

	/* 启动三路霍尔输入捕获 */
	HAL_TIM_IC_Start_IT(&htim5, TIM_CHANNEL_1);
	HAL_TIM_IC_Start_IT(&htim5, TIM_CHANNEL_2);
	HAL_TIM_IC_Start_IT(&htim5, TIM_CHANNEL_3);

	/* 使能 TIM5 更新中断，供 10 ms 溢出计数使用 */
	__HAL_TIM_ENABLE_IT(&htim5, TIM_IT_UPDATE);
}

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

 /*UVW三相低边Mos控制函数*/
void LowerBridageCtrl(uint8_t U,uint8_t V,uint8_t W)
{

 //U相低边Mos控制
 if(U==0){
 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
	 
 }
 else{
 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);
	 
 }

 //V相低边Mos控制
 if(V==0){
 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_RESET);
	 
 }
 else{
 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_SET);
	 
 }	
 
 //W相低边Mos控制
 if(W==0){
 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);
	 
 }
 else{
 
	 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);
	 
 }
 
	
}

uint32_t  HallTIMUpdateCnt = 0;                  /*HALL定时器TIM5更新中断计数*/
uint32_t  HallICCnt = 0;                         /*HALL定时器TIM5输入捕获中断计数*/

/* 定时器输入捕获中断处理回调函数 */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{

    if (htim->Instance == TIM5)
    {
			HallICCnt++;                                                  //霍尔输入捕获计数值，用于调试用
			HallCurrentCnt = __HAL_TIM_GET_COUNTER(htim);                 //获取当前计数器里面的计数值，用于计算转速
			HallUpdateCnt = HallTIMUpdateCnt;                             //读取更新中断的计数(PWM里面计数)，用于计算转速
      Hall1_Level = (uint8_t)HAL_GPIO_ReadPin(GPIOH,GPIO_PIN_10);   //读取HAL_A状态
      Hall2_Level = (uint8_t)HAL_GPIO_ReadPin(GPIOH,GPIO_PIN_11);   //读取HAL_B状态
      Hall3_Level = (uint8_t)HAL_GPIO_ReadPin(GPIOH,GPIO_PIN_12);   //读取HAL_C状态

			
		  //调用HALL捕获中断的函数
      Task_HALLInterrup();

			
			
    }
		
		
}

/**
 * @brief  HAL库的定时器更新中断回调函数（TIM1 与 TIM5 共用）
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM1)
    {
        static uint8_t sd_mos_ctr_prev = 0;                             /* 上一拍的桥驱使能状态 */

        PWMUpdateCnt++;                                                 /* PWM更新中断计数 */

        /* 读取三路霍尔电平，供 Task_PWMInterrup() 使用 */
        Hall1_Level = (uint8_t)HAL_GPIO_ReadPin(GPIOH, GPIO_PIN_10);    /* U 相霍尔 */
        Hall2_Level = (uint8_t)HAL_GPIO_ReadPin(GPIOH, GPIO_PIN_11);    /* V 相霍尔 */
        Hall3_Level = (uint8_t)HAL_GPIO_ReadPin(GPIOH, GPIO_PIN_12);    /* W 相霍尔 */

        //PWM更新中断调用的函数，也就是62.5us调用一次
        Task_PWMInterrup();

			
			
        /* 更新桥驱芯片的使能 */
        SD_CTR(SD_MosCtr);

        /* 根据 SD_MosCtr 切换 PWM 通道输出 */
        if (SD_MosCtr == 1)
        {
            /* 只在“停 -> 开”的瞬间强制更新一次。
               不能在每次更新中断里都调用 HAL_TIM_GenerateEvent(UG)：UG 会再次置位 UIF，
               中断返回后立刻重入，形成 TIM1 中断风暴，主循环和 SysTick 全部被饿死。 */
            if (sd_mos_ctr_prev == 0)
            {
                __HAL_TIM_SET_COUNTER(&htim1, 0);                      /* CNT 清零，从周期起点开始 */
                HAL_TIM_GenerateEvent(&htim1, TIM_EVENTSOURCE_UPDATE); /* 立刻把预装载的 CCR 搬到影子寄存器 */
            }

            /* 使能三个 PWM 主输出通道 */
            TIM_CCxChannelCmd(TIM1, TIM_CHANNEL_1, TIM_CCx_ENABLE);             /* U 相上桥 */
            TIM_CCxChannelCmd(TIM1, TIM_CHANNEL_2, TIM_CCx_ENABLE);             /* V 相上桥 */
            TIM_CCxChannelCmd(TIM1, TIM_CHANNEL_3, TIM_CCx_ENABLE);             /* W 相上桥 */
            __HAL_TIM_MOE_ENABLE(&htim1);                              /* 高级定时器必须使能 MOE */
        }
        else
        {
            /* 从开到停：只关通道，不动 CEN，保证计数器继续跑、更新中断继续触发 */
            TIM_CCxChannelCmd(TIM1, TIM_CHANNEL_1, TIM_CCx_DISABLE);            /* 关 U 相上桥 */
            TIM_CCxChannelCmd(TIM1, TIM_CHANNEL_2, TIM_CCx_DISABLE);            /* 关 V 相上桥 */
            TIM_CCxChannelCmd(TIM1, TIM_CHANNEL_3, TIM_CCx_DISABLE);            /* 关 W 相上桥 */
            __HAL_TIM_MOE_DISABLE(&htim1);                             /* 关 MOE，通道不再输出 */
        }

        sd_mos_ctr_prev = SD_MosCtr;                                   /* 记录本拍状态，供下一拍判断停->开 */

				
        /* 把下桥电平写入 GPIO，把上桥占空比写入 CCR */
        LowerBridageCtrl(UL_Level, VL_Level, WL_Level);                         /* 下桥 GPIO 控制 */
        UpperBridageCtrl(UH_DutyCycle, VH_DutyCycle, WH_DutyCycle);             /* 上桥 PWM 占空比 */
    }

		
		//HALL的定时器TIM5更新中断的计数
    if (htim->Instance == TIM5)
    {
			
        HallTIMUpdateCnt++;       /* TIM5（霍尔捕获）更新中断计数（10ms累加一次），HALL捕获时算转速用 */
			
    }
}

/**
 * @brief       按键扫描函数
 * @note        该函数有响应优先级(同时按下多个按键): WK_UP > KEY2 > KEY1 > KEY0!!
 * @param       mode:0 / 1, 具体含义如下:
 *   @arg       0,  不支持连续按(当按键按下不放时, 只有第一次调用会返回键值,
 *                  必须松开以后, 再次按下才会返回其他键值)
 *   @arg       1,  支持连续按(当按键按下不放时, 每次调用该函数都会返回键值)
 * @retval      键值, 定义如下:
 *              KEY0_PRES, 1, KEY0按下
 *              KEY1_PRES, 2, KEY1按下
 *              KEY2_PRES, 3, KEY2按下
 *              WKUP_PRES, 4, WKUP按下
 */
uint8_t key_scan(uint8_t mode)
{
    static uint8_t key_up = 1;  /* 按键按松开标志 */
    uint8_t keyval = 0;

    if (mode) key_up = 1;       /* 支持连按 */

    if (key_up && (KEY0 == 0 || KEY1 == 0 || KEY2 == 0))  /* 按键松开标志为1, 且有任意一个按键按下了 */
    {
        HAL_Delay(10);           /* 去抖动 */
        key_up = 0;

        if (KEY0 == 0)  keyval = KEY0_PRES;

        if (KEY1 == 0)  keyval = KEY1_PRES;

        if (KEY2 == 0)  keyval = KEY2_PRES;

    }
    else if (KEY0 == 1 && KEY1 == 1 && KEY2 == 1)         /* 没有任何按键按下, 标记按键松开 */
    {
        key_up = 1;
    }

    return keyval;              /* 返回键值 */
}

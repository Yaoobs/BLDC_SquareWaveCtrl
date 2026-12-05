
#include "os.h"
#include "BLDC_MC.h"
#include "adc.h"
#include "math.h"

uint32_t PWMUpdateCnt = 0;                  /* PWM 更新中断计数 */
uint16_t g_adc_value[ADC_CH_NUM * ADC_COLL] = {0};     /* 存储ADC原始值 */
uint16_t g_adc_val[ADC_CH_NUM];                     /* ADC平均值存放数组 */

/* 停机状态下电流采集使用 */
#define ADC_AMP_OFFSET_TIMES 50    
uint16_t adc_amp_offset[3][ADC_AMP_OFFSET_TIMES+1];
uint8_t adc_amp_offset_p = 0;
int16_t adc_amp[3];
int16_t adc_amp_un[3];
float adc_amp_bus = 0.0f;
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
	
	HAL_TIM_Base_Start_IT(&htim6);                       /* 使能通用定时器x和及其更新中断：TIM_IT_UPDATE */
    __HAL_TIM_CLEAR_IT(&htim6,TIM_IT_UPDATE);            /* 清除更新中断标志位 */
	
    HAL_ADC_Start_DMA(&hadc1,(uint32_t *)g_adc_value,ADC_CH_NUM * ADC_COLL);
}

extern uint16_t g_adc_value[ADC_CH_NUM * ADC_COLL];
/**
 * @brief       计算ADC的平均值（滤波）
 * @param       * p ：存放ADC值的指针地址
 * @note        此函数对电压、温度、电流对应的ADC值进行滤波
 * @retval      无
 */
void calc_adc_val(uint16_t * p)
{
    uint32_t temp[ADC_CH_NUM] = {0,0,0};             /* 定义一个缓存数组 */
    int i,j;                                         /* 循环采集ADC_COLL次数 */
    for(i=0;i<ADC_COLL;i++)                          /* 根据ADC通道数循环获取，并累加 */
    {
        for(j=0;j<ADC_CH_NUM;j++)                    /* 将采集到的ADC值，各通道进行累加 */
        {
            temp[j] += g_adc_value[j+i*ADC_CH_NUM];
        }
    }
    for(j=0;j<ADC_CH_NUM;j++)
    {
        temp[j] /= ADC_COLL;                         /* 获取平均值 */
        p[j] = temp[j];                              /* 存到*p */
    }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    if (hadc->Instance == ADC1)                     /* 大约2.6ms采集完成进入中断 */
    { 
        HAL_ADC_Stop_DMA(&hadc1);    /* 关闭DMA转换 */
        calc_adc_val(g_adc_val);                    /* ADC数值转换 */
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)&g_adc_value, (uint32_t)(ADC_SUM)); /* 再启动DMA转换 */
    }
}

/*************************************    第二部分    电压电流温度采集    **********************************************/
/*
    Rt = Rp *exp(B*(1/T1-1/T2))

    Rt 是热敏电阻在T1温度下的阻值；
    Rp是热敏电阻在T2常温下的标称阻值；
    exp是e的n次方，e是自然常数，就是自然对数的底数，近似等于 2.7182818；
    B值是热敏电阻的重要参数，教程中用到的热敏电阻B值为3380；
    这里T1和T2指的是开尔文温度，T2是常温25℃，即(273.15+25)K
    T1就是所求的温度
*/
/**
 * @brief       计算温度值
 * @param       para: 温度采集对应ADC通道的值（已滤波）
 * @note        计算温度分为两步：
                1.根据ADC采集到的值计算当前对应的Rt
                2.根据Rt计算对应的温度值
 * @retval      温度值
 */
const float Rp = 10000.0f;          /* 10K */
const float T2 = (273.15f + 25.0f); /* T2 */
const float Bx = 3380.0f;           /* B */
const float Ka = 273.15f;
float get_temp(uint16_t para)
{
    float Rt;
    float temp;
    Rt = 3.3f / (para * 3.3f / 4096.0f / 4700.0f) - 4700.0f;
    /* like this R=5000, T2=273.15+25,B=3470, RT=5000*EXP(3470*(1/T1-1/(273.15+25)) */
    temp = Rt / Rp;
    temp = log(temp);       /* ln(Rt/Rp) */
    temp /= Bx;             /* ln(Rt/Rp)/B */
    temp += (1.0f / T2);
    temp = 1.0f / (temp);
    temp -= Ka;
    return temp;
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
		
		/******************************* 三相电流计算 *******************************/
		if(ActualSpd>0)
		{
			uint8_t i;
			volatile uint16_t adc_val_m1[ADC_CH_NUM];
			for(i=0; i<3; i++)
            {
                adc_val_m1[i] = g_adc_val[i+2];         /* UVW三相ADC通道 */
                adc_amp[i] = adc_val_m1[i] - adc_amp_offset[i][ADC_AMP_OFFSET_TIMES];

               if(adc_amp[i] >= 0)                      /* 去除反电动势引起的负电流数据 */
               adc_amp_un[i] = adc_amp[i];
            }
			 /* 运算母线电流（母线电流为任意两个有开关动作的相电流之和）*/
            if(Hall1_Level == 1 && Hall2_Level == 0 && Hall3_Level == 1)//0x05
            {
                adc_amp_bus = (adc_amp_un[0] + adc_amp_un[1])*ADC2CURT; /* UV */
            }
            else if(Hall1_Level == 0 && Hall2_Level == 0 && Hall3_Level == 1)//0x01
            {
                adc_amp_bus = (adc_amp_un[0] + adc_amp_un[2])*ADC2CURT; /* UW */
            }
            else if(Hall1_Level == 0 && Hall2_Level == 1 && Hall3_Level == 1)//0x03
            {
                adc_amp_bus = (adc_amp_un[1]+ adc_amp_un[2])*ADC2CURT;  /* VW */
            }
            else if(Hall1_Level == 0 && Hall2_Level == 1 && Hall3_Level == 0)//0x02
            {
                adc_amp_bus = (adc_amp_un[0]+ adc_amp_un[1])*ADC2CURT;  /* UV */
            }
            else if(Hall1_Level == 1 && Hall2_Level == 1 && Hall3_Level == 0)//0x06
            {
                adc_amp_bus= (adc_amp_un[0]+ adc_amp_un[2])*ADC2CURT;   /* WU */
            }
            else if(Hall1_Level == 1 && Hall2_Level == 0 && Hall3_Level == 0)//0x04
            {
                adc_amp_bus= (adc_amp_un[2]+ adc_amp_un[1])*ADC2CURT;   /* WV */
            }
		}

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
	
    if(htim->Instance == TIM6)
    {
		if(ActualSpd==0)
		{
            uint8_t i;
            uint32_t avg[3] = {0,0,0};
            adc_amp_offset[0][adc_amp_offset_p] = g_adc_val[2];     /* 得到还未开始运动时三相的基准电压 */
            adc_amp_offset[1][adc_amp_offset_p] = g_adc_val[3];
            adc_amp_offset[2][adc_amp_offset_p] = g_adc_val[4];

            adc_amp_offset_p++;
            NUM_CLEAR(adc_amp_offset_p,ADC_AMP_OFFSET_TIMES);       /* 最大采集ADC_AMP_OFFSET_TIMES次，超过即从0开始继续采集 */
            for(i = 0; i < ADC_AMP_OFFSET_TIMES; i++)               /* 将采集的每个通道值累加 */
            {
                avg[0] += adc_amp_offset[0][i];
                avg[1] += adc_amp_offset[1][i];
                avg[2] += adc_amp_offset[2][i];
            }
            for(i = 0; i < 3; i++)                                  /* 取平均即软件滤波 */
            {
                avg[i] /= ADC_AMP_OFFSET_TIMES;
                adc_amp_offset[i][ADC_AMP_OFFSET_TIMES] = avg[i];   /* 得到还未开始运动时的基准电压 */
            }
		}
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

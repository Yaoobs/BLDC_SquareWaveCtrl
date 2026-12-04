/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "BLDC_MC.h"
#include "os.h"
#include "debug.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static float debug_target_spd = 0.0f;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM5_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

	BLDC_MC_initialize();
	os_init();

	TargetSpd = 0;

#if DEBUG_ENABLE                                                /* 开启调试*/
    debug_init();                                               /* PID调试初始化*/
    debug_send_motorcode(BLDC_MOTOR );                          /* 直流无刷电机 */
    debug_send_motorstate(IDLE_STATE);                          /* 电机空闲 */
    /* 初始化同步数据（选择第x组PIDX,目标速度地址,P,I,D参数）到上位机 */
    debug_send_initdata(TYPE_PID1,(float*)(&debug_target_spd),CFG_MC_Kp,CFG_MC_Ki,CFG_MC_Kd);/* 速度环PID参数（PID1）*/
#endif

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  uint8_t key;
	  uint8_t debug_cmd = 0;                   /* 存放上位机指令 */
	  key = key_scan(0);
      if(key == KEY0_PRES)                /* ����KEY0�ٶ�Ŀ��ֵ++ */
		{
			debug_target_spd  += 500;  
		}  else if(key == KEY1_PRES)           /* ����KEY1�ٶ�Ŀ��ֵ-- */
        {
			debug_target_spd  -= 500; 
		}
		
#if DEBUG_ENABLE
        /* Debug发送部分 */
        /* 主要显示参数 */
//        debug_send_valtage(0);              /* 发送电压 */
        debug_send_speed(ActualSpd);                      /* 发送速度 */
//        debug_send_temp(50,0);               /* 发送电机温度、驱动板温度 */
//        debug_send_current(0,0,0); /* 发送电流 */
        /* 电流波形和速度波形 */
        debug_send_wave_data(1,(int16_t)ActualSpd);       /* 选择通道1 发送实际速度 */
        debug_send_wave_data(2,(int16_t)TargetSpd);            /* 选择通道2 发送实际速度 */
//        debug_send_wave_data(3,0);                     /* 选择通道3 发送实际电流U */
//        debug_send_wave_data(4,0);                     /* 选择通道4 发送实际电流V */
//        debug_send_wave_data(5,0);                     /* 选择通道5 发送实际电流W */
//        debug_send_wave_data(6,0);                     /* 选择通道6 发送实际母线电流 */
        /* Debug接收部分 */
        debug_receive_pid(TYPE_PID1,(float*)&CFG_MC_Kp,/* 查询接收PID助手的PID1参数 */
                          (float*)&CFG_MC_Ki,(float*)&CFG_MC_Kd);
		 /* 建议加限幅/斜率，防止上位机直接给一个大速度 */
//		debug_set_point_range(3000.0f, -3000.0f, 65535.0f);
        debug_cmd = debug_receive_ctrl_code();                      /* 读取命令 */
        if(debug_cmd == HALT_CODE)                                  /* 停机 */
        {
            debug_target_spd  = 0;
        }
        else if(debug_cmd == RUN_CODE)                              /* 运行 */
        {
            debug_target_spd  = 500;  
            debug_send_motorstate(RUN_STATE);                       /* 电机运行 */
        }
        else if (debug_cmd == BREAKED)                              /* 刹车（电机停止 点击电机运行才可解除） */
        {
            debug_target_spd  = 0;
            debug_send_motorstate(BREAKED_STATE);                   /* 电机刹车 */
        }
#endif
		 TargetSpd = (int16_T)debug_target_spd;
	  
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

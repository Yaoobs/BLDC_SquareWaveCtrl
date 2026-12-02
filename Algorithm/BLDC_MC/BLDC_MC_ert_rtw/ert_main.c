/*
 * File: ert_main.c
 *
 * Code generated for Simulink model 'BLDC_MC'.
 *
 * Model version                  : 1.71
 * Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
 * C/C++ source code generated on : Sat Sep 26 19:37:49 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include <stdio.h>
#include "BLDC_MC.h"                   /* Model header file */

/* Example use case for call to exported function: Task_PWMInterrup */
extern void sample_usage_Task_PWMInterrup(void);
void sample_usage_Task_PWMInterrup(void)
{
  /* Set task inputs here */

  /* Call to exported function */
  Task_PWMInterrup();

  /* Read function outputs here */
}

/* Example use case for call to exported function: Task_HALLInterrup */
extern void sample_usage_Task_HALLInterrup(void);
void sample_usage_Task_HALLInterrup(void)
{
  /* Set task inputs here */

  /* Call to exported function */
  Task_HALLInterrup();

  /* Read function outputs here */
}

/*
 * The example main function illustrates what is required by your
 * application code to initialize, execute, and terminate the generated code.
 * Attaching exported functions to a real-time clock is target specific.
 */
int_T main(int_T argc, const char *argv[])
{
  /* Unused arguments */
  (void)(argc);
  (void)(argv);

  /* Initialize model */
  BLDC_MC_initialize();
  while (rtmGetErrorStatus(BLDC_MC_M) == (NULL)) {
    /*  Perform application tasks here. */
  }

  /* Terminate model */
  BLDC_MC_terminate();
  return 0;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

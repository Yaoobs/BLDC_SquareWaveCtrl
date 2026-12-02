/*
 * File: BLDC_MC.h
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

#ifndef RTW_HEADER_BLDC_MC_h_
#define RTW_HEADER_BLDC_MC_h_
#ifndef BLDC_MC_COMMON_INCLUDES_
#define BLDC_MC_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* BLDC_MC_COMMON_INCLUDES_ */

#include <stddef.h>
#include "zero_crossing_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_BLDC_MC_T RT_MODEL_BLDC_MC_T;

/* Block signals (default storage) */
typedef struct {
  real32_T Abs;                        /* '<S18>/Abs' */
  real32_T ActSpd;                     /* '<S2>/SpdCal' */
  uint8_T Switch;                      /* '<S4>/Switch' */
  int8_T BLDCCtrlMod;                  /* '<S10>/BLDCMode' */
  boolean_T Switch_f;                  /* '<S16>/Switch' */
} B_BLDC_MC_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real32_T Delay_DSTATE;               /* '<S14>/Delay' */
  real32_T Delay_DSTATE_n;             /* '<S25>/Delay' */
  real32_T Delay_DSTATE_j;             /* '<S24>/Delay' */
  real32_T Delay_DSTATE_k;             /* '<S23>/Delay' */
  uint32_T Delay_DSTATE_p;             /* '<S19>/Delay' */
  uint32_T counter;                    /* '<S3>/Scheduler' */
  uint32_T LastHallUpdateCnt;          /* '<S2>/SpdCal' */
  uint16_T LastHallCurrentCnt;         /* '<S2>/SpdCal' */
  uint8_T Delay_DSTATE_f;              /* '<S16>/Delay' */
  uint8_T Delay_DSTATE_h;              /* '<S4>/Delay' */
  boolean_T Delay1_DSTATE;             /* '<S16>/Delay1' */
  boolean_T Delay2_DSTATE;             /* '<S16>/Delay2' */
  boolean_T Delay3_DSTATE;             /* '<S16>/Delay3' */
  uint8_T is_active_c3_BLDC_MC;        /* '<S10>/BLDCMode' */
  uint8_T is_c3_BLDC_MC;               /* '<S10>/BLDCMode' */
  uint8_T LastHallStatus;              /* '<S2>/SpdCal' */
  boolean_T icLoad;                    /* '<S25>/Delay' */
  boolean_T icLoad_g;                  /* '<S24>/Delay' */
  boolean_T LastClearTIMCntFlag;       /* '<S2>/SpdCal' */
} DW_BLDC_MC_T;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState Delay_Reset_ZCE;          /* '<S25>/Delay' */
  ZCSigState Delay_Reset_ZCE_a;        /* '<S23>/Delay' */
} PrevZCX_BLDC_MC_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real32_T Gain;                 /* '<S24>/Gain' */
  const real32_T Gain_e;               /* '<S22>/Gain' */
  const real32_T Gain_j;               /* '<S25>/Gain' */
  const real32_T Gain_g;               /* '<S26>/Gain' */
  const int16_T Gain_f;                /* '<S10>/Gain' */
} ConstB_BLDC_MC_T;

/* Real-time Model Data Structure */
struct tag_RTM_BLDC_MC_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_BLDC_MC_T BLDC_MC_B;

/* Block states (default storage) */
extern DW_BLDC_MC_T BLDC_MC_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_BLDC_MC_T BLDC_MC_PrevZCX;
extern const ConstB_BLDC_MC_T BLDC_MC_ConstB;/* constant block i/o */

/*
 * Exported Global Signals
 *
 * Note: Exported global signals are block signals with an exported global
 * storage class designation.  Code generation will declare the memory for
 * these signals and export their symbols.
 *
 */
extern int16_T TargetSpd;              /* '<Root>/TargetSpd' */
extern uint8_T Hall1_Level;            /* '<Root>/Hall1_Level' */
extern uint8_T Hall2_Level;            /* '<Root>/Hall2_Level' */
extern uint8_T Hall3_Level;            /* '<Root>/Hall3_Level' */
extern uint16_T HallCurrentCnt;        /* '<Root>/HallCurrentCnt' */
extern uint32_T HallUpdateCnt;         /* '<Root>/HallUpdateCnt' */
extern real32_T UH_DutyCycle;          /* '<S11>/PhasCtrl' */
extern real32_T VH_DutyCycle;          /* '<S11>/PhasCtrl' */
extern real32_T WH_DutyCycle;          /* '<S11>/PhasCtrl' */
extern real32_T ActualSpd;             /* '<S10>/Switch' */
extern real32_T PIDOut;                /* '<S18>/Switch' */
extern uint8_T UL_Level;               /* '<S11>/PhasCtrl' */
extern uint8_T VL_Level;               /* '<S11>/PhasCtrl' */
extern uint8_T WL_Level;               /* '<S11>/PhasCtrl' */
extern uint8_T SD_MosCtr;              /* '<S10>/BLDCMode' */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real32_T CFG_MC_DebugDutyCyle;  /* Variable: CFG_MC_DebugDutyCyle
                                        * Referenced by: '<S18>/Constant11'
                                        */
extern real32_T CFG_MC_Kd;             /* Variable: CFG_MC_Kd
                                        * Referenced by: '<S18>/Constant2'
                                        */
extern real32_T CFG_MC_Ki;             /* Variable: CFG_MC_Ki
                                        * Referenced by: '<S18>/Constant1'
                                        */
extern real32_T CFG_MC_Kp;             /* Variable: CFG_MC_Kp
                                        * Referenced by: '<S18>/Constant'
                                        */
extern real32_T CFG_MC_PID_RateLim;    /* Variable: CFG_MC_PID_RateLim
                                        * Referenced by: '<S18>/Constant13'
                                        */
extern real32_T CFG_MC_SpdFilter;      /* Variable: CFG_MC_SpdFilter
                                        * Referenced by: '<S10>/Constant1'
                                        */

/* Model entry point functions */
extern void BLDC_MC_initialize(void);
extern void BLDC_MC_terminate(void);

/* Exported entry point function */
extern void Task_HALLInterrup(void);

/* Exported entry point function */
extern void Task_PWMInterrup(void);

/* Real-time Model object */
extern RT_MODEL_BLDC_MC_T *const BLDC_MC_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S17>/Data Type Duplicate' : Unused code path elimination
 * Block '<S17>/Data Type Propagation' : Unused code path elimination
 * Block '<S28>/Data Type Duplicate' : Unused code path elimination
 * Block '<S28>/Data Type Propagation' : Unused code path elimination
 * Block '<S29>/Data Type Duplicate' : Unused code path elimination
 * Block '<S29>/Data Type Propagation' : Unused code path elimination
 * Block '<S30>/Data Type Duplicate' : Unused code path elimination
 * Block '<S30>/Data Type Propagation' : Unused code path elimination
 * Block '<S27>/Data Type Duplicate' : Unused code path elimination
 * Block '<S27>/Data Type Propagation' : Unused code path elimination
 * Block '<S5>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S18>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S18>/Constant10' : Unused code path elimination
 * Block '<S18>/Constant9' : Unused code path elimination
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'BLDC_MC'
 * '<S1>'   : 'BLDC_MC/BLDC_MC'
 * '<S2>'   : 'BLDC_MC/BLDC_MC/HALLInterrup_Task'
 * '<S3>'   : 'BLDC_MC/BLDC_MC/PWMInterrup_Task'
 * '<S4>'   : 'BLDC_MC/BLDC_MC/HALLInterrup_Task/HallRollingCntCal'
 * '<S5>'   : 'BLDC_MC/BLDC_MC/HALLInterrup_Task/HallStatusDet'
 * '<S6>'   : 'BLDC_MC/BLDC_MC/HALLInterrup_Task/SpdCal'
 * '<S7>'   : 'BLDC_MC/BLDC_MC/HALLInterrup_Task/HallRollingCntCal/Compare To Constant'
 * '<S8>'   : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/Scheduler'
 * '<S9>'   : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_HighFrq_62_5us'
 * '<S10>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms'
 * '<S11>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_HighFrq_62_5us/MosPhaseControl'
 * '<S12>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_HighFrq_62_5us/MosPhaseControl/HallStatusDet'
 * '<S13>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_HighFrq_62_5us/MosPhaseControl/PhasCtrl'
 * '<S14>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/1stOrderFilter'
 * '<S15>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/BLDCMode'
 * '<S16>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/HallStopTimeoutDet'
 * '<S17>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/Saturation Dynamic'
 * '<S18>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop'
 * '<S19>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/HallStopTimeoutDet/Debouncing'
 * '<S20>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/Compare To Constant'
 * '<S21>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/Compare To Constant1'
 * '<S22>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl'
 * '<S23>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/RateLimt'
 * '<S24>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/DPart'
 * '<S25>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/IPart'
 * '<S26>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/PPart'
 * '<S27>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/Saturation Dynamic'
 * '<S28>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/DPart/Saturation Dynamic'
 * '<S29>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/IPart/Saturation Dynamic'
 * '<S30>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/PIDControl/PPart/Saturation Dynamic'
 * '<S31>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/RateLimt/SaturationDynamic'
 * '<S32>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/RateLimt/SaturationDynamic/input'
 * '<S33>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/RateLimt/SaturationDynamic/max'
 * '<S34>'  : 'BLDC_MC/BLDC_MC/PWMInterrup_Task/trig_MidFrq_1ms/SpdLoop/RateLimt/SaturationDynamic/min'
 */
#endif                                 /* RTW_HEADER_BLDC_MC_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

/*
 * File: BLDC_MC.c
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

#include "BLDC_MC.h"
#include "rtwtypes.h"
#include <math.h>
#include "zero_crossing_types.h"

/* Named constants for Chart: '<S10>/BLDCMode' */
#define BLDC_MC_IN_CCW                 ((uint8_T)1U)
#define BLDC_MC_IN_CW                  ((uint8_T)2U)
#define BLDC_MC_IN_Stop                ((uint8_T)3U)
#ifndef UCHAR_MAX
#include <limits.h>
#endif

#if ( UCHAR_MAX != (0xFFU) ) || ( SCHAR_MAX != (0x7F) )
#error Code was generated for compiler with different sized uchar/char. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( USHRT_MAX != (0xFFFFU) ) || ( SHRT_MAX != (0x7FFF) )
#error Code was generated for compiler with different sized ushort/short. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( UINT_MAX != (0xFFFFFFFFU) ) || ( INT_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized uint/int. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( ULONG_MAX != (0xFFFFFFFFU) ) || ( LONG_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized ulong/long. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

/* Exported block signals */
int16_T TargetSpd;                     /* '<Root>/TargetSpd' */
uint8_T Hall1_Level;                   /* '<Root>/Hall1_Level' */
uint8_T Hall2_Level;                   /* '<Root>/Hall2_Level' */
uint8_T Hall3_Level;                   /* '<Root>/Hall3_Level' */
uint16_T HallCurrentCnt;               /* '<Root>/HallCurrentCnt' */
uint32_T HallUpdateCnt;                /* '<Root>/HallUpdateCnt' */
real32_T UH_DutyCycle;                 /* '<S11>/PhasCtrl' */
real32_T VH_DutyCycle;                 /* '<S11>/PhasCtrl' */
real32_T WH_DutyCycle;                 /* '<S11>/PhasCtrl' */
real32_T ActualSpd;                    /* '<S10>/Switch' */
real32_T PIDOut;                       /* '<S18>/Switch' */
uint8_T UL_Level;                      /* '<S11>/PhasCtrl' */
uint8_T VL_Level;                      /* '<S11>/PhasCtrl' */
uint8_T WL_Level;                      /* '<S11>/PhasCtrl' */
uint8_T SD_MosCtr;                     /* '<S10>/BLDCMode' */

/* Exported block parameters */
real32_T CFG_MC_DebugDutyCyle = 0.0F;  /* Variable: CFG_MC_DebugDutyCyle
                                        * Referenced by: '<S18>/Constant11'
                                        */
real32_T CFG_MC_Kd = 0.0005F;             /* Variable: CFG_MC_Kd
                                        * Referenced by: '<S18>/Constant2'
                                        */
real32_T CFG_MC_Ki = 0.001F;           /* Variable: CFG_MC_Ki
                                        * Referenced by: '<S18>/Constant1'
                                        */
real32_T CFG_MC_Kp = 0.015F;           /* Variable: CFG_MC_Kp
                                        * Referenced by: '<S18>/Constant'
                                        */
real32_T CFG_MC_PID_RateLim = 1.0E-4F; /* Variable: CFG_MC_PID_RateLim
                                        * Referenced by: '<S18>/Constant13'
                                        */
real32_T CFG_MC_SpdFilter = 0.02F;     /* Variable: CFG_MC_SpdFilter
                                        * Referenced by: '<S10>/Constant1'
                                        */

/* Invariant block signals (default storage) */
const ConstB_BLDC_MC_T BLDC_MC_ConstB = {
  -0.05F,                              /* '<S24>/Gain' */
  -0.35F,                              /* '<S22>/Gain' */
  -0.05F,                              /* '<S25>/Gain' */
  -0.35F,                              /* '<S26>/Gain' */
  -3200                                /* '<S10>/Gain' */
};

/* Block signals (default storage) */
B_BLDC_MC_T BLDC_MC_B;

/* Block states (default storage) */
DW_BLDC_MC_T BLDC_MC_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_BLDC_MC_T BLDC_MC_PrevZCX;

/* Real-time model */
static RT_MODEL_BLDC_MC_T BLDC_MC_M_;
RT_MODEL_BLDC_MC_T *const BLDC_MC_M = &BLDC_MC_M_;
static void mul_wide_su32(int32_T in0, uint32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo);
static uint32_T mul_usu32_sat(int32_T a, uint32_T b);

/* Forward declaration for local functions */
static void BLDC_MC_MotorDirDet(const uint8_T *Add);
static void mul_wide_su32(int32_T in0, uint32_T in1, uint32_T *ptrOutBitsHi,
  uint32_T *ptrOutBitsLo)
{
  uint32_T absIn0;
  uint32_T in0Hi;
  uint32_T in1Hi;
  uint32_T in1Lo;
  uint32_T outBitsLo;
  uint32_T productHiLo;
  uint32_T productLoHi;
  absIn0 = in0 < 0 ? ~(uint32_T)in0 + 1U : (uint32_T)in0;
  in0Hi = absIn0 >> 16U;
  absIn0 &= 65535U;
  in1Hi = in1 >> 16U;
  in1Lo = in1 & 65535U;
  productHiLo = in0Hi * in1Lo;
  productLoHi = absIn0 * in1Hi;
  absIn0 *= in1Lo;
  in1Lo = 0U;
  outBitsLo = (productLoHi << /*MW:OvBitwiseOk*/ 16U) + /*MW:OvCarryOk*/ absIn0;
  if (outBitsLo < absIn0) {
    in1Lo = 1U;
  }

  absIn0 = outBitsLo;
  outBitsLo += /*MW:OvCarryOk*/ productHiLo << /*MW:OvBitwiseOk*/ 16U;
  if (outBitsLo < absIn0) {
    in1Lo++;
  }

  absIn0 = (((productLoHi >> 16U) + (productHiLo >> 16U)) + in0Hi * in1Hi) +
    in1Lo;
  if ((in1 != 0U) && (in0 < 0)) {
    absIn0 = ~absIn0;
    outBitsLo = ~outBitsLo;
    outBitsLo++;
    if (outBitsLo == 0U) {
      absIn0++;
    }
  }

  *ptrOutBitsHi = absIn0;
  *ptrOutBitsLo = outBitsLo;
}

static uint32_T mul_usu32_sat(int32_T a, uint32_T b)
{
  uint32_T result;
  uint32_T u32_chi;
  mul_wide_su32(a, b, &u32_chi, &result);
  if ((int32_T)u32_chi >= 0) {
    if (u32_chi) {
      result = MAX_uint32_T;
    }
  } else {
    result = 0U;
  }

  return result;
}

/* Function for Chart: '<S2>/SpdCal' */
static void BLDC_MC_MotorDirDet(const uint8_T *Add)
{
  if (((*Add != 2) || (BLDC_MC_DW.LastHallStatus != 3)) && ((*Add != 6) ||
       (BLDC_MC_DW.LastHallStatus != 2)) && ((*Add != 4) ||
       (BLDC_MC_DW.LastHallStatus != 6)) && ((*Add != 5) ||
       (BLDC_MC_DW.LastHallStatus != 4)) && ((*Add != 1) ||
       (BLDC_MC_DW.LastHallStatus != 5)) && ((*Add != 3) ||
       (BLDC_MC_DW.LastHallStatus != 1))) {
    if (((*Add == 5) && (BLDC_MC_DW.LastHallStatus == 1)) || ((*Add == 4) &&
         (BLDC_MC_DW.LastHallStatus == 5)) || ((*Add == 6) &&
         (BLDC_MC_DW.LastHallStatus == 4)) || ((*Add == 2) &&
         (BLDC_MC_DW.LastHallStatus == 6)) || ((*Add == 3) &&
         (BLDC_MC_DW.LastHallStatus == 2)) || ((*Add == 1) &&
         (BLDC_MC_DW.LastHallStatus == 3))) {
      BLDC_MC_B.ActSpd = -BLDC_MC_B.ActSpd;
    } else if (TargetSpd <= 0) {
      /* Inport: '<Root>/TargetSpd' */
      if (TargetSpd < 0) {
        BLDC_MC_B.ActSpd = -BLDC_MC_B.ActSpd;
      } else {
        BLDC_MC_B.ActSpd = 0.0F;
      }

      /* End of Inport: '<Root>/TargetSpd' */
    }
  }
}

/* Model step function */
void Task_HALLInterrup(void)
{
  int32_T tmp;
  uint32_T qY;
  uint32_T qY_0;
  uint8_T Add;

  /* RootInportFunctionCallGenerator generated from: '<Root>/Task_HALLInterrup' incorporates:
   *  SubSystem: '<S1>/HALLInterrup_Task'
   */
  /* Sum: '<S5>/Add' incorporates:
   *  ArithShift: '<S5>/Shift Arithmetic1'
   *  ArithShift: '<S5>/Shift Arithmetic2'
   *  Inport: '<Root>/Hall1_Level'
   *  Inport: '<Root>/Hall2_Level'
   *  Inport: '<Root>/Hall3_Level'
   */
  Add = (uint8_T)((uint8_T)((uint8_T)(Hall2_Level << 1) + Hall1_Level) +
                  (uint8_T)(Hall3_Level << 2));

  /* Chart: '<S2>/SpdCal' incorporates:
   *  Inport: '<Root>/HallCurrentCnt'
   *  Inport: '<Root>/HallUpdateCnt'
   */
  if (BLDC_MC_B.Switch_f != BLDC_MC_DW.LastClearTIMCntFlag) {
    BLDC_MC_DW.LastClearTIMCntFlag = BLDC_MC_B.Switch_f;
    BLDC_MC_DW.LastHallCurrentCnt = HallCurrentCnt;
    BLDC_MC_DW.LastHallUpdateCnt = HallUpdateCnt;
    BLDC_MC_B.ActSpd = 0.0F;
  } else {
    if (BLDC_MC_DW.LastHallUpdateCnt == HallUpdateCnt) {
      /*  (60/2/360)*60/(counter*1us) */
      BLDC_MC_B.ActSpd = (real32_T)(5.0 / ((real_T)(HallCurrentCnt -
        BLDC_MC_DW.LastHallCurrentCnt) * 0.000001));
    } else {
      /*  (60/2/360)*60/(counter*1us) */
      tmp = (HallCurrentCnt - BLDC_MC_DW.LastHallCurrentCnt) + 10000;
      if (tmp < 0) {
        tmp = 0;
      }

      qY_0 = HallUpdateCnt - /*MW:OvSatOk*/ BLDC_MC_DW.LastHallUpdateCnt;
      if (qY_0 > HallUpdateCnt) {
        qY_0 = 0U;
      }

      qY = qY_0 - /*MW:OvSatOk*/ 1U;
      if (qY_0 - 1U > qY_0) {
        qY = 0U;
      }

      qY_0 = (uint32_T)tmp + /*MW:OvSatOk*/ mul_usu32_sat(10000, qY);
      if (qY_0 < (uint32_T)tmp) {
        qY_0 = MAX_uint32_T;
      }

      BLDC_MC_B.ActSpd = (real32_T)(5.0 / ((real_T)qY_0 * 0.000001));
    }

    BLDC_MC_DW.LastHallCurrentCnt = HallCurrentCnt;
    BLDC_MC_DW.LastHallUpdateCnt = HallUpdateCnt;
  }

  BLDC_MC_MotorDirDet(&Add);

  /* End of Chart: '<S2>/SpdCal' */

  /* Sum: '<S4>/Add' incorporates:
   *  Constant: '<S4>/Constant'
   *  Delay: '<S4>/Delay'
   */
  BLDC_MC_B.Switch = (uint8_T)(BLDC_MC_DW.Delay_DSTATE_h + 1);

  /* Switch: '<S4>/Switch' incorporates:
   *  Constant: '<S7>/Constant'
   *  RelationalOperator: '<S7>/Compare'
   */
  if (BLDC_MC_B.Switch > 99) {
    /* Sum: '<S4>/Add' incorporates:
     *  Constant: '<S4>/Constant1'
     *  Switch: '<S4>/Switch'
     */
    BLDC_MC_B.Switch = 0U;
  }

  /* End of Switch: '<S4>/Switch' */

  /* Update for Delay: '<S4>/Delay' */
  BLDC_MC_DW.Delay_DSTATE_h = BLDC_MC_B.Switch;

  /* End of Outputs for RootInportFunctionCallGenerator generated from: '<Root>/Task_HALLInterrup' */
}

/* Model step function */
void Task_PWMInterrup(void)
{
  real32_T rtb_Divide;
  real32_T rtb_Minus;
  real32_T rtb_Product_ik;
  uint32_T qY;
  int16_T rtb_Switch2_a;
  boolean_T rtb_LogicalOperator3;
  boolean_T rtb_LogicalOperator_e;
  boolean_T rtb_RelationalOperator;
  boolean_T rtb_RelationalOperator_m;

  /* RootInportFunctionCallGenerator generated from: '<Root>/Task_PWMInterrup' incorporates:
   *  SubSystem: '<S1>/PWMInterrup_Task'
   */
  if (BLDC_MC_DW.counter % 16U == 15U) {
    /* Outputs for Function Call SubSystem: '<S3>/trig_MidFrq_1ms' */
    /* Sum: '<S14>/Add1' incorporates:
     *  Constant: '<S10>/Constant1'
     *  Delay: '<S14>/Delay'
     *  Product: '<S14>/Product'
     *  Sum: '<S14>/Add'
     */
    BLDC_MC_DW.Delay_DSTATE += (BLDC_MC_B.ActSpd - BLDC_MC_DW.Delay_DSTATE) *
      CFG_MC_SpdFilter;

    /* Switch: '<S17>/Switch2' incorporates:
     *  Constant: '<S10>/Constant'
     *  Inport: '<Root>/TargetSpd'
     *  RelationalOperator: '<S17>/LowerRelop1'
     *  RelationalOperator: '<S17>/UpperRelop'
     *  Switch: '<S17>/Switch'
     */
    if (TargetSpd > 3200) {
      rtb_Switch2_a = 3200;
    } else if (TargetSpd < BLDC_MC_ConstB.Gain_f) {
      /* Switch: '<S17>/Switch' */
      rtb_Switch2_a = BLDC_MC_ConstB.Gain_f;
    } else {
      rtb_Switch2_a = TargetSpd;
    }

    /* End of Switch: '<S17>/Switch2' */

    /* Chart: '<S10>/BLDCMode' */
    if (BLDC_MC_DW.is_active_c3_BLDC_MC == 0U) {
      BLDC_MC_DW.is_active_c3_BLDC_MC = 1U;
      BLDC_MC_DW.is_c3_BLDC_MC = BLDC_MC_IN_Stop;
      BLDC_MC_B.BLDCCtrlMod = 0;
      SD_MosCtr = 0U;
    } else {
      switch (BLDC_MC_DW.is_c3_BLDC_MC) {
       case BLDC_MC_IN_CCW:
        BLDC_MC_B.BLDCCtrlMod = -1;
        SD_MosCtr = 1U;
        if (rtb_Switch2_a == 0) {
          BLDC_MC_DW.is_c3_BLDC_MC = BLDC_MC_IN_Stop;
          BLDC_MC_B.BLDCCtrlMod = 0;
          SD_MosCtr = 0U;
        }
        break;

       case BLDC_MC_IN_CW:
        BLDC_MC_B.BLDCCtrlMod = 1;
        SD_MosCtr = 1U;
        if (rtb_Switch2_a == 0) {
          BLDC_MC_DW.is_c3_BLDC_MC = BLDC_MC_IN_Stop;
          BLDC_MC_B.BLDCCtrlMod = 0;
          SD_MosCtr = 0U;
        }
        break;

       default:
        /* case IN_Stop: */
        BLDC_MC_B.BLDCCtrlMod = 0;
        SD_MosCtr = 0U;
        if (rtb_Switch2_a > 0) {
          BLDC_MC_DW.is_c3_BLDC_MC = BLDC_MC_IN_CW;
          BLDC_MC_B.BLDCCtrlMod = 1;
          SD_MosCtr = 1U;
        } else if (rtb_Switch2_a < 0) {
          BLDC_MC_DW.is_c3_BLDC_MC = BLDC_MC_IN_CCW;
          BLDC_MC_B.BLDCCtrlMod = -1;
          SD_MosCtr = 1U;
        }
        break;
      }
    }

    /* End of Chart: '<S10>/BLDCMode' */

    /* RelationalOperator: '<S16>/Relational Operator' incorporates:
     *  Delay: '<S16>/Delay'
     */
    rtb_RelationalOperator = (BLDC_MC_B.Switch == BLDC_MC_DW.Delay_DSTATE_f);

    /* RelationalOperator: '<S19>/Relational Operator' incorporates:
     *  Constant: '<S16>/Constant1'
     *  Delay: '<S19>/Delay'
     */
    rtb_RelationalOperator_m = (BLDC_MC_DW.Delay_DSTATE_p < 600U);

    /* Logic: '<S19>/Logical Operator' */
    rtb_LogicalOperator_e = !rtb_RelationalOperator;

    /* Logic: '<S19>/Logical Operator3' incorporates:
     *  Logic: '<S19>/Logical Operator2'
     */
    rtb_LogicalOperator3 = ((!rtb_RelationalOperator_m) &&
      (!rtb_LogicalOperator_e));

    /* Switch: '<S19>/Switch' incorporates:
     *  Constant: '<S19>/Constant'
     *  Delay: '<S19>/Delay'
     *  Logic: '<S19>/Logical Operator1'
     *  Sum: '<S19>/Add'
     */
    if (rtb_LogicalOperator_e) {
      BLDC_MC_DW.Delay_DSTATE_p = 0U;
    } else {
      BLDC_MC_DW.Delay_DSTATE_p += (uint32_T)(rtb_RelationalOperator &&
        rtb_RelationalOperator_m);
    }

    /* End of Switch: '<S19>/Switch' */

    /* Switch: '<S16>/Switch' incorporates:
     *  Delay: '<S16>/Delay1'
     *  Logic: '<S16>/Logical Operator'
     *  Logic: '<S16>/Logical Operator1'
     */
    if (rtb_LogicalOperator3 && (!BLDC_MC_DW.Delay1_DSTATE)) {
      /* Switch: '<S16>/Switch' incorporates:
       *  Delay: '<S16>/Delay2'
       *  Logic: '<S16>/Logical Operator2'
       */
      BLDC_MC_B.Switch_f = !BLDC_MC_DW.Delay2_DSTATE;
    } else {
      /* Switch: '<S16>/Switch' incorporates:
       *  Delay: '<S16>/Delay3'
       */
      BLDC_MC_B.Switch_f = BLDC_MC_DW.Delay3_DSTATE;
    }

    /* End of Switch: '<S16>/Switch' */

    /* Switch: '<S10>/Switch' */
    if (rtb_LogicalOperator3) {
      /* Switch: '<S10>/Switch' incorporates:
       *  Constant: '<S10>/Constant2'
       */
      ActualSpd = 0.0F;
    } else {
      /* Switch: '<S10>/Switch' incorporates:
       *  Delay: '<S14>/Delay'
       */
      ActualSpd = BLDC_MC_DW.Delay_DSTATE;
    }

    /* End of Switch: '<S10>/Switch' */

    /* Sum: '<S18>/Minus' incorporates:
     *  DataTypeConversion: '<S18>/Data Type Conversion1'
     */
    rtb_Minus = (real32_T)rtb_Switch2_a - ActualSpd;

    /* Product: '<S26>/Product' incorporates:
     *  Constant: '<S18>/Constant'
     */
    rtb_Product_ik = rtb_Minus * CFG_MC_Kp;

    /* RelationalOperator: '<S20>/Compare' incorporates:
     *  Constant: '<S20>/Constant'
     */
    rtb_RelationalOperator = (BLDC_MC_B.BLDCCtrlMod != 0);

    /* Delay: '<S25>/Delay' */
    BLDC_MC_DW.icLoad = ((rtb_RelationalOperator &&
                          (BLDC_MC_PrevZCX.Delay_Reset_ZCE != POS_ZCSIG)) ||
                         BLDC_MC_DW.icLoad);
    BLDC_MC_PrevZCX.Delay_Reset_ZCE = rtb_RelationalOperator;
    if (BLDC_MC_DW.icLoad) {
      /* Sum: '<S25>/Add' incorporates:
       *  Constant: '<S18>/Constant8'
       */
      BLDC_MC_DW.Delay_DSTATE_n = 0.0F;
    }

    /* Sum: '<S25>/Add' incorporates:
     *  Constant: '<S18>/Constant1'
     *  Constant: '<S18>/Constant7'
     *  Delay: '<S25>/Delay'
     *  Product: '<S25>/Product'
     */
    BLDC_MC_DW.Delay_DSTATE_n += rtb_Minus * CFG_MC_Ki * 0.001F;

    /* Switch: '<S29>/Switch2' incorporates:
     *  Constant: '<S18>/Constant4'
     *  RelationalOperator: '<S29>/LowerRelop1'
     *  RelationalOperator: '<S29>/UpperRelop'
     *  Switch: '<S29>/Switch'
     */
    if (BLDC_MC_DW.Delay_DSTATE_n > 0.05F) {
      /* Sum: '<S25>/Add' */
      BLDC_MC_DW.Delay_DSTATE_n = 0.05F;
    } else if (BLDC_MC_DW.Delay_DSTATE_n < BLDC_MC_ConstB.Gain_j) {
      /* Sum: '<S25>/Add' incorporates:
       *  Switch: '<S29>/Switch'
       */
      BLDC_MC_DW.Delay_DSTATE_n = BLDC_MC_ConstB.Gain_j;
    }

    /* End of Switch: '<S29>/Switch2' */

    /* Delay: '<S24>/Delay' incorporates:
     *  Switch: '<S24>/Switch'
     */
    if (BLDC_MC_DW.icLoad_g) {
      BLDC_MC_DW.Delay_DSTATE_j = rtb_Minus;
    }

    /* Product: '<S24>/Divide' incorporates:
     *  Constant: '<S18>/Constant2'
     *  Constant: '<S18>/Constant7'
     *  Delay: '<S24>/Delay'
     *  Product: '<S24>/Product'
     *  Sum: '<S24>/Minus'
     */
    rtb_Divide = (rtb_Minus - BLDC_MC_DW.Delay_DSTATE_j) * CFG_MC_Kd / 0.001F;

    /* Switch: '<S30>/Switch2' incorporates:
     *  Constant: '<S18>/Constant3'
     *  RelationalOperator: '<S30>/LowerRelop1'
     *  RelationalOperator: '<S30>/UpperRelop'
     *  Switch: '<S30>/Switch'
     */
    if (rtb_Product_ik > 0.35F) {
      rtb_Product_ik = 0.35F;
    } else if (rtb_Product_ik < BLDC_MC_ConstB.Gain_g) {
      /* Switch: '<S30>/Switch' */
      rtb_Product_ik = BLDC_MC_ConstB.Gain_g;
    }

    /* Switch: '<S28>/Switch2' incorporates:
     *  Constant: '<S18>/Constant4'
     *  RelationalOperator: '<S28>/LowerRelop1'
     *  RelationalOperator: '<S28>/UpperRelop'
     *  Switch: '<S28>/Switch'
     */
    if (rtb_Divide > 0.05F) {
      rtb_Divide = 0.05F;
    } else if (rtb_Divide < BLDC_MC_ConstB.Gain) {
      /* Switch: '<S28>/Switch' */
      rtb_Divide = BLDC_MC_ConstB.Gain;
    }

    /* Sum: '<S22>/Add' incorporates:
     *  Switch: '<S28>/Switch2'
     *  Switch: '<S30>/Switch2'
     */
    rtb_Product_ik = (rtb_Product_ik + BLDC_MC_DW.Delay_DSTATE_n) + rtb_Divide;

    /* Delay: '<S23>/Delay' incorporates:
     *  Delay: '<S25>/Delay'
     */
    if (rtb_RelationalOperator && (BLDC_MC_PrevZCX.Delay_Reset_ZCE_a !=
         POS_ZCSIG)) {
      BLDC_MC_DW.Delay_DSTATE_k = 0.0F;
    }

    BLDC_MC_PrevZCX.Delay_Reset_ZCE_a = rtb_RelationalOperator;

    /* Switch: '<S27>/Switch2' incorporates:
     *  Constant: '<S18>/Constant5'
     *  RelationalOperator: '<S27>/LowerRelop1'
     *  RelationalOperator: '<S27>/UpperRelop'
     *  Switch: '<S27>/Switch'
     */
    if (rtb_Product_ik > 0.35F) {
      rtb_Product_ik = 0.35F;
    } else if (rtb_Product_ik < BLDC_MC_ConstB.Gain_e) {
      /* Switch: '<S27>/Switch' */
      rtb_Product_ik = BLDC_MC_ConstB.Gain_e;
    }

    /* Sum: '<S23>/Add' incorporates:
     *  Delay: '<S23>/Delay'
     *  Switch: '<S27>/Switch2'
     */
    rtb_Product_ik -= BLDC_MC_DW.Delay_DSTATE_k;

    /* If: '<S31>/If' incorporates:
     *  Constant: '<S18>/Constant13'
     *  Delay: '<S23>/Delay'
     *  Gain: '<S18>/Gain'
     *  Product: '<S23>/Product'
     *  Sum: '<S23>/Add1'
     */
    if (rtb_Product_ik > CFG_MC_PID_RateLim) {
      rtb_Product_ik = CFG_MC_PID_RateLim;
    } else if (rtb_Product_ik < -CFG_MC_PID_RateLim) {
      rtb_Product_ik = -CFG_MC_PID_RateLim;
    }

    BLDC_MC_DW.Delay_DSTATE_k += rtb_Product_ik;

    /* End of If: '<S31>/If' */

    /* Switch: '<S18>/Switch' incorporates:
     *  Constant: '<S18>/Constant11'
     *  Constant: '<S21>/Constant'
     *  RelationalOperator: '<S21>/Compare'
     */
    if (CFG_MC_DebugDutyCyle > 1.0E-5F) {
      /* Switch: '<S18>/Switch' */
      PIDOut = CFG_MC_DebugDutyCyle;
    } else {
      /* Switch: '<S18>/Switch' incorporates:
       *  Delay: '<S23>/Delay'
       */
      PIDOut = BLDC_MC_DW.Delay_DSTATE_k;
    }

    /* End of Switch: '<S18>/Switch' */

    /* Abs: '<S18>/Abs' */
    BLDC_MC_B.Abs = fabsf(PIDOut);

    /* Update for Delay: '<S16>/Delay' */
    BLDC_MC_DW.Delay_DSTATE_f = BLDC_MC_B.Switch;

    /* Update for Delay: '<S16>/Delay1' */
    BLDC_MC_DW.Delay1_DSTATE = rtb_LogicalOperator3;

    /* Update for Delay: '<S16>/Delay2' */
    BLDC_MC_DW.Delay2_DSTATE = BLDC_MC_B.Switch_f;

    /* Update for Delay: '<S16>/Delay3' */
    BLDC_MC_DW.Delay3_DSTATE = BLDC_MC_B.Switch_f;

    /* Update for Delay: '<S25>/Delay' */
    BLDC_MC_DW.icLoad = false;

    /* Update for Delay: '<S24>/Delay' */
    BLDC_MC_DW.icLoad_g = false;
    BLDC_MC_DW.Delay_DSTATE_j = rtb_Minus;

    /* End of Outputs for SubSystem: '<S3>/trig_MidFrq_1ms' */
  }

  /* Chart: '<S3>/Scheduler' incorporates:
   *  SubSystem: '<S3>/trig_HighFrq_62_5us'
   */
  /* Chart: '<S11>/PhasCtrl' incorporates:
   *  ArithShift: '<S12>/Shift Arithmetic1'
   *  ArithShift: '<S12>/Shift Arithmetic2'
   *  Inport: '<Root>/Hall1_Level'
   *  Inport: '<Root>/Hall2_Level'
   *  Inport: '<Root>/Hall3_Level'
   *  Sum: '<S12>/Add'
   */
  switch (BLDC_MC_B.BLDCCtrlMod) {
   case 1:
    switch ((uint8_T)((uint8_T)((uint8_T)(Hall2_Level << 1) + Hall1_Level) +
                      (uint8_T)(Hall3_Level << 2))) {
     case 1:
      UH_DutyCycle = BLDC_MC_B.Abs;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = 0.0F;
      UL_Level = 0U;
      VL_Level = 0U;
      WL_Level = 1U;
      break;

     case 2:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = BLDC_MC_B.Abs;
      WH_DutyCycle = 0.0F;
      UL_Level = 1U;
      VL_Level = 0U;
      WL_Level = 0U;
      break;

     case 3:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = BLDC_MC_B.Abs;
      WH_DutyCycle = 0.0F;
      UL_Level = 0U;
      VL_Level = 0U;
      WL_Level = 1U;
      break;

     case 4:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = BLDC_MC_B.Abs;
      UL_Level = 0U;
      VL_Level = 1U;
      WL_Level = 0U;
      break;

     case 5:
      UH_DutyCycle = BLDC_MC_B.Abs;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = 0.0F;
      UL_Level = 0U;
      VL_Level = 1U;
      WL_Level = 0U;
      break;

     case 6:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = BLDC_MC_B.Abs;
      UL_Level = 1U;
      VL_Level = 0U;
      WL_Level = 0U;
      break;
    }
    break;

   case -1:
    switch ((uint8_T)((uint8_T)((uint8_T)(Hall2_Level << 1) + Hall1_Level) +
                      (uint8_T)(Hall3_Level << 2))) {
     case 1:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = BLDC_MC_B.Abs;
      UL_Level = 1U;
      VL_Level = 0U;
      WL_Level = 0U;
      break;

     case 2:
      UH_DutyCycle = BLDC_MC_B.Abs;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = 0.0F;
      UL_Level = 0U;
      VL_Level = 1U;
      WL_Level = 0U;
      break;

     case 3:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = BLDC_MC_B.Abs;
      UL_Level = 0U;
      VL_Level = 1U;
      WL_Level = 0U;
      break;

     case 4:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = BLDC_MC_B.Abs;
      WH_DutyCycle = 0.0F;
      UL_Level = 0U;
      VL_Level = 0U;
      WL_Level = 1U;
      break;

     case 5:
      UH_DutyCycle = 0.0F;
      VH_DutyCycle = BLDC_MC_B.Abs;
      WH_DutyCycle = 0.0F;
      UL_Level = 1U;
      VL_Level = 0U;
      WL_Level = 0U;
      break;

     case 6:
      UH_DutyCycle = BLDC_MC_B.Abs;
      VH_DutyCycle = 0.0F;
      WH_DutyCycle = 0.0F;
      UL_Level = 0U;
      VL_Level = 0U;
      WL_Level = 1U;
      break;
    }
    break;

   default:
    /* BLDCCtrlMod=0 */
    UH_DutyCycle = 0.0F;
    VH_DutyCycle = 0.0F;
    WH_DutyCycle = 0.0F;
    UL_Level = 0U;
    VL_Level = 0U;
    WL_Level = 0U;
    break;
  }

  /* End of Chart: '<S11>/PhasCtrl' */
  if (BLDC_MC_DW.counter >= 1000000000U) {
    BLDC_MC_DW.counter = 0U;
  } else {
    qY = BLDC_MC_DW.counter + /*MW:OvSatOk*/ 1U;
    if (BLDC_MC_DW.counter + 1U < BLDC_MC_DW.counter) {
      qY = MAX_uint32_T;
    }

    BLDC_MC_DW.counter = qY;
  }

  /* End of Outputs for RootInportFunctionCallGenerator generated from: '<Root>/Task_PWMInterrup' */
}

/* Model initialize function */
void BLDC_MC_initialize(void)
{
  BLDC_MC_PrevZCX.Delay_Reset_ZCE = POS_ZCSIG;
  BLDC_MC_PrevZCX.Delay_Reset_ZCE_a = POS_ZCSIG;

  /* SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/Task_PWMInterrup' incorporates:
   *  SubSystem: '<S1>/PWMInterrup_Task'
   */
  /* SystemInitialize for Chart: '<S3>/Scheduler' incorporates:
   *  SubSystem: '<S3>/trig_MidFrq_1ms'
   */
  /* InitializeConditions for Delay: '<S16>/Delay3' */
  BLDC_MC_DW.Delay3_DSTATE = true;

  /* InitializeConditions for Delay: '<S25>/Delay' */
  BLDC_MC_DW.icLoad = true;

  /* InitializeConditions for Delay: '<S24>/Delay' */
  BLDC_MC_DW.icLoad_g = true;

  /* End of SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/Task_PWMInterrup' */
}

/* Model terminate function */
void BLDC_MC_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */

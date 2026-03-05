#include "mode.h"

uint32_t CB_TimeCelldelta = 0; // LifeTimes_CB_Time_Cell_1
uint8_t CB_Delay_cycles;       // CB:Delay cycles
int16_t Max_Qmax_Cell, Min_Qmax_Cell, Qmax_Pack;
uint8_t QIM_Delay_times; // QIM:Delay updates
uint16_t lastQmaxcyclecount, Qmaxcyclecount;
uint8_t CD_Delay_cycles;     // CD:Delay cycles
int32_t IntTemp, MosFetTemp; // Internal Temperature
uint16_t IntTempK;
uint8_t f_chg_smooth_comp = 0;
uint8_t f_rsoc_hold;
// uint16_t k_CEDV  ;

int8_t CellTemp_use_rsoc;
uint16_t chg_smooth_cur_CE;
uint8_t f_pinghua_work_state;

//  chg pinghua CEDV
uint8_t bit_chg_smooth_CE;

uint8_t pinghua_soc_start_CE;
uint8_t buchang_con_cnt_CE;
uint16_t temp_Cur_CE;
//  chg pinghua CEDV
uint32_t cur_qmax_chu_fcc;

uint8_t old_rsoc;
// Qmax
uint16_t QmaxControl;
uint16_t Cnt_update_soc_CEDV;

int32_t at_startqmax_cnt; // Start Count
int32_t at_endqmax_cnt;   // End  Count
int32_t QmaxCapcity_Calc; // QMax Capcity

int32_t QmaxCapcity_Calc_deadband;
uint8_t Qamx1InitSOC;
uint8_t Qamx2InitSOC;
uint8_t Qamx3InitSOC;
uint8_t Qamx4InitSOC;
uint8_t PackQamxInitSOC = 0;
uint8_t PackQamxEndSOC_leiji_Qcap_soc;

uint8_t PackQamxEndSOC = 0;
uint8_t Qamx1EndSOC;
uint8_t Qamx2EndSOC;
uint8_t Qamx3EndSOC;
uint8_t Qamx4EndSOC;

uint8_t calc_Res_k_EndSOC = 0;
uint16_t calc_Res_k_InitSOC_OCV;

int16_t g_QamxPack;
uint16_t QmaxUpdataCnt;
uint16_t Qmax1UpdataCnt;
uint16_t Qmax2UpdataCnt;
uint16_t Qmax3UpdataCnt;
uint16_t Qmax4UpdataCnt;
uint16_t LastQMaxUpdataCycle;
uint16_t LastQMaxUpdataValue;

uint8_t f_chg_dsg_confirmed = 0;

uint16_t qmax_CEDV_temp;
uint8_t f_cp_l_last_CEDV;

uint8_t f_CHG_CEDV = 0;
uint8_t f_DSG_CEDV = 0;
uint8_t f_relax_last_CEDV = 0;

uint8_t f_first_prepared;

volatile uint32_t COFF_delay = 0;
// CB
uint16_t ex_CB1Cnt = 0;
uint16_t ex_CB2Cnt = 0;
uint16_t ex_CB3Cnt = 0;
uint16_t ex_CB4Cnt = 0;
uint16_t acb_w; // Cell balance select flag

// uint16_t V_min_CEDV_last ;

uint8_t awork1_CEDV, awork2_CEDV, awork3_CEDV, awork4_CEDV;

const uint8_t acond_tbl[4] // Conditioning table
    = {DTDRV_CVBLC_CB_VC1, DTDRV_CVBLC_CB_VC2, DTDRV_CVBLC_CB_VC3, DTDRV_CVBLC_CB_VC4};

uint16_t CBstatus;

uint16_t twork1_out, twork2_out;
/*      void Calc_FCC_CEDV()     */

uint8_t b_aidx;
uint16_t k_CEDV = 1000;

uint16_t calc_Res_k_InitSOC;
uint16_t calc_static_k_InitRes;

uint16_t calc_k_initRES;
uint16_t calc_Res_k_EndRes;

// uint8_t i_j_CEDV = 0 ;
uint8_t f_discharge_CEDV_last;
/*    Calc_k_CEDV     */

uint16_t Res_Temp_CEDV_Inner_temp;

uint8_t f_relax_cal_k_CEDV_last;
uint8_t f_charge_cal_k_last;
uint8_t f_fulchg_fuldsg;

// uint16_t voltage_last_8_times_temp[6]  ;
uint16_t Res_Temp_CEDV_Inner[9] = {0};

int32_t Record_lrc_w_CEDV_fcc_show;
int32_t Record_lrc_w_CEDV_fcc_show_last;
int32_t Record_lrc_w_CEDV;

uint16_t t_com0f_CEDV;
int32_t dsg_CEDV_Record_lrc_w_update_k;
uint8_t SOC_CEDV;
// uint8_t f_yanshi_CEDV  ;
// uint8_t yanshi_CEDV_k ;

uint16_t calc_k_res_chabiao;
uint16_t calc_k_res_jisuan;

uint8_t calc_RES_soc_chabiao;

uint8_t calc_RES_soc_jisuan;
// uint32_t qmax_chu_fcc = 10000 ;

/*  full charge  */
uint16_t tfc_cnt_CEDV = 0;
uint32_t rc_integral_CEDV = 0;
uint16_t ful_dsg_cap_FCC;
/*  full charge  */

int16_t k_CEDV_average = 1000;

void AlarmWarning_Check(void)
{
    if (SafetyStatus(OC))
    {
        if (f_charge)
        {
            BatteryStatus(OCA) = ON;
        }
    }
    else
    {
        BatteryStatus(OCA) = OFF;
    }

    if (f_gs_tc)
    {
        // Condition: CLEAR V
        if (D_SOC_Flag_Config_A_TCCLEARV)
        {
            if (V_max <= D_TC_Clear_Voltage_Threshold)
            {
                f_gs_tc = OFF;
            }
        }
        // Condition: CLEAR RSOC
        if (D_SOC_Flag_Config_A_TCCLEARRSOC)
        {
            // if (t_com0d <= D_TC_Clear_RSOC_Threshold)
            // {
            //     f_gs_tc = OFF;
            // }

            if (SOC_CEDV_show <= D_TC_Clear_RSOC_Threshold)
            {
                f_gs_tc = OFF;
            }
        }
    }
    else
    {
        // Condition: SET V
        if (D_SOC_Flag_Config_A_TCSETV)
        {
            if (V_max >= D_TC_Set_Voltage_Threshold) //
            {
                f_gs_tc = ON;
            }
        }
        // Condition: SET RSOC
        if (D_SOC_Flag_Config_A_TCSETRSOC)
        {
            // if (t_com0d >= D_TC_Set_RSOC_Threshold)
            // {
            //     f_gs_tc = ON;
            // }
            if (SOC_CEDV_show >= D_TC_Set_RSOC_Threshold)
            {
                f_gs_tc = ON;
            }
        }
        // Condition: SET VCT
        if (D_SOC_Flag_Config_A_TCSETVCT)
        {
            // if (f_VCT)
            // {
            //     f_gs_tc = ON;
            // }

            if (f_VCT_CEDV)
            {
                f_gs_tc = ON;
            }
        }
    }

    if (f_gs_fc)
    {
        // Condition: CLEAR V
        if (D_SOC_Flag_Config_B_FCCLEARV)
        {
            if (V_max <= D_FC_Clear_Voltage_Threshold)
            {
                f_gs_fc = OFF;
            }
        }
        // Condition: CLEAR RSOC
        if (D_SOC_Flag_Config_B_FCCLEARRSOC)
        {
            // if (t_com0d <= D_FC_Clear_RSOC_Threshold)
            // {
            //     f_gs_fc = OFF;
            // }

            if (SOC_CEDV_show <= D_FC_Clear_RSOC_Threshold)
            {
                f_gs_fc = OFF;
            }
        }
    }
    else
    {
        // Condition: SET V
        if (D_SOC_Flag_Config_B_FCSETV)
        {
            if (V_max >= D_FC_Set_Voltage_Threshold)
            {
                f_gs_fc = ON;
            }
        }
        // Condition: SET RSOC
        if (D_SOC_Flag_Config_B_FCSETRSOC)
        {
            // if (t_com0d >= D_FC_Set_RSOC_Threshold)
            // {
            //     f_gs_fc = ON;
            // }

            if (SOC_CEDV_show >= D_FC_Set_RSOC_Threshold)
            {
                f_gs_fc = ON;
            }
        }
        // Condition: SET VCT
        if (D_SOC_Flag_Config_A_FCSETVCT)
        {
            // if (f_VCT)
            // {
            //     f_gs_fc = ON;
            // }
            if (f_VCT_CEDV)
            {
                f_gs_fc = ON;
            }
        }
    }

    if (f_gs_td)
    {
        // Condition: CLEAR V
        if (D_SOC_Flag_Config_A_TDCLEARV)
        {
            if (V_min >= D_TD_Clear_Voltage_Threshold)
            {
                f_gs_td = OFF;
            }
        }
        // Condition: CLEAR RSOC
        if (D_SOC_Flag_Config_A_TDCLEARRSOC)
        {
            // if (t_com0d >= D_TD_Clear_RSOC_Threshold)
            // {
            //     f_gs_td = OFF;
            // }

            if (SOC_CEDV_show >= D_TD_Clear_RSOC_Threshold)
            {
                f_gs_td = OFF;
            }
        }
    }
    else
    {
        // Condition: SET V
        if (D_SOC_Flag_Config_A_TDSETV)
        {
            if (V_min <= D_TD_Set_Voltage_Threshold)
            {
                f_gs_td = ON;
            }
        }
        // Condition: SET RSOC
        if (D_SOC_Flag_Config_A_TDSETRSOC)
        {
            // if (t_com0d <= D_TD_Set_RSOC_Threshold)
            // {
            //     f_gs_td = ON;
            // }

            if (SOC_CEDV_show <= D_TD_Set_RSOC_Threshold)
            {
                f_gs_td = ON;
            }
        }
    }

    if (f_gs_fd)
    {
        // Condition: CLEAR V
        if (D_SOC_Flag_Config_B_FDCLEARV)
        {
            if (V_min >= D_FD_Clear_Voltage_Threshold)
            {
                f_gs_fd = OFF;
            }
        }
        // Condition: CLEAR RSOC
        if (D_SOC_Flag_Config_B_FDCLEARRSOC)
        {
            // if (t_com0d >= D_FD_Clear_RSOC_Threshold)
            // {
            //     f_gs_fd = OFF;
            // }

            if (SOC_CEDV_show >= D_FD_Clear_RSOC_Threshold)
            {
                f_gs_fd = OFF;
            }
        }
    }
    else
    {
        // Condition: SET V
        if (D_SOC_Flag_Config_B_FDSETV)
        {
            if (V_min <= D_FD_Set_Voltage_Threshold)
            {
                f_gs_fd = ON;
            }
        }
        // Condition: SET RSOC
        if (D_SOC_Flag_Config_B_FDSETRSOC)
        {
            // if (t_com0d <= D_FD_Set_RSOC_Threshold)
            // {
            //     f_gs_fd = ON;
            // }

            if (SOC_CEDV_show <= D_FD_Set_RSOC_Threshold)
            {
                f_gs_fd = ON;
            }
        }
    }
    // BatteryStatus
    if ((f_gs_td && f_discharge) || (!D_DA_Configuration_NR && !f_pres) || SafetyAlert(CUV) || SafetyAlert(OCD1) || SafetyAlert(OCD2) || SafetyAlert(OTF) || SafetyAlert(OTD) || SafetyStatus(UTD) || SafetyStatus(AOLD) || SafetyStatus(ASCD) || f_pf_suv_a || f_pf_socd_a || f_pf_cb_p || f_fuse_out)
    {
        BatteryStatus(TDA) = ON;
    }
    else
    {
        BatteryStatus(TDA) = OFF;
    }

    if ((f_gs_tc && f_charge) || (!D_DA_Configuration_NR && !f_pres) || SafetyAlert(COV) || SafetyAlert(OCC1) || SafetyAlert(OCC2) || SafetyStatus(ASCC) || SafetyAlert(OTC) || SafetyAlert(UTC) || SafetyAlert(OC) || SafetyAlert(CHGC) || SafetyAlert(CHGV) || SafetyAlert(OTF) || SafetyAlert(PCHGC) || f_pf_sov_a || f_pf_socc_a || f_pf_cb_p || f_fuse_out)
    {
        BatteryStatus(TCA) = ON;
    }
    else
    {
        BatteryStatus(TCA) = OFF;
    }

    if (SafetyStatus(OTC) || SafetyStatus(OTD) || SafetyStatus(OTF) || f_pf_sot_p || f_pf_sotf_p)
    {
        BatteryStatus(OTA) = ON;
    }
    else
    {
        BatteryStatus(OTA) = OFF;
    }

    if (f_gs_fc)
    {
        BatteryStatus(FC) = ON;
    }
    else
    {
        BatteryStatus(FC) = OFF;
        f_VCT = OFF; // battery charge termination f_VCT = ON;
        f_VCT_CEDV = OFF;
        f_fullchg = OFF;
        f_fullchg_CEDV = OFF;

        // t_com4c_out = f_fullchg;
        //  t_com4d_out = f_fullchg_CEDV ;
    }

    if (f_gs_fd || SafetyStatus(CUV) || f_pf_suv_p || SafetyStatus(CUVC) || f_pf_suv_p)
    {
        BatteryStatus(FD) = ON;
    }
    else
    {
        BatteryStatus(FD) = OFF;
    }

    if (t_com0f <= _RemainingCapacityAlarm)
    {
        if (BatteryStatus(DSG))
        {
            BatteryStatus(RCA) = ON;
        }
    }
    else
    {
        BatteryStatus(RCA) = OFF;
    }
    if (_AverageTimeToEmpty < D_Data_Remaining_Time_Alarm)
    {
        BatteryStatus(RTA) = ON;
    }
    else
    {
        BatteryStatus(RTA) = OFF;
    }
}

/* calculate k , only in discharge */

void Calc_b_aidx(void)
{
    uint8_t aidx_c;
    uint8_t awork1, awork2, awork3, awork4;
    uint16_t twork1, twork2;
    uint16_t tinreg;
    int32_t ccwork;
    int32_t dcwork;
    uint16_t beilv_temp;
    static uint16_t awork3_last;
    static uint8_t f_charge_last_b_aidx;
    static uint8_t f_relax_last_b_aidx;
    static uint32_t Count_3200_b_aidx = 1;
    ;

    // Calc [C]x100 from current   current beilv .
    twork1 = (uint16_t)((long)I_abs * 100 / D_Design_Capacity_mAh); // 1234 6169 0.2

    beilv_temp = twork1;
    if (twork1 <= D_RA_CRATE_TBL[1]) // <= C-rate2 ?
    {
        aidx_c = 0;                      // Table index = 0
        if (twork1 <= D_RA_CRATE_TBL[0]) // <= C-rate1 ?
        {
            awork1 = 0; // SetC-rate1
        }
        else
        {
            awork1 = (uint8_t)(twork1 - D_RA_CRATE_TBL[0]); // 1234 - 0.1 = 1233
        }
        // Data area is within C-rate1 to C-rate2
        awork2 = D_RA_CRATE_TBL[1] - D_RA_CRATE_TBL[0]; // 50
    }
    else
    {
        aidx_c = 3; // Table index = 5
        awork2 = D_RA_CRATE_TBL[2] - D_RA_CRATE_TBL[1];
        awork1 = (uint8_t)(twork1 - D_RA_CRATE_TBL[1]);

        if (twork1 >= D_RA_CRATE_TBL[2])
        {
            awork1 = awork2;
        }
    }

    // - Make Temperature index -
    //  5   25   40
    awork3 = Ts_max - D_RA_TRATE_TBL[0]; // Make the value of T-rate1 base
    if (Ts_max >= D_RA_TRATE_TBL[1])     // >= T-rate2 ?  >= 40 ?
    {
        aidx_c++; // Increment table index
        awork4 = D_RA_TRATE_TBL[2] - D_RA_TRATE_TBL[1];
        if (Ts_max >= D_RA_TRATE_TBL[2]) // >= T-rate3 ?
        {
            awork3 = awork4; // Value index is max value
        }
        else
        {                                        // T-rate2 <= Temp. < T-rate3
            awork3 = Ts_max - D_RA_TRATE_TBL[1]; // Calculate value index
        }
    }
    else //   
    {    // < T-rate2
        // Data area is within T-rate1 to T-rate2
        awork4 = D_RA_TRATE_TBL[1] - D_RA_TRATE_TBL[0]; // 40 - 5

        if (Ts_max <= D_RA_TRATE_TBL[0]) // <= T-rate1 ?   temp <5
        {
            awork3 = 0; // Value index = 0
        }
        else //  >5
        {
            if ((f_discharge == 1) && (f_relax == 0))
            {
                Count_3200_b_aidx++;
                if (Count_3200_b_aidx >= 3200)
                {
                    Count_3200_b_aidx = 3200;
                }
                if ((Ts_max >= 5) && (Ts_max <= 15))
                {

                    if ((beilv_temp > 20) && (beilv_temp < 50)) //  800s - 5 degree
                    {
                        // cnt_b_aidx++ ;   // 1 second come into 4 times
                        // 800 seconds add
                        //     5   15  25  40
                        // 0.2 1   1   1    1
                        // 0.5  7   5   3    3
                        // 1   16  12  10 10
                        //  awork3 -= Count_3200_b_aidx*5/3200 *beilv/50 ;5/3200 = 1/640 ;
                        if (awork3 > Count_3200_b_aidx / 640 * beilv_temp / 50)
                        {
                            awork3 -= Count_3200_b_aidx / 640 * beilv_temp / 50;
                        }
                        else
                        {

                            awork3 = 0;
                        }
                    }
                    else if (beilv_temp >= 50) //  800s - 12 degree
                    {                          // if (awork3 > Count_3200_b_aidx * 12/ 3200 * beilv / 100)
                        if (awork3 > Count_3200_b_aidx * 3 / 800 * beilv_temp / 100)
                        {

                            awork3 -= Count_3200_b_aidx * 3 / 800 * beilv_temp / 100;
                        }
                        else
                        {

                            awork3 = 0;
                        }
                    }
                }
                else
                {
                    if ((beilv_temp > 20) && (beilv_temp < 50)) //  800s - 5 degree
                    {

                        // cnt_b_aidx++ ;   // 1 second come into 4 times
                        // 800 seconds add
                        //     5   15  25  40
                        // 0.2 1   1   1    1
                        // 0.5  7   5   3    3
                        // 1   16  12  10 10
                        //  awork3 -= Count_3200_b_aidx*10/3200 *beilv/50 ;10/3200 = 1/640 ;
                        if (awork3 > Count_3200_b_aidx / 320 * (beilv_temp - 20) / 100)
                        {

                            awork3 -= Count_3200_b_aidx / 320 * (beilv_temp - 20) / 100;
                        }
                        else
                        {

                            awork3 = 0;
                        }
                    }
                    else if (beilv_temp > 50)
                    {
                        if (awork3 > Count_3200_b_aidx / 320 * (beilv_temp - 10) / 100)
                        {

                            awork3 -= Count_3200_b_aidx / 320 * (beilv_temp - 10) / 100;
                        }
                        else
                        {
                            awork3 = 0;
                        }
                    }
                }
            }
            else if (f_charge == 1)
            {

                Count_3200_b_aidx = 0;
            }
        }
    }

    b_aidx = aidx_c;
    awork1_CEDV = awork1;
    awork2_CEDV = awork2;
    awork3_CEDV = awork3;
    awork4_CEDV = awork4;

    twork1_out = twork1;
    twork2_out = twork2;

    f_relax_last_b_aidx = f_relax;
    f_charge_last_b_aidx = f_charge;
}

void Calc_soc_to_res(uint8_t b_aidx, uint8_t b_soc_to_res_index)
{
    uint8_t awork1, awork2, awork3, awork4;
    uint16_t twork1, twork2;

    awork1 = awork1_CEDV;
    awork2 = awork2_CEDV;
    awork3 = awork3_CEDV;
    awork4 = awork4_CEDV;

    Res_Temp_CEDV_Inner[0] = Res_C1T1[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[1] = Res_C1T2[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[2] = Res_C1T3[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[3] = Res_C2T1[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[4] = Res_C2T2[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[5] = Res_C2T3[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[6] = Res_C3T1[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[7] = Res_C3T2[b_soc_to_res_index];
    Res_Temp_CEDV_Inner[8] = Res_C3T3[b_soc_to_res_index];

    twork1 = Res_Temp_CEDV_Inner[b_aidx] -
             (uint16_t)((((long)Res_Temp_CEDV_Inner[b_aidx] - Res_Temp_CEDV_Inner[b_aidx + 3]) * awork1 / awork2));

    twork2 = Res_Temp_CEDV_Inner[b_aidx + 1] -
             (uint16_t)((((long)Res_Temp_CEDV_Inner[b_aidx + 1] - Res_Temp_CEDV_Inner[b_aidx + 4]) * awork1 / awork2));

    // Res_Temp_CEDV_Inner_turn = twork1 + (uint16_t)((((long)twork2 - twork1) * awork3 / awork4)); // discharge Q
    Res_Temp_CEDV_Inner_temp = twork1 + (uint16_t)((((long)twork2 - twork1) * awork3 / awork4)); // discharge Q
}

void Calc_k_CEDV(void) // use leiji style
{

    uint16_t V_OCV;
    uint32_t qmax_CEDV_u32;
    static uint16_t cnt3600_relax; // when realx state , 3600 hours .
    // static uint16_t vol_calc[4];
    // static uint8_t cnt_vol_calc = 0;
    static uint8_t f_start_calc_k = 0;
    //   uint8_t index_SOC_OCV ;

    static uint8_t k_CEDV_average_cnt = 0;
    static uint32_t k_CEDV_total = 0;
    static uint32_t k_CEDV_average_last = 0;

    if (f_charge) // can not use on realx
    {
        k_CEDV_total = 0; // at most 102
        k_CEDV_average_cnt = 0;
        k_CEDV_average = 1000;
        k_CEDV_average_last = 1000;
    }
    if (f_relax)
    {
        cnt3600_relax++;
        {
            if (cnt3600_relax >= 3600)
            {
                cnt3600_relax = 3600;
                f_start_calc_k = 1;
            }
        }
    }

    if (f_start_calc_k == 0)
    {
        if (SOC_CEDV >= 101)
        {
            f_start_calc_k = 1;
        }
    }

    if ((f_charge) && (SOC_CEDV < 101))
    {
        cnt3600_relax = 0;
        f_start_calc_k = 0;
    }

    //  静置时间够了，   f_start_calc_k =  1 ；切换 ： 或者 soc
    if ((f_discharge == 1) && (f_relax == 0) && ((f_relax_cal_k_CEDV_last == 1) || (f_charge_cal_k_last == 1))) // from not fangdian to fangdian
    {
        if (f_start_calc_k == 0)
        {
            cnt3600_relax = 0; // 静置到放电的时刻 。充电到放电的时候
        }

        if ((cnt3600_relax < 3600) && (SOC_CEDV < 101)) //  kaishi fangdian ,
        {
            cnt3600_relax = 0;
            f_start_calc_k = 0;
        }
    }

    if (f_start_calc_k)
    {
        if ((f_discharge == 1) && (f_relax == 0)) // fangdian
        {
            qmax_CEDV_u32 = t_com10;
            if (dsg_CEDV_Record_lrc_w_update_k == 0) // calc_k leiji qmax * 0.01
            {

                if (!f_relax_cal_k_CEDV_last)
                {
                    calc_RES_soc_chabiao = SOC_CEDV;
                    Calc_b_aidx();
                    Calc_soc_to_res(b_aidx, calc_RES_soc_chabiao); //
                    calc_k_res_chabiao = Res_Temp_CEDV_Inner_temp;
                }
            }

            dsg_CEDV_Record_lrc_w_update_k += I_abs;
            if (dsg_CEDV_Record_lrc_w_update_k >= qmax_CEDV_u32 * 144) //
            {
                dsg_CEDV_Record_lrc_w_update_k = 0;

                calc_RES_soc_chabiao = SOC_CEDV;

                Calc_b_aidx();
                Calc_soc_to_res(b_aidx, calc_RES_soc_chabiao); //
                calc_k_res_chabiao = Res_Temp_CEDV_Inner_temp;
                calc_RES_soc_jisuan = SOC_CEDV;
                // t_com97_out = calc_RES_soc_jisuan;

                V_OCV = SOC_OCV_103_TBL[SOC_CEDV]; // 4360  -  4208 = 152
                t_com8c_out = V_OCV;

                if (I_abs != 0)
                {
                    t_com1d_out = V_OCV;
                    t_com1e_out = V_min;
                    if (V_OCV > V_min)
                    {
                        calc_k_res_jisuan = (uint16_t)((long)(V_OCV - V_min) * 10000 / I_abs);
                    }

                    // t_com99_out = calc_k_res_jisuan;
                }

                if (calc_k_res_chabiao != 0)
                {
                    k_CEDV = (uint16_t)((long)calc_k_res_jisuan * 1000 / calc_k_res_chabiao); //   calc_Res_k_EndRes enlarged 1000 times
                }
                else
                {
                    //  t_com8a_out = 1;
                    k_CEDV = 1012;
                }

                if (k_CEDV < 500)
                {
                    k_CEDV = 500;
                }
                // calc average k_CEDV when discharge and voltage <= V_cpl

                k_CEDV_average_cnt++;

                if (k_CEDV_average_cnt >= 102)
                {
                    k_CEDV_average_cnt = 102;
                }
                k_CEDV_total += k_CEDV;

                k_CEDV_average = k_CEDV_total / k_CEDV_average_cnt;

                if (V_min < tcpl_v)
                {
                    k_CEDV_average = k_CEDV_average_last;
                }

                k_CEDV_average_last = k_CEDV_average;
            }
            else
            {
                // t_com98_out = 0;
            }
        }
        else
        {
            dsg_CEDV_Record_lrc_w_update_k = 0;
        }
    }

    t_com33_out = k_CEDV;
    // k  = jisuan / search table

    f_relax_cal_k_CEDV_last = f_relax;
    f_charge_cal_k_last = f_charge;
}

void QMaxUpdateReset_CEDV(void)
{
    f_Qmax_start = OFF;
    f_Qmax_end = OFF;
    at_endqmax_cnt = 0;
    at_startqmax_cnt = 0;
    QmaxCapcity_Calc = 0;
    QmaxCapcity_Calc_deadband = 0;
    f_CHG_CEDV = 0;
    f_DSG_CEDV = 0;
    //  chg_dsg_confirmed_count = 0 ;
    //  chg_dsg_confirmed_count = 0;
    f_chg_dsg_confirmed = 0;
    //  f_calc_init_dynamic_res = 0 ;
}

uint16_t QMaxUpdateJudge_CEDV(uint8_t InitSOC, uint8_t EndSOC)
{
    uint8_t dropSoc;

    // 结束静态
    // CEDV_soc_range = QmaxCapcity_Calc*5/72/t_com18 ; // soc differece  / Design capa *1000
    dropSoc = ABS(InitSOC - EndSOC);
    t_com90_out = dropSoc;
    // t_com94_out =  QmaxCapcity_Calc/14400  ;
    qmax_CEDV_temp = QmaxCapcity_Calc / dropSoc / 144; // (dropSoc/100)  = soc / 100

    return qmax_CEDV_temp;
}

void QMax_Calc_CEDV(void)
{
    uint16_t aidxq1 = 0;
    int8_t dropSoc;
    uint16_t CEDV_soc_range = 0;

    if (f_relax) // update soc_out_how every one hour .
    {
        Cnt_update_soc_CEDV++;
        if (Cnt_update_soc_CEDV >= 3600) // 1 minute = 60 * 4 = 240  , 1s at relax .
        {
            Cnt_update_soc_CEDV = 0;
            // for (aidxq1 = 0; (aidxq1 < 19) && (V_min > SOC_OCV_103_TBL[aidxq1 + 1]); aidxq1++)
            for (aidxq1 = 0; (aidxq1 < 102) && (V_min > SOC_OCV_103_TBL[aidxq1]); aidxq1++)
                ;
            if (aidxq1 >= 102)
            {
                if (V_min >= SOC_OCV_103_TBL[102])
                {
                    aidxq1 = 102;
                }
                else
                {
                    if ((SOC_OCV_103_TBL[102] - V_min) > (SOC_OCV_103_TBL[102] - SOC_OCV_103_TBL[101]) / 2)
                    {
                        aidxq1 = 102;
                    }
                    else
                    {
                        aidxq1 = 101;
                    }
                }

                SOC_CEDV = aidxq1;
            }
            else //  else  must < 102  <=101 , less than aidxq1
            {
                if ((V_min - SOC_OCV_103_TBL[aidxq1]) > (SOC_OCV_103_TBL[aidxq1 + 1] - SOC_OCV_103_TBL[aidxq1]) / 2)
                {
                    SOC_CEDV = aidxq1 + 1;
                }
                else
                {
                    SOC_CEDV = aidxq1;
                }
            }
            t_com8d_out = SOC_CEDV;
            Record_lrc_w_CEDV = (uint32_t)t_com10 * SOC_CEDV * 144 + (uint32_t)t_com10 * SOC_CEDV * 71 / 50; // capcity + capcity /100 ;
        }
    }
    else
    {
        Cnt_update_soc_CEDV = 0;
    }

    if (f_relax)
    {
        Cnt_update_soc_CEDV++;
        if ((V_min >= 3671) && (V_min <= 3818))
        {
            QMaxUpdateReset_CEDV();
        }
        else
        {
            if (Ts_max > 0 && Ts_max <= 40)
            {
                if ((!f_Qmax_start)) // -1.5 0 1 2 ....99 100 101
                {
                    if (V_min >= SOC_OCV_103_TBL[0]) // 20-40
                    {
                        at_startqmax_cnt++;
                        if (at_startqmax_cnt >= 3600) // 1 minute = 60 * 4 = 240  , 1s at relax .
                        {
                            at_startqmax_cnt = 3600;
                            // for (aidxq1 = 0; (aidxq1 < 19) && (V_min > SOC_OCV_103_TBL[aidxq1 + 1]); aidxq1++)
                            for (aidxq1 = 0; (aidxq1 < 102) && (V_min > SOC_OCV_103_TBL[aidxq1]); aidxq1++)
                                ;

                            if (aidxq1 >= 102)
                            {
                                if (V_min >= SOC_OCV_103_TBL[102])
                                {
                                    aidxq1 = 102;
                                }
                                else
                                {
                                    if ((SOC_OCV_103_TBL[102] - V_min) > (SOC_OCV_103_TBL[102] - SOC_OCV_103_TBL[101]) / 2)
                                    {
                                        aidxq1 = 102;
                                    }
                                    else
                                    {
                                        aidxq1 = 101;
                                    }
                                }
                                PackQamxInitSOC = aidxq1;
                            }
                            else //  else  must < 102  <=102 , less than aidxq1
                            {
                                if ((V_min - SOC_OCV_103_TBL[aidxq1]) > (SOC_OCV_103_TBL[aidxq1 + 1] - SOC_OCV_103_TBL[aidxq1]) / 2)
                                {
                                    PackQamxInitSOC = aidxq1 + 1;
                                }
                                else
                                {
                                    PackQamxInitSOC = aidxq1;
                                }
                            }
                            SOC_CEDV = PackQamxInitSOC; // f_relax time sufficient time , update SOC .
                            t_com8d_out = SOC_CEDV;
                            //  t_com99_out = aidxq1;
                            Record_lrc_w_CEDV = (uint32_t)t_com10 * SOC_CEDV * 144 + (uint32_t)t_com10 * SOC_CEDV * 71 / 50; // capcity + capcity /100 ;

                            // t_com9a_out = PackQamxInitSOC;
                            for (aidxq1 = 0; (aidxq1 < 102) && (_DAStatus1.CellVoltage1 > SOC_OCV_103_TBL[aidxq1]); aidxq1++)
                                ;

                            if (aidxq1 >= 102)
                            {

                                if (V_min >= SOC_OCV_103_TBL[102])
                                {
                                    aidxq1 = 102;
                                }
                                else
                                {
                                    if ((SOC_OCV_103_TBL[102] - _DAStatus1.CellVoltage1) > (SOC_OCV_103_TBL[102] - SOC_OCV_103_TBL[101]) / 2)
                                    {
                                        aidxq1 = 102;
                                    }
                                    else
                                    {
                                        aidxq1 = 101;
                                    }
                                }

                                Qamx1InitSOC = aidxq1;
                            }
                            else //  else  must < 102  <=101 , less than aidxq1
                            {
                                if ((_DAStatus1.CellVoltage1 - SOC_OCV_103_TBL[aidxq1]) > (SOC_OCV_103_TBL[aidxq1 + 1] - SOC_OCV_103_TBL[aidxq1]) / 2)
                                {
                                    Qamx1InitSOC = aidxq1 + 1;
                                }
                                else
                                {
                                    Qamx1InitSOC = aidxq1;
                                }
                            }
                            f_Qmax_start = ON;
                            f_Qmax_end = OFF;
                            at_endqmax_cnt = 0;
                        }
                    }
                    else
                    {
                        QMaxUpdateReset_CEDV();
                    }
                }
                else // 1. relax 2.already qmax satrt finished  = frist Q alrady count  f_Qmax_start== 1
                {
                    if (f_chg_dsg_confirmed == 1) //  means  relax --> startqmax -->chg/dsg
                    {
                        if (V_min >= SOC_OCV_103_TBL[0]) // between 20-40
                        {
                            at_endqmax_cnt++;
                            if (at_endqmax_cnt >= 3600) // at relax , 1s / time   101 or 102 ?
                            {
                                at_endqmax_cnt = 3600;
                                for (aidxq1 = 0; (aidxq1 < 102) && (V_min > SOC_OCV_103_TBL[aidxq1]); aidxq1++)
                                    ;
                                if (aidxq1 >= 102)
                                {
                                    if (V_min >= SOC_OCV_103_TBL[102])
                                    {
                                        aidxq1 = 102;
                                    }
                                    else
                                    {
                                        if ((SOC_OCV_103_TBL[102] - V_min) > (SOC_OCV_103_TBL[102] - SOC_OCV_103_TBL[101]) / 2)
                                        {
                                            aidxq1 = 102;
                                        }
                                        else
                                        {
                                            aidxq1 = 101;
                                        }
                                    }
                                    PackQamxEndSOC = aidxq1;
                                }
                                else //  else  must < 102  <=101 , less than aidxq1
                                {
                                    if ((V_min - SOC_OCV_103_TBL[aidxq1]) > (SOC_OCV_103_TBL[aidxq1 + 1] - SOC_OCV_103_TBL[aidxq1]) / 2)
                                    {
                                        PackQamxEndSOC = aidxq1 + 1;
                                    }
                                    else
                                    {
                                        PackQamxEndSOC = aidxq1;
                                    }
                                }

                                SOC_CEDV = PackQamxEndSOC;                                                                       // f_relax time sufficient time , update SOC .
                                t_com8d_out = SOC_CEDV;                                                                          // this should in front of    Record_lrc_w_CEDV =
                                Record_lrc_w_CEDV = (uint32_t)t_com10 * SOC_CEDV * 144 + (uint32_t)t_com10 * SOC_CEDV * 71 / 50; // capcity + capcity /100 ;

                                f_Qmax_end = ON; // t_com84_out  =  f_Qmax_end  ;
                                f_Qmax_start = OFF;
                            }
                        }
                        else
                        {
                            QMaxUpdateReset_CEDV();
                        }
                    }
                }

                if (f_Qmax_end)
                {
                    // CEDV_soc_range = QmaxCapcity_Calc/(3600*4)*1000/t_com18 ; // soc differece  / Design capa *1000
                    if (PackQamxInitSOC > PackQamxEndSOC)
                    {
                        CEDV_soc_range = PackQamxInitSOC - PackQamxEndSOC;
                    }
                    else
                    {
                        CEDV_soc_range = PackQamxEndSOC - PackQamxInitSOC;
                    }
                    //   t_com85_out = CEDV_soc_range;

                    if (CEDV_soc_range >= 55)
                    {

                        t_com10 = QMaxUpdateJudge_CEDV(PackQamxInitSOC, PackQamxEndSOC);

                        Record_lrc_w_CEDV = (uint32_t)t_com10 * SOC_CEDV * 144 + (uint32_t)t_com10 * SOC_CEDV * 71 / 50; // capcity + capcity /100 ;

                        Record_lrc_w_CEDV_fcc_show = (int32_t)(((long)t_com10 * 144) * SOC_CEDV_show);
                        Record_lrc_w_CEDV_fcc_show_last = Record_lrc_w_CEDV_fcc_show;
                        t_com0f = (Record_lrc_w_CEDV_fcc_show / (60 * 60 * 4));
                        SOC_CEDV_show = (uint16_t)((((long)t_com0f * 2000) / t_com10 + 10) / 2) / 10;
                        t_com0d = SOC_CEDV_show;
                        t_com32_out = fcc_CEDV_Ture;

                        // QMaxUpdateReset_CEDV();
                    }
                    // else
                    {
                        f_Qmax_start = ON; // add this ,this in    QMaxUpdateReset_CEDV();  is   f_Qmax_start = OFF
                        PackQamxInitSOC = PackQamxEndSOC;
                        //  calc_static_k_InitRes =  calc_Res_k_EndRes ;
                        calc_k_initRES = calc_Res_k_EndRes;
                        Qamx1InitSOC = Qamx1EndSOC;
                        Qamx2InitSOC = Qamx2EndSOC;
                        Qamx3InitSOC = Qamx3EndSOC;
                        Qamx4InitSOC = Qamx4EndSOC;
                        f_Qmax_end = OFF;
                        at_endqmax_cnt = 0;
                        at_startqmax_cnt = 3600;
                        QmaxCapcity_Calc = 0;
                        f_chg_dsg_confirmed = 0;
                        f_CHG_CEDV = 0;
                        f_DSG_CEDV = 0;
                    }
                }
            }
            else
            {
                QMaxUpdateReset_CEDV();
            }
        }
    }
    else // not at relax state
    {
        if (f_Qmax_start) // not at relax state  , first relax already exist
        {
            // at first time into , then make it the state for dsg or chg .
            if (f_chg_dsg_confirmed == 0) //  chg or not dsg use have not confirm
            {

                f_chg_dsg_confirmed = 1; //??????
                calc_Res_k_InitSOC = PackQamxInitSOC;
                t_com9e_out = PackQamxInitSOC;
                Calc_b_aidx();
                Calc_soc_to_res(b_aidx, calc_Res_k_InitSOC); //
                // Calc_soc_to_res(b_aidx,  PackQamxInitSOC);  //
                //  calc_static_k_InitRes = Res_Temp_CEDV_Inner_temp;
                calc_k_initRES = Res_Temp_CEDV_Inner_temp;

                if ((f_relax_last_CEDV != 0) && (f_relax == 0)) // last time relax , this time not relax .
                {

                    f_chg_dsg_confirmed = 1;
                    // t_com1e_out = f_chg_dsg_confirmed;
                    // can not be put here
                    if (f_charge)
                    {
                        f_CHG_CEDV = 1;
                        f_DSG_CEDV = 0;
                    }
                    else if ((f_discharge != 0) && (f_relax == 0))
                    {
                        f_CHG_CEDV = 0;
                        f_DSG_CEDV = 1;
                    }
                }
            }
            else // confirmed CHG or DSG already   first time come in , not relax
            {
                if (f_CHG_CEDV)
                {
                    if ((f_discharge != 0) && (f_relax == 0))
                    {
                        QMaxUpdateReset_CEDV();
                    }
                    else
                    {
                        // t_com42_out = I_abs;
                        QmaxCapcity_Calc += I_abs;
                        // log

                        // to do dead band current limit .less than 1 %
                        // if (I_abs < cur_dead_band)
                        if (I_abs < D_Calibdata_Dead_Band) // < deadband current .   D_Calibdata_Dead_Band
                        {
                            QmaxCapcity_Calc_deadband += I_abs;
                            if (QmaxCapcity_Calc_deadband / 36 > t_com18 * 4) // QmaxCapcity_Calc_deadband > t_com18 *3600*4/100
                            {
                                QMaxUpdateReset_CEDV();
                            }
                        }
                        else
                        {
                            QmaxCapcity_Calc_deadband = 0;
                        }
                    }
                }
                else if (f_DSG_CEDV)
                {
                    if (f_charge)
                    {
                        QMaxUpdateReset_CEDV();
                    }
                    else
                    {
                        QmaxCapcity_Calc += I_abs;
                        if (I_abs < D_Calibdata_Dead_Band) // < deadband current .   D_Calibdata_Dead_Band
                        {
                            QmaxCapcity_Calc += I_abs;
                            if (QmaxCapcity_Calc / 36 > t_com18 * 4) // QmaxCapcity_Calc_deadband > t_com18 *3600*4/100
                            {
                                QMaxUpdateReset_CEDV();
                            }
                        }
                        else
                        {
                            QmaxCapcity_Calc_deadband = 0;
                        }
                    }
                }
            }
        }
        else // not relax && not  f_Qmax_start , CHG or DSG
        {
            QMaxUpdateReset_CEDV();
        }
    }

    // t_com1f_out = f_CHG_CEDV;
    //  t_com41_out = f_DSG_CEDV;
    //  t_com42_out =  I_abs ;

    //  t_com43_out = QmaxCapcity_Calc%14400 ;

    f_relax_last_CEDV = f_relax;
}

void Calc_FCC_CEDV(void) // read four , % -1.5 0 1 2 3 4 ....101 res  , calc one 0% ---res ,  match from  0 1 2 3
{
    uint8_t soc_to_res_index;
    uint16_t Res_Temp_CEDV_Inner_turn;
    uint16_t Res_Temp_CEDV_Inner_out;
    int16_t judge_greater_than_0;
    int16_t judge_greater_than_0_add_k;
    uint16_t Res_Temp_CEDV_Inner_turn_new;

    if ((f_discharge == 1) && (f_relax == 0)) // fangdian not jingzhi .
    {
        Calc_b_aidx();
        for (soc_to_res_index = 0; soc_to_res_index < 102; soc_to_res_index++)
        {
            // diao yong  获取 00 电电压内阻函数
            Calc_soc_to_res(b_aidx, soc_to_res_index);
            Res_Temp_CEDV_Inner_turn = Res_Temp_CEDV_Inner_temp;
            Res_Temp_CEDV_Inner_turn_new = Res_Temp_CEDV_Inner_turn * (k_CEDV / 1000) + Res_Temp_CEDV_Inner_turn * (k_CEDV % 1000 / 100) / 10 +
                                           Res_Temp_CEDV_Inner_turn * (k_CEDV % 100 / 10) / 100 + Res_Temp_CEDV_Inner_turn * (k_CEDV % 10 / 1) / 1000; //

            judge_greater_than_0_add_k = SOC_OCV_103_TBL[soc_to_res_index] - (uint16_t)((long)I_abs * Res_Temp_CEDV_Inner_turn_new / 10000) - D_Discharge_0_voltage; //  D_0PVOLT  staitc

            // if (judge_greater_than_0 >= 0)
            if (judge_greater_than_0_add_k >= 0)
            {
                // t_com93_out = soc_to_res_index;
                t_com1f_out = Res_Temp_CEDV_Inner_turn_new;
                Res_Temp_CEDV_Inner_out = Res_Temp_CEDV_Inner_turn;
                fcc_CEDV_Ture = (uint16_t)(long)t_com10 * (102 - soc_to_res_index) / 102;

                if (f_fulchg_fuldsg)
                {
                    fcc_CEDV_Ture = ful_dsg_cap_FCC;
                }
                fcc_CEDV_Ture = fcc_CEDV_Ture >= D_FCC_max_limit ? D_FCC_max_limit : fcc_CEDV_Ture;
                fcc_CEDV_Ture = fcc_CEDV_Ture <= D_FCC_min_limit ? D_FCC_min_limit : fcc_CEDV_Ture;
                t_com32_out = fcc_CEDV_Ture;
                break;
            }
        }
    }
    else // not dsg , for ful chg ful dsg
    {
        f_fulchg_fuldsg = 0;
    }
}

void Make_RC_CEDV(void)

{
    uint16_t tworka;
    uint16_t twork2;
    tworka = (uint16_t)(Record_lrc_w_CEDV_fcc_show / (60 * 60 * 4)); // RC = RC_W / (60min*60sec*4)

    // if( twork > fcc_CEDV_Ture  )						// RC > FCC ?
    if (tworka >= t_com10)
    {

        t_com0f = t_com10; // RC = FCC
    }
    else
    {
        t_com0f = tworka;
    }

    twork2 = (uint16_t)(Record_lrc_w_CEDV / (60 * 60 * 4)); // CEDV at most = 102 .
    if (twork2 >= t_com10)                                  // cause soc_CEDV index : less than 102 , can reach 101 .
    {
        t_com0f_CEDV = t_com10;
    }
    else
    {
        t_com0f_CEDV = twork2;
    }
}

void Calc_fulchg_dsg_cap(void)
{
    uint8_t beilv;

    static int32_t ful_dsg_cap;
    static int32_t ful_dsg_cap_dsg;
    static int32_t ful_dsg_cap_chg;
    static uint8_t Count_xiao_beilv_3s;
    static uint8_t Count_10s;
    uint16_t I_abs_ful;

    if (!f_charge)
    {
        I_abs_ful = I_abs + I_abs / 130;
        ful_dsg_cap_dsg += I_abs_ful;
    }

    if ((f_charge) || (V_min <= D_0PVOLT))
    {
        ful_dsg_cap_dsg = 0;
    }

    if (f_charge)
    {
        // I_abs_ful = I_abs  ;
        ful_dsg_cap_chg += I_abs;
        // t_com95_out = ful_dsg_cap_chg/14400;
    }

    if (!f_charge)
    {
        ful_dsg_cap_chg = 0;
    }

    if ((f_charge == ON) && (Current() > 0)) // Charging ?
    {
        ful_dsg_cap = 0;
    }

    if ((f_charge == 1) || (f_relax == 1)) // must dsg not relax
    {
        Count_10s = 0;
    }

    // if (((CellTemp > 15) && (CellTemp <= 45)) && ((beilv >= 10) && (beilv <= 70)))  // must charge or dsg .
    //{// chg clear . dsg : use
    if (V_min >= D_Discharge_0_voltage)
    {
        if (!f_charge) // must dsg not relax
        {
            if (f_study_d3_ful == ON)
            {
                I_abs_ful = I_abs + I_abs / 130;
                ful_dsg_cap += I_abs_ful;
                t_com8e_out = ful_dsg_cap / 14400;

                if (f_relax == 0)
                {
                    Count_10s++;
                    if (Count_10s >= 10)
                    {
                        Count_10s = 0;
                        //  t_com98_out++;
                    }
                }
            }
            else
            {
                t_com8b_out = 2;
                ful_dsg_cap = 0;
            }
        } // else  no need else , cause f_charge will clear all
    }
    else //  V_min <= D_Discharge_0_voltage
    {
        if (!f_charge)
        {
            if (f_study_d3_ful == ON) // 98
            {
                // can go here , must have updated cpl .
                // cause  f_study_d3_ful == ON means have f_study_d2 have dupdated ..
                ful_dsg_cap += I_abs;
                f_study_d3_ful = OFF;
                // ful_dsg_cap_FCC = ful_dsg_cap/3600;  // single
                ful_dsg_cap_FCC = ful_dsg_cap / 14400; // 14400
                fcc_CEDV_Ture = ful_dsg_cap_FCC;       // update 0_voltage FCC
                t_com32_out = fcc_CEDV_Ture;
                f_fulchg_fuldsg = 1;
            }
        }
    }
}



void chg_pinghua_CEDV(void)
{
	if (f_charge == ON)
	{
		if (V_max >(t_com15/4-D_VCT_Chg_smooth_Voltage_thresh )  && (Current()>=D_VCT_Chg_smooth_current_low &&Current()<=D_VCT_Chg_smooth_current_high))
		{
    
			if (f_pinghua_conditon_CE == 0)
			{
				temp_Cur_CE = Current();
				f_pinghua_conditon_CE = 1;
				pinghua_soc_start_CE = SOC_CEDV_show;

			}
			//if (f_pinghua_conditon_CE == 1 && buchang_con_cnt < D_PINGHUA_TIME) // must have this , or the next circle will not come in .
			if (f_pinghua_conditon_CE == 1 && buchang_con_cnt_CE < D_VCT_Chg_smooth_current_time) // must have this , or the next circle will not come in .
			{      
				buchang_con_cnt_CE++; // condition reach  + 1
			}
			// if (f_pinghua_work_CE == 0 && f_pinghua_conditon_CE == 1 && buchang_con_cnt == 40 && (temp_Cur - t_com0a >= D_PINGHUA_CUR_RANGE ))
			if (f_pinghua_work_CE == 0 && f_pinghua_conditon_CE == 1 && buchang_con_cnt_CE >= 40 && (temp_Cur_CE - Current() >= D_VCT_Chg_smooth_current_range))
			// use conditon == 1 , in case come into again when condition reach
			{
				// about  100-t_com2c) * FCC /39
				f_pinghua_work_CE = 1;
			}
			if (SOC_CEDV_show < 100 && f_pinghua_work_CE == 1) // 
			{

				// chg_smooth_cur = (uint32_t)(100 - pinghua_soc_start) * t_com0f/D_CHG_PINGHUA_FACTOR; // chg_buchang_value = (100-t_com2c) * FCC /100 *3600 /1400;
				// 	  // can not use 100 -t_com2c , it will make the real less .   cur = cap / t .
				chg_smooth_cur_CE = (uint32_t)(100 - pinghua_soc_start_CE) * t_com10/D_VCT_Chg_smooth_cap_time*36;

                //  0.03* fcc *3600 
			}
			else
			{
				f_pinghua_work_CE = 0; // control rsoc = 100  // use this control outer function ,can not delete
			}
		}
		else
		{

          
			f_pinghua_conditon_CE = 0;
			f_pinghua_work_CE = 0;
			buchang_con_cnt_CE = 0;
		}
	}
	else
	{

		f_pinghua_conditon_CE = 0;
		f_pinghua_work_CE = 0;
		buchang_con_cnt_CE = 0;
	}
}

void Calc_HoseiRC_CEDV(uint32_t lrc)
{
    long lwork;

    static uint16_t dis_fac_cpl_CEDV;
    uint32_t soc_temp_CE;

    if (f_cp_l == ON)
    {
        if (f_cp_l_last_CEDV == OFF)
        {
            if (0 != D_CP_L)
            {
                soc_temp_CE = SOC_CEDV_show;
                dis_fac_cpl_CEDV = soc_temp_CE * 1000 / (D_CP_L * 10);
            }
            else
            {
                dis_fac_cpl_CEDV = 100;
            }
            if (SOC_CEDV_show >= D_CP_L)
            {
                if (dis_fac_cpl_CEDV <= 109)
                {
                    dis_fac_cpl_CEDV = 100; // Subtruct correction value
                }
                else if (dis_fac_cpl_CEDV >= 150) // 5---92
                {
                    dis_fac_cpl_CEDV = 150;
                }
            }
            else
            {
                dis_fac_cpl_CEDV = 100;
            }
        }

        Record_lrc_w_CEDV_fcc_show -= dis_fac_cpl_CEDV * cur_qmax_chu_fcc / 100; // muti
        Record_lrc_w_CEDV -= I_abs;
    }
}

void Calc_RC_CEDV(void)
{

    static uint8_t adlogc_CE; // Power consumption 10times counter
    uint32_t lwork;
    uint16_t twork;
    static uint16_t VoltagetoRSOCcount_CEDV;
    uint16_t qmax_chu_fcc = 10000;

    CellTemp_use_rsoc = CellTemp;

    if ((uint16_t)((long)I_abs * 100 / D_Design_Capacity_mAh) >= 50)
    {
        if (CellTemp_use_rsoc >= 10)
        {
            D_0PVOLT = D_Discharge_0_voltage; // D_Discharge_0_voltage D_0PVOLT
        }
        if ((CellTemp_use_rsoc >= 5) && (CellTemp_use_rsoc < 10))
        {
            D_0PVOLT = D_Discharge_0_voltage - D_Voltage_5_10CLimit; // D_0PVOLT5_Tempera_10
        }
        else if (CellTemp_use_rsoc < 5)
        {
            // D_0PVOLT= D_0PVOLT_Tempera_less_than_5 ;
            D_0PVOLT = D_Discharge_0_voltage - D_Voltage_5CLimt;
        }
    }
    else
    {
        D_0PVOLT = D_Discharge_0_voltage;
    }

    static uint8_t acpl_cnt_CE;
    if ((f_charge == ON) && (Current() > 0)) // Charging ?
    {
        if (f_fullchg_CEDV == OFF)
        {
            f_study_d3_ful = OFF;
            //   ful_dsg_cap = 0 ;
        }
    }

    if (0 != fcc_CEDV_Ture)
    {
        qmax_chu_fcc = t_com10 * 10000 / fcc_CEDV_Ture;
    }
    else
    {
        qmax_chu_fcc = 10000;
    }

    Calc_fulchg_dsg_cap(); //

    cur_qmax_chu_fcc = I_abs * (qmax_chu_fcc / 10000) + I_abs * (qmax_chu_fcc % 10000 / 1000) / 10 +
                       I_abs * (qmax_chu_fcc % 1000 / 100) / 100 + I_abs * (qmax_chu_fcc % 100 / 10) / 1000 +
                       I_abs * (qmax_chu_fcc % 10) / 10000;

    if (Current() > 0)
    {
         chg_pinghua_CEDV();

        if (f_pinghua_work_CE == 1)
        {
            t_com9c_out = 1;
            // lrc_w += chg_smooth_cur - divi_by_1k * 3;
            Record_lrc_w_CEDV_fcc_show += chg_smooth_cur_CE;
        }
        else
        {
            t_com9c_out = 2;
            Record_lrc_w_CEDV_fcc_show += cur_qmax_chu_fcc;
            // Record_lrc_w_CEDV_fcc_show += I_abs;
        }
        Record_lrc_w_CEDV += I_abs;

        VoltagetoRSOCcount_CEDV = 0;
        if ((f_cp_l == ON)               // CP_L detected ?
            && (SOC_CEDV_show > D_CP_L)) // & RSOC > CP_L ?
        {
            f_cp_l = OFF; // Clear CP_L detection flag
        }
    }
    else // Current()<=0
    {
        // if(V_min < D_Discharge_0_voltage)		// lower than 0% voltage ? D_0PVOLT
        if (V_min <= D_0PVOLT)
        {
            VoltagetoRSOCcount_CEDV++;
            if (VoltagetoRSOCcount_CEDV >= D_Discharge_0_voltage_Delay * 4) // D_Discharge_0_voltage_Delay*4
            {
                VoltagetoRSOCcount_CEDV = D_Discharge_0_voltage_Delay * 4;
                Record_lrc_w_CEDV_fcc_show = 0; // Correction capacity = 0
                t_com0f = 0;                    // RC[mAh] = 0
                SOC_CEDV_show = 0;
                return;
            }
        }
        else
        {
            VoltagetoRSOCcount_CEDV = 0;
        }

        if (I_abs <= D_FCC_Min_current_of_cap_calc) // Current < not count curr ?
        {
            if (adlogc_CE >= 9) // Consumption current piles up 10 times ?
            {
                
                Record_lrc_w_CEDV -= D_FCC_Consum_current_of_discharge; // Take dischg consumption curr
                Record_lrc_w_CEDV_fcc_show -= D_FCC_Consum_current_of_discharge;
            }
        }
        else
        {                       // Now discharging
            Calc_CPVolt();      // Calculate CP_x voltage
            lwork = I_abs;      // Make data for RC integration
            if (adlogc_CE >= 9) // Consumption current piles up 10 times ?
            {
                lwork += D_FCC_Consum_current_of_discharge; // Add dischg consumption curr
            }

            // Already CP_H is detected
            if (f_cp_l == OFF) // Not detect CP_L ?
            {
                if (V_min < tcpl_v) // MinV < CP_L voltage ?
                {
                    acpl_cnt_CE++; // Increment CP_L det. counter
                    // if( acpl_cnt_CE == 4 )		// Detect 4 times ?
                    if (acpl_cnt_CE >= D_CP_Delay * 4) // Detect 4 times ?  //13 second for dbpt
                    {
                        acpl_cnt_CE = 0; // Clear CP_L detection counter
                        f_cp_l = ON;     // Set CP_L detect flag
                                         // Calculate RC correction
                        Calc_HoseiRC_CEDV(lwork);
                        // }
                    }
                    else
                    { // Less than 4 times
                        Record_lrc_w_CEDV_fcc_show -= cur_qmax_chu_fcc;
                        Record_lrc_w_CEDV -= I_abs;
                    }
                }
                else //  V_min >= tcpl_v
                {
                    acpl_cnt_CE = 0;
                    Record_lrc_w_CEDV_fcc_show -= (cur_qmax_chu_fcc * 1.02);
                    Record_lrc_w_CEDV -= I_abs;
                }
            }
            else
            {                             // Already CP_L is detected
                Calc_HoseiRC_CEDV(lwork); // Calculate RC correction
            }
        }
        adlogc_CE++;         // Inc consumption curr counter
        if (adlogc_CE == 10) // Count 10 ?
        {
            adlogc_CE = 0; // Clear the counter
        }
    }

    if (Record_lrc_w_CEDV_fcc_show >= t_com10 * 14400) // this is show for out
    {
        Record_lrc_w_CEDV_fcc_show = t_com10 * 14400;
    }

    //  if (Record_lrc_w_CEDV >= t_com10 * 14400+ t_com10 * 286 + )  // qmax * 101.99
    //
    if (Record_lrc_w_CEDV >= t_com10 * 14686) // qmax * 101.99
    {
        Record_lrc_w_CEDV = t_com10 * 14686;
    }

    // no need more than  (V_min > D_0PVOLT)
    if (SOC_CEDV_show != 0)
    {
        if (Record_lrc_w_CEDV_fcc_show <= t_com10 * 80)
        {
            Record_lrc_w_CEDV_fcc_show = t_com10 * 80; // Set 0
        }
        if (Record_lrc_w_CEDV_fcc_show_last <= t_com10 * 80)
        {
            Record_lrc_w_CEDV_fcc_show_last = t_com10 * 80; //
        }
    }
    else //  (V_min > D_0PVOLT)  && soc == 0
    {
        if (!f_charge)
        {
            Record_lrc_w_CEDV_fcc_show = 0;
            Record_lrc_w_CEDV_fcc_show_last = 0;
        }
    }

    if (Record_lrc_w_CEDV_fcc_show < 0)
    {
        Record_lrc_w_CEDV_fcc_show = 0; // Set 0
    }
    if (Record_lrc_w_CEDV_fcc_show_last < 0)
    {
        Record_lrc_w_CEDV_fcc_show_last = 0; //
    }

    Record_lrc_w_CEDV_fcc_show_last = Record_lrc_w_CEDV_fcc_show;

    Make_RC_CEDV();

    t_com91_out = t_com0f_CEDV;

    f_cp_l_last_CEDV = f_cp_l_last;
}

void Calc_RSOC_CEDV(void)
{
    uint16_t atwork1;
    uint16_t atwork2;
    static uint8_t Cnt_40_CE;
    atwork1 = (uint16_t)((((long)t_com0f * 2000) / t_com10 + 10) / 2);

    if (!f_charge)
    {
        if (atwork1 >= 10) // soc more than 1%  .  jia 1 .
        {
            atwork1 += 5;
        }
    }
    if (atwork1 > 995)
    {
        if (D_SBS_Gauging_Configuration_RSOCL == ON) // More than 99% ?
        {
            if (f_VCT_CEDV)
            {
                atwork1 = 100; // Set to 100% (Don't make >100)
            }
            else
            {
                atwork1 = 99;
            }
        }
        else
        {
            atwork1 /= 10;
        }
    }
    else if (atwork1 <= 10 && D_SBS_Gauging_Configuration_1PERCENT_HOLD)
    {
        if (Current() < 0 && f_discharge && f_relax == 0) // f_discharge -->relax with delay
        {
            // if(V_min >= D_Discharge_0_voltage) //  D_0PVOLT
            if (V_min > D_0PVOLT)
            {
                if (SOC_CEDV_show > 0) // in case , when discharge , voltage raise up . still hold 1
                {
                    atwork1 = 1; // soc >= 1 , from relax to dsg .,hold 1 .  when dsg .
                }
                else
                {
                    atwork1 = 0; // soc = 0 , relax to dsg : voltage raise , not change to 1 .
                }
                Cnt_40_CE = 0;
            }
            else // V_min <= D_0PVOLT
            {
                Cnt_40_CE++;
                if (Cnt_40_CE >= D_Discharge_0_voltage_Delay * 4) // D_Discharge_0_voltage_Delay*4
                {
                    Cnt_40_CE = D_Discharge_0_voltage_Delay * 4;
                    atwork1 = 0;
                }
                else // V_min <= D_0PVOLT   Cnt_40_CE <  D_Discharge_0_voltage_Delay*4
                {
                    // atwork1 = 0;   when it is soc = 0 first , can not make soc  =1  ;
                    if (SOC_CEDV_show > 0)
                    {
                        atwork1 = 1; //  Cnt_40_CE will control ,if
                    }
                    else
                    {
                        atwork1 = 0;
                    }
                }
            }
        }
        else
        {
            atwork1 /= 10;
        }
    }
    else
    {
        atwork1 /= 10;
    }

    SOC_CEDV_show = atwork1;
    t_com0d = SOC_CEDV_show; // Set to RSOC  RSOC

    atwork2 = (uint16_t)((((long)t_com0f_CEDV * 2000) / t_com10) / 2); // jia 0.99%    // to do 20250919
    SOC_CEDV = atwork2 / 10;
    t_com8d_out = SOC_CEDV;

    if (BatteryMode(CAPM) == ON)
    {
        t_com0fCap = (long)t_com0f * D_Design_Voltage / 10000;                    // cWh
        t_com10Cap = (long)t_com10 * D_Design_Voltage / 10000;                    // cWh
        _DesignCapacity = (long)D_Design_Capacity_mAh * D_Design_Voltage / 10000; // cWh  //20221110-YYT
        _RemainingCapacityAlarm = (long)D_Data_Remaining_Wh_Capacity_Alarm;       // cWh
        BatteryMode(CAPM) = ON;
    }
    else
    {
        t_com0fCap = t_com0f; // mAh
        t_com10Cap = t_com10; // mAh
        _DesignCapacity = D_Design_Capacity_mAh;
        _RemainingCapacityAlarm = D_Data_Remaining_Ah_Capacity_Alarm; // cWh//
        BatteryMode(CAPM) = OFF;
    }
}

static void FullCharge_CEDV(void)
{
    uint16_t twork;

    //  if (D_Control_flag_1_DIS_DSG_Releaning == OFF) // Dischg relearn not disable ?
    // {
    //     f_study_d = ON; // Set discharge relearn flag
    //     f_study_d1 = ON;
    //     f_study_d2 = ON;
    f_study_d3_ful = ON; // fulchg and ful dsg .
    // }

    // if (Ts_max < D_FCC_relearn_temp_limit || f_study_c == OFF) // Less than relearn limit temp  // or Charge relearn flag=OFF ?
    if (Ts_max < D_FCC_relearn_temp_limit)
    {
    }
    else
    {
        Record_lrc_w_CEDV_fcc_show = (uint32_t)t_com10 * (60 * 60 * 4); // idea rc * 14400
        SOC_CEDV_show = 100;                                            // RSOC=100%
        t_com0f = t_com10;                                              // Update RemainingCapacity()
        Record_lrc_w_CEDV = (uint32_t)t_com10 * 14686;
        SOC_CEDV = 101; // soc_CEDV =101 ;
    }

    if (f_fullchg_CEDV == OFF) // FULLY_CHARGED == OFF ?
    {
        Record_lrc_w_CEDV_fcc_show = (long)t_com10 * 14400; // Calc RC integration work
        t_com0f = t_com10;                                  // Update RemainingCapacity()
        SOC_CEDV_show = 100;                                // RSOC=100%
        Record_lrc_w_CEDV = (uint32_t)t_com10 * 14686;      // full qmax* 1.0199    casue calc soc_CEDV use :  rc /fcc
        SOC_CEDV = 101;                                     // soc_CEDV =101 ;
    }
    f_fullchg_CEDV = ON; // Set FULLY_CHARGED
    f_VCT_CEDV = ON;
    f_ful_chg_once = 1;
    lmaxerr_cnt = 0;      // Clear MaxError counter
    _ChargingCurrent = 0; // ChargingCurrent() = 0

    Record_lrc_w_CEDV_fcc_show_last = Record_lrc_w_CEDV_fcc_show;
}

void FullCharge_Chk_CEDV(void)
{
    // FCCCEDV

    uint16_t twork;

    if (f_charge == ON && f_chg) // Charging current detection ?
    {
        // t_com80_out = V_max;
        t_com4e_out = I_abs;

        if (f_fullchg_CEDV == ON) // FULLY_CHARGED = ON ?
        {
            if (t_com0f >= t_com10) // RC >= FCC ?
            {
                FullCharge_CEDV(); // Full Charge Processing
            }
        }
        else
        {
            if ((V_max >= (_ChargingVoltage / NUMBER_SERIES - D_Termination_Charge_Term_Voltage)) && (_AverageCurrent < Charge_Term))
            {
                tfc_cnt_CEDV++; // Full Charge check count + 1
                rc_integral_CEDV += I_abs;

                // Full charge determination time elapsed ?
                if (tfc_cnt_CEDV >= D_Termination_Fullcharge_judgement_time*4)
                {

                    if (rc_integral_CEDV / 4 / 3600 >= D_Termination_Charge_Term_Taper_Capacity)
                    {
                        tfc_cnt_CEDV = 0;
                        rc_integral_CEDV = 0;
                        FullCharge_CEDV(); // Full Charge Processing
                    }
                    else
                    {
                        tfc_cnt_CEDV = D_Termination_Fullcharge_judgement_time - 1;
                    }
                }
            }
            
        }
    }
    else
    {
        tfc_cnt_CEDV = 0; // Clear Full Charge check count
        rc_integral_CEDV = 0;
    }

    // t_com82_out = tfc_cnt_CEDV ;
    //   t_com85_out =D_Termination_Charge_Term_Taper_Capacity ;
}

void fuse_low()
{
    FUSE_OUT(0);
    f_fuse_out = OFF;
}

void FUSE_Contrl()
{
    if (f_fuse_out)
    {
        if (D_FETOptions_PACK_FUSE)
        {
            if (PackVoltage() > D_Fuse_Min_Blow_Fuse_Voltage)
            {
                FUSE_OUT(1);
                if (!getSoftTimerStatus(SOFT_TIMER_FUSE_LOW_ID))
                {
                    StartSoftTimer(SOFT_TIMER_FUSE_LOW_ID, SINGLE_MODE, D_Fuse_Blow_Timeout * 1000, fuse_low);
                }

                // fuse_blow_flag = 1;
                // // FUSE_OUT(1);
                // if(fuse_timeout/1000 > D_Fuse_Blow_Timeout)
                // {
                //     fuse_blow_flag = 0;
                //     fuse_timeout = 0;
                //     f_fuse_out = OFF;
                //     // FUSE_OUT(0);
                // }
            }
        }
        else
        {
            if (Voltage() > D_Fuse_Min_Blow_Fuse_Voltage)
            {
                FUSE_OUT(1);
                if (!getSoftTimerStatus(SOFT_TIMER_FUSE_LOW_ID))
                {
                    StartSoftTimer(SOFT_TIMER_FUSE_LOW_ID, SINGLE_MODE, D_Fuse_Blow_Timeout * 1000, fuse_low);
                }
            }
        }
    }
}
void FET_Contrl(void)
{
    static uint8_t flag = 0;
    if (((SafetyStatus(OTD) || SafetyStatus(UTD)) && f_fullchg) || SafetyStatus(COVL) || SafetyStatus(OCDL) || SafetyStatus(OTF) || SafetyStatus(ASCD) || SafetyStatus(ASCC) || SafetyStatus(AOLD) ||
        f_ship || SafetyStatus(AOLDL) || SafetyStatus(ASCDL) || SafetyStatus(ASCCL) ||
        (_PFStatus.value & 0xFFBFFFFF)) // D-ON && C-ON
    {
        Fet_Ctrl = FET_OFF;
        // flag = 0;
    }

    if (SafetyStatus(COV) || SafetyStatus(OCC1) || SafetyStatus(OCC2) || SafetyStatus(OTC) || SafetyStatus(UTC) || SafetyStatus(HWD) || SafetyStatus(PTO) || SafetyStatus(CTO) || SafetyStatus(OC) || SafetyStatus(PCHGC) || SafetyStatus(CHGC) || SafetyStatus(CHGV) || (!f_FET_EN && !f_CHG_EN)) // D-ON && C-OFF
    {
        Fet_Ctrl &= CFET_OFF;
        // flag = 0;
    }

    if ((SafetyStatus(CUV) && (!f_charge)) || SafetyStatus(CUVC) || SafetyStatus(OCD1) || SafetyStatus(OCD2) ||
        SafetyStatus(OTD) || SafetyStatus(UTD) || SafetyStatus(OCDL) || (!f_FET_EN && !f_DSG_EN)) // D-OFF && C-ON
    {
        Fet_Ctrl &= DFET_OFF;
        // flag = 0;
    }

    if (!f_IN_CFET || !f_SU_CFET)
    {
        Fet_Ctrl &= CFET_OFF;
    }
    /************************** Sleep Mode ******************************/
    if (!f_sleepPCFET)
    {
        Fet_Ctrl &= PCFET_OFF;
    }
    if (!f_sleepCFET)
    {
        Fet_Ctrl &= CFET_OFF;
    }
    if (!f_sleepDFET)
    {
        Fet_Ctrl &= DFET_OFF;
    }
    /*************************** Shutdown ********************************/
    if (!f_sdvDFET || !f_sdmDFET)
    {
        // printf("sdv %d\nsdm %d\n",f_sdvDFET,f_sdmDFET);
        Fet_Ctrl &= DFET_OFF;
    }
    if (!f_sdmCFET || !f_sdvDFET)
    {
        Fet_Ctrl &= CFET_OFF;
    }
    /*********************************************************************/
    if (D_DA_Configuration_NR == 0) // 5.16
    {
        if (!f_pres) // 5.16
        {
            Fet_Ctrl &= (DFET_OFF & CFET_OFF);
            // flag = 0;
        }
    }
    if (f_gs_fc)
    {
        if ((t_com0d == 100) && !f_discharge)
        {
            if (COFF_delay / 1000 >= 2)
            {
                COFF_delay = 0;
                flag = 1;
            }
            if (flag)
            {
                Fet_Ctrl &= CFET_OFF;
            }
        }
        else
        {
            flag = 0;
            if (!f_discharge)
            {
                Fet_Ctrl &= CFET_OFF;
                // flag = 0;
            }
        }
    }

    if (f_discharge && !(_PFStatus.value & 0xFFFFFFFF))
    {
        Fet_Ctrl |= 0x02;
    }

    Set_FET();
}

void CellBalance_Chk(void)
{
    uint8_t i;
    uint8_t awork;
    static uint32_t balace_delay = 0;
    if (D_Balancing_Configuration_CB && (f_charge || (D_Balancing_Configuration_CBR && f_relax))) // Rest or Charging
    {
        if (V_max < D_Cell_Enable_voltage_upper_limit && V_min >= D_Cell_Enable_voltage_lower_limit) // Is voltage a cell balancing possible range ?
        {
            awork = 0;                                          // Initialize work area
            if ((V_max - V_min) >= D_Cell_balancing_ON_voltage) // Is voltage "cell balancing On voltage" or more ?
            {
                for (i = 0; i < NUMBER_SERIES; i++) // Cell imbalance check loop
                {
                    // Is the voltage "cell balancing On voltage" or more ?
                    if ((afe_data.cell_vol_val[i] - V_min) >= D_Cell_balancing_ON_voltage)
                    {
                        awork |= acond_tbl[i]; // Set to cell balance list
                    }
                }
            }

            if (acb_w != 0) // Now controlling cell balance ?
            {
                for (i = 0; i < NUMBER_SERIES; i++) // imbalance check loop
                {
                    // Is it controlled cell ?
                    if ((acb_w & acond_tbl[i]) != 0)
                    {

                        lifetime_ram.cb_time_cell[i] += Periodtime; // Cell balance time
                        // Is the voltage less than "Cell balance OFF voltage" ?
                        if ((afe_data.cell_vol_val[i] - V_min) < D_Cell_balancing_OFF_voltage)
                        {
                            // Clear it from cell balance list
                            acb_w ^= acond_tbl[i];
                        }
                    }
                }
                if (acb_w == 0 && awork == 0) // All cell stop cell balance ?
                {
                    f_cb = OFF;
                    acb_w = 0; // Clear the list
                               // balace_delay = 0; // Clear delay time
                               // printf("tuichubalancen!\n");
                    afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC1 | DTDRV_CVBLC_CB_VC2 | DTDRV_CVBLC_CB_VC3 | DTDRV_CVBLC_CB_VC4, DISABLE);
                }
            }

            acb_w |= awork; // Merge control and start list

            if ((acb_w != 0)) //&& (!f_cb)) // Is there cell balance control ?
            {
                //    balace_delay += Periodtime;
                //     if (balace_delay >= 30 * 1000) // Cell balancing delay time ?
                //     {
                //         printf("balancen!\n");
                //          balace_delay = 0; // Clear delay time
                //          //afe_cb_control(acb_w);
                //          afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC1, ENABLE);

                //          f_cb = ON;
                //     }
                f_cb = ON;
                afe_dtdrv_vc_enable_ctrl(acb_w, ENABLE);
            }
        }
        else
        {
            f_cb = OFF;
            acb_w = 0;
        }
    }
    else
    {
        f_cb = OFF;
        acb_w = 0;
    }
    // a_com45[0] = acb_w;							// CellBalancing Status(Cell 1 - 4)
}

void Calc_ATTF(void)
{
    int num = 0;
    ATTF_SetChgFlag(f_charge);
    if (_AverageCurrent > 0)
    {
        ATTF_SetRC(t_com0f);
        ATTF_SetFCC(t_com10);
        ATTF_SetTEM(Ts_max); // set temperature
        ATTF_SetFCFlag(f_fullchg);

        _AverageTimeToFull = Calc_ATTF1(Current());
    }
    else
    {
        _AverageTimeToFull = 0xFFFF;
    }

    if (_AtRate > 0)
    {
        _AtRateTimeToFull = (long)(t_com10 - t_com0f) * 60 / ABS(_AtRate);
    }
    else
    {
        _AtRateTimeToFull = 0xFFFF;
    }
}

void Calc_ATTE(void)
{
    if (Current() < 0)
    {
        _RunTimeToEmpty = (long)t_com0f * 60 / ABS(Current());
    }
    else
    {
        _RunTimeToEmpty = 0xFFFF;
    }

    if (_AverageCurrent < 0)
    {
        _AverageTimeToEmpty = (long)t_com0f * 60 / ABS(_AverageCurrent);
    }
    else
    {
        _AverageTimeToEmpty = 0xFFFF;
    }

    //    if(_AverageTimeToEmpty <= t_com02)
    //    {
    //        f_rta_a = ON;
    //    }
    //    else
    //    {
    //        f_rta_a = OFF;
    //    }

    // if (_AtRate >= 0)
    // {
    //     _AtRateTimeToEmpty = 0xFFFF;
    // }
    // else
    // {
    _AtRateTimeToEmpty = (long)t_com0f * 60 / ABS(_AtRate);
    // }

    if (_AtRate >= 0)
    {
        _AtRateOK = 0x0001;
    }

    if (_AtRate < 0 && (_AtRate + Current()) >= 0)
    {
        _AtRateOK = 0x0001;
    }

    if (_AtRate < 0 && (_AtRate + Current()) < 0)
    {
        if (((long)(t_com0f * 360) / ABS(_AtRate + Current())) != 0)
        {
            _AtRateOK = 0x0001;
        }
        else
        {
            _AtRateOK = 0x0000;
        }
    }
}

void afe_cb_control(uint8_t status)
{

    /* 控制vc1 */
    if (status & DTDRV_CVBLC_CB_VC1)
    {
        afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC1, ENABLE);
        // printf("enable cb vc1");
    }

    if (status & DTDRV_CVBLC_CB_VC2)
    {
        afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC2, ENABLE);
        // printf("enable cb vc2");
    }

    if (status & DTDRV_CVBLC_CB_VC3)
    {
        afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC3, ENABLE);
        //  printf("enable cb vc3");
    }

    /* 控制vc4 */
    if (status & DTDRV_CVBLC_CB_VC4)
    {
        afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC4, ENABLE);
        // printf("enable cb vc4");
    }

#if (defined(CBM8581))
    /* 控制vc5 */
    if (status & DTDRV_CVBLC_CB_VC5)
    {
        afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC5, ENABLE);
        // printf("enable cb vc5");
    }

#endif
}

void RSOC_HOLD(void)
{
    if (f_rsoc_hold)
    {
        if (!f_charge)
        {
            if (t_com0d > old_rsoc)
            {
                t_com0d = old_rsoc;
            }
        }
        old_rsoc = t_com0d;
    }
}

void pi_blance_enable(void)
{
    uint16_t awork;
    uint8_t i = 0;
    for (i = 0; i < NUMBER_SERIES; i++) // Cell imbalance check loop
    {

        awork |= acond_tbl[i]; // Set to cell balance list
    }
    f_cb = ON;
    afe_dtdrv_vc_enable_ctrl(awork, ENABLE);
}

void pi_blance_disable(void)
{
    f_cb = OFF;
    afe_dtdrv_vc_enable_ctrl(DTDRV_CVBLC_CB_VC1 | DTDRV_CVBLC_CB_VC2 | DTDRV_CVBLC_CB_VC3 | DTDRV_CVBLC_CB_VC4, DISABLE);
}
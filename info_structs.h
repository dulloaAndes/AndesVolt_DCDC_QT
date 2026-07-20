










//@0x38100000
typedef struct
{
    float VDCLinkL;
    float VDCLinkH;
    float tempLLC;
    float tempMAG;
    float tempINV;
    float tempFILT;
    float Vout;
    float Iout;
    float Pout;
    float OVER_DCH;
    float OVER_MOS;
    float OVER_CURR_OUT;
    float IMPos;
    float IMNeg;
    float IMosMed;
    float IMosSet;
    uint32_t raw_LCC_period;
    uint32_t estado_LCC;
    uint32_t estado_INV;
    int INV_Overcurrent;
    uint32_t error_code;
    uint32_t System_Fault_Inv;
    uint32_t System_Fault_LLC;
    uint32_t HW_Fault_Inv;
    uint32_t HW_Fault_LLC;
    uint32_t unique_id[4];
} t_inv_info;


//@0x38110000
typedef struct
{
    float VDCLink;
    float tempHM;
    float tempAmb;
    float tempJ12;
    float tempJ13;
    float chPower;
    float chMaxPower;
    float VPWin1;
    float VPWin2;
    float IPWin1;
    float IPWin2;
    float chIset;
    float chVset;
    int	chModo;
    int	chPwModo;
    int	errorCode;
    int chEnable;
    int estado;
    float ILeg1;
    float ILeg2;
    uint32_t unique_id[4];
} t_pan_info;


//@0x38120000
#define  CELL_COUNT_MAX		(12)
typedef struct{
    uint16_t Vcell[CELL_COUNT_MAX];
    uint16_t raw_VDCL_G1;
    uint16_t raw_Imed_G2;
    uint16_t raw_Iref_G3;
    uint16_t raw_Iaux_G4;
    uint16_t raw_Ref9_G5;
    uint16_t raw_VREF2;
    uint16_t estado;
    uint16_t error;
    uint16_t DisChrStat;
    uint16_t DisChrSet;
    uint16_t OvrVoltStat;
    uint16_t OvrVoltSet;
    uint16_t UnderVoltStat;
    uint16_t UnderVoltSet;
    int16_t pec_volt_score;
    uint16_t sw_state_ch;
    uint16_t sw_state_pch;
    uint16_t sw_state_dch;
    float Ibat;
    float VDCL;
    float VBat;
    float IAux;
    float Vref;
    float Vref9;
    float estado_caraga_bat;
    float IBat_Offset;
    float IBat_inst;
    float IAux_inst;
    uint32_t unique_id[4];
} t_bms;


//4 de estas estructuras para las temperaturas de los 4 distintos grupos de pilas
//@0x38130000-@0x38140000-@0x38150000-@0x38160000
typedef struct
{
    int8_t tempT1[16];
    int8_t tempT2[16];
    int8_t tempT3[16];
    int8_t tempT4[16];
    int8_t tempT5[16];
    float Rave[5];
} t_2Cell_temp_info;






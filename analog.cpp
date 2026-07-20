#include "analog.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <QSettings>

//#define SET_LOW_FAULTS




#define MAX_I_LEG1      (32.0)
#define MAX_I_LEG2      (32.0)

#define MIN_I_LEG1      (-32.0)
#define MIN_I_LEG2      (-32.0)

#define MAXI_I_LEG1      (32.0)
#define MAXI_I_LEG2      (32.0)

#define MINI_I_LEG1      (-32.0)
#define MINI_I_LEG2      (-32.0)


#define MAX_V_BAT        (400.0)
#define MAX_V_BUS        (400.0)
#define MIN_V_BAT        (-20.0)
#define MIN_V_BUS        (-20.0)

#define MAXI_V_BAT       (400.0)
#define MAXI_V_BUS       (430.0)
#define MINI_V_BAT       (-50.0)
#define MINI_V_BUS       (-50.0)

#ifndef SET_LOW_FAULTS
    #define MAX_I_BAT       (32.0)
    #define MAX_I_BUS       (32.0)
    #define MIN_I_BAT       (-32.0)
    #define MIN_I_BUS       (-32.0)
    #define MAXI_I_BAT       (32.0)
    #define MAXI_I_BUS       (32.0)
    #define MINI_I_BAT       (-32.0)
    #define MINI_I_BUS       (-32.0)
#else
    #define MAX_I_BAT       (3.0)
    #define MAX_I_BUS       (3.0)
    #define MIN_I_BAT       (-3.0)
    #define MIN_I_BUS       (-3.0)
    #define MAXI_I_BAT       (5.0)
    #define MAXI_I_BUS       (5.0)
    #define MINI_I_BAT       (-5.0)
    #define MINI_I_BUS       (-5.0)
#endif

/*
void Analog::ADC_AVE_SET(quint32 registro,quint32 valor){
    switch(registro){
    case CH_1A: //nada que hacer
        break;
    case CH_1B: //nada que hacer
        break;
    case CH_2A:
        ADC_RAW_VAL(10) = valor;
        break;
    case CH_2B:
        ADC_RAW_VAL(12) = valor;
        break;
    case CH_3A: //nada que hacer
        break;
    case CH_3B: //nada que hacer
        break;
    case CH_4A: //nada que hacer
        break;
    case CH_4B: //nada que hacer
        break;
    default://nada que hacer
        break;
    }
}

void Analog::ADC_INST_SET(quint32 registro,quint32 valor){
    switch(registro){
    case CH_1A:
        ADC_RAW_VAL(8) = valor;
        break;
    case CH_1B:
        ADC_RAW_VAL(9) = valor;
        break;
    case CH_2A:
        ADC_RAW_VAL(11) = valor;
        break;
    case CH_2B:
        ADC_RAW_VAL(13) = valor;
        break;
    case CH_3A: //nada que hacer
        break;
    case CH_3B: //nada que hacer
        break;
    case CH_4A: //nada que hacer
        break;
    case CH_4B: //nada que hacer
        break;
    default://nada que hacer
        break;
    }
}
*/




Analog::Analog(QObject *parent, quint32 pr_base_addr, quint32 pr_base_addr_sd, quint32 pr_base_addr_sc) : QObject(parent)
{
    int i;


    analog_val.I_LEG1 = 0.0;
    analog_val.I_LEG1_offset = 0.0;
    analog_val.I_LEG2 = 0.0;
    analog_val.I_LEG2_offset = 0.0;
    analog_val.I_BAT = 0.0;
    analog_val.I_BAT_offset = 0.0;
    analog_val.I_BUS = 0.0;
    analog_val.I_BUS_offset = 0.0;
    analog_val.V_BAT = 0.0;
    analog_val.V_BUS = 0.0;
    analog_val.TEMP_LEG1 = 0.0;
    analog_val.TEMP_LEG2 = 0.0;
    analog_val.TEMP_CTR_BRD = 0.0;
    analog_val.TEMP_EX_REF = 12.0;

    loadCalib();

    calib_conv = false;

    base_addr = pr_base_addr;
    memoria = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria, base_addr);

    adc_corriendo = false;
    ADC_CTRL = ADC_CTRL_ESCLR | ADC_CTRL_DSCLR;


    setAdcAveLimits(CH_0A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_0A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcAveLimits(CH_0B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_0B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);

    setAdcAveLimits(CH_5A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_5A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcAveLimits(CH_5B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_5B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);

    setAdcAveLimits(CH_6A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_6A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcAveLimits(CH_6B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_6B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);

    setAdcAveLimits(CH_7A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_7A,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcAveLimits(CH_7B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);
    setAdcInstLimits(CH_7B,-ADC_REF_RANGE,ADC_REF_RANGE,1.0,0.0);




    setAdcAveLimits(CH_I_LEG1,MIN_I_LEG1,MAX_I_LEG1,ADC_I_GAIN,0.0);
    setAdcAveLimits(CH_I_LEG2,MIN_I_LEG2,MAX_I_LEG2,ADC_I_GAIN,0.0);
    setAdcAveLimits(CH_I_BAT,MIN_I_BAT,MAX_I_BAT,ADC_I_GAIN,0.0);
    setAdcAveLimits(CH_I_BUS,MIN_I_BUS,MAX_I_BUS,ADC_I_GAIN,0.0);

    setAdcInstLimits(CH_I_LEG1,MINI_I_LEG1,MAXI_I_LEG1,ADC_I_GAIN,0.0);
    setAdcInstLimits(CH_I_LEG2,MINI_I_LEG2,MAXI_I_LEG2,ADC_I_GAIN,0.0);
    setAdcInstLimits(CH_I_BAT,MINI_I_BAT,MAXI_I_BAT,ADC_I_GAIN,0.0);
    setAdcInstLimits(CH_I_BUS,MINI_I_BUS,MAXI_I_BUS,ADC_I_GAIN,0.0);

    base_addr_sd = pr_base_addr_sd;
    memoria_sd = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point_sd = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria_sd, base_addr_sd);

    SD_CTRL = SD_CTRL_SCLR;

    setSdAveLimits(SDCH_V_BAT,MIN_V_BAT,MAX_V_BAT,SD_V_GAIN,0.0);
    setSdAveLimits(SDCH_V_BUS,MIN_V_BUS,MAX_V_BUS,SD_V_GAIN,0.0);

    setSdInstLimits(SDCH_V_BAT,MINI_V_BAT,MAXI_V_BAT,SD_V_GAIN,0.0);
    setSdInstLimits(SDCH_V_BUS,MINI_V_BUS,MAXI_V_BUS,SD_V_GAIN,0.0);

    base_addr_sc = pr_base_addr_sc;
    memoria_sc = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point_sc = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria_sc, base_addr_sc);
    mem_point_sc_fp = (float *)mem_point_sc;

    setConf(SCH_V_BAT,0.0,SC_ESC_V);
    setConf(SCH_V_BUS,0.0,SC_ESC_V);
    setConf(SCH_I_BAT,0.0,SC_ESC_I);
    setConf(SCH_I_BUS,0.0,SC_ESC_I);
    setConf(SCH_I_LEG1,0.0,SC_ESC_I);
    setConf(SCH_I_LEG2,0.0,SC_ESC_I);

    timer = new QTimer(this);
    timer->setSingleShot(false);
    timer->setInterval(20);
    connect(timer,SIGNAL(timeout()),this,SLOT(on_timeout()));
    init_state = ais_none;

    timer->start();
}

void Analog::setAdcAveLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset){
    qint32 minVal,maxVal;
    quint32 temp;
    float temp_f;

    temp_f = gain * minVal_F + offset;
    temp_f /= ADC_REF_RANGE;
    temp_f *= ADC_MAX_RAW;
    if(temp_f > ADC_MAX_RAW) temp_f = ADC_MAX_RAW;
    if(temp_f < (-ADC_MAX_RAW)) temp_f = (-ADC_MAX_RAW);
    minVal = (qint32)temp_f;
    printf("ch=%d   G=%f minVal_F=%f offset=%f minClacF=%f minCalUi=0x%08X ",ch,gain,minVal_F,offset,temp_f,minVal);
    temp_f = gain * maxVal_F + offset;
    temp_f /= ADC_REF_RANGE;
    temp_f *= ADC_MAX_RAW;
    if(temp_f > ADC_MAX_RAW) temp_f = ADC_MAX_RAW;
    if(temp_f < (-ADC_MAX_RAW)) temp_f = (-ADC_MAX_RAW);
    maxVal = (qint32)temp_f;
    printf("maxVal_F=%f maxClacF=%f maxCalUi=0x%08X\n",maxVal_F,temp_f,maxVal);
    temp = (0x0000FFFF & ((quint32) minVal));
    temp |= ((0x0000FFFF & ((quint32) maxVal)) << 16);
   // ADC_AVE_SET(ch,temp);
    ADC_AVE_SET(ch) = temp;
}

void Analog::setAdcInstLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset){
    qint32 minVal,maxVal;
    quint32 temp;
    float temp_f;

    temp_f = gain * minVal_F + offset;
    temp_f /= ADC_REF_RANGE;
    temp_f *= ADC_MAX_RAW;
    if(temp_f > ADC_MAX_RAW) temp_f = ADC_MAX_RAW;
    if(temp_f < (-ADC_MAX_RAW)) temp_f = (-ADC_MAX_RAW);
    minVal = (qint32)temp_f;

    temp_f = gain * maxVal_F + offset;
    temp_f /= ADC_REF_RANGE;
    temp_f *= ADC_MAX_RAW;
    if(temp_f > ADC_MAX_RAW) temp_f = ADC_MAX_RAW;
    if(temp_f < (-ADC_MAX_RAW)) temp_f = (-ADC_MAX_RAW);
    maxVal = (qint32)temp_f;

    temp = (0x0000FFFF & ((quint32) minVal));
    temp |= ((0x0000FFFF & ((quint32) maxVal)) << 16);
    //ADC_INST_SET(ch,temp);
    ADC_INST_SET(ch) = temp;
}



void Analog::setSdAveLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset){
    qint32 minVal,maxVal;
    quint32 temp;
    float temp_f;

    temp_f = gain * minVal_F + offset;
    temp_f /= SD_REF_RANGE;
    temp_f *= SD_MAX_RAW;
    if(temp_f > SD_MAX_RAW) temp_f = SD_MAX_RAW;
    if(temp_f < (-SD_MAX_RAW)) temp_f = (-SD_MAX_RAW);
    minVal = (qint32)temp_f;
    printf("ch=%d   G=%f minVal_F=%f offset=%f minClacF=%f minCalUi=0x%08X ",ch,gain,minVal_F,offset,temp_f,minVal);
    temp_f = gain * maxVal_F + offset;
    temp_f /= SD_REF_RANGE;
    temp_f *= SD_MAX_RAW;
    if(temp_f > SD_MAX_RAW) temp_f = SD_MAX_RAW;
    if(temp_f < (-SD_MAX_RAW)) temp_f = (-SD_MAX_RAW);
    maxVal = (qint32)temp_f;
    printf("maxVal_F=%f maxClacF=%f maxCalUi=0x%08X\n",maxVal_F,temp_f,maxVal);
    temp = (0x0000FFFF & ((quint32) minVal));
    temp |= ((0x0000FFFF & ((quint32) maxVal)) << 16);
    SD_AVE_LIMITS(ch) = temp;
}

void Analog::setSdInstLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset){
    qint32 minVal,maxVal;
    quint32 temp;
    float temp_f;

    temp_f = gain * minVal_F + offset;
    temp_f /= SD_REF_RANGE;
    temp_f *= SD_MAX_RAW;
    if(temp_f > SD_MAX_RAW) temp_f = SD_MAX_RAW;
    if(temp_f < (-SD_MAX_RAW)) temp_f = (-SD_MAX_RAW);
    minVal = (qint32)temp_f;

    temp_f = gain * maxVal_F + offset;
    temp_f /= SD_REF_RANGE;
    temp_f *= SD_MAX_RAW;
    if(temp_f > SD_MAX_RAW) temp_f = SD_MAX_RAW;
    if(temp_f < (-SD_MAX_RAW)) temp_f = (-SD_MAX_RAW);
    maxVal = (qint32)temp_f;

    temp = (0x0000FFFF & ((quint32) minVal));
    temp |= ((0x0000FFFF & ((quint32) maxVal)) << 16);
    SD_INST_LIMITS(ch) = temp;
}

quint32 Analog::getRawVal(int ch){
    return ADC_RAW_VAL(ch);
}

qint16 Analog::getRawIntVal(int ch){
    quint32 tempU32;
    quint16 tempU16;
    qint16 tempI16;
    tempU32 = ADC_RAW_VAL(ch);
    tempU16 = (quint16)tempU32;
    tempI16 = (qint16)tempU16;
    return tempI16;
}

void Analog::on_timeout(){
    quint32 temp1,temp2;
    float f_temp;
    switch(init_state){
    default:
    case ais_none:
        //Algo paso con el cambio de Vivado y se fue a una version antigua del IP ADC
        //ADC_PINES = ADC_PINES_nRESET;
        ADC_CONF = ADC_CONF_SCLR_INI | ADC_CONF_SCLR | ADC_HW_MODE;
        init_state = ais_1nReset;
        break;
    case ais_1nReset:
        //Algo paso con el cambio de Vivado y se fue a una version antigua del IP ADC
        //ADC_PINES = ADC_HW_MODE | ADC_PINES_REFSEL | ADC_PINES_DVEN;
        ADC_CONF = ADC_CONF_CE | ADC_HW_MODE;
        init_state = ais_1conf;

        SD_CTRL = SD_CTRL_SCLR;

        break;
    case ais_1conf:
        //Algo paso con el cambio de Vivado y se fue a una version antigua del IP ADC
        //ADC_PINES = ADC_HW_MODE | ADC_PINES_REFSEL | ADC_PINES_DVEN | ADC_PINES_AVEN;
        ADC_CONF = ADC_CONF_CE | ADC_HW_MODE;
        init_state = ais_2conf;

        SD_CTRL = SD_CTRL_SCLR | SD_CTRL_CE;

        break;
    case ais_2conf:
        //Algo paso con el cambio de Vivado y se fue a una version antigua del IP ADC
        //ADC_PINES = ADC_HW_MODE | ADC_PINES_REFSEL | ADC_PINES_DVEN | ADC_PINES_AVEN | ADC_PINES_nRESET;
        ADC_CONF = ADC_CONF_CE | ADC_HW_MODE;
        init_state = ais_3conf;

        SD_CTRL = SD_CTRL_CE;


        break;
    case ais_3conf:

        setConf(SCH_V_BAT,0.0,SC_ESC_V);
        setConf(SCH_V_BUS,0.0,SC_ESC_V);
        setConf(SCH_I_BAT,0.0,SC_ESC_I);
        setConf(SCH_I_BUS,0.0,SC_ESC_I);
        setConf(SCH_I_LEG1,0.0,SC_ESC_I);
        setConf(SCH_I_LEG2,0.0,SC_ESC_I);

        ADC_CTRL = ADC_CTRL_ECE | ADC_CTRL_DCE;
        adc_corriendo = true;
        emit adc_ok();
        init_state = ais_conv;

        break;
    case ais_conv:

        analog_val.V_BAT = getVal(SCH_V_BAT);
        analog_val.V_BUS = getVal(SCH_V_BUS);

        f_temp = getVal(SCH_I_BAT);
        if(calib_conv){
                analog_val.I_BAT_offset = analog_val.I_BAT_offset*0.9 + f_temp*0.1;
        }
        analog_val.I_BAT = f_temp - analog_val.I_BAT_offset;

        f_temp = getVal(SCH_I_BUS);
        if(calib_conv){
                analog_val.I_BUS_offset = analog_val.I_BUS_offset*0.9 + f_temp*0.1;
        }
        analog_val.I_BUS = f_temp - analog_val.I_BUS_offset;

        f_temp = getVal(SCH_I_LEG1);
        if(calib_conv){
                analog_val.I_LEG1_offset = analog_val.I_LEG1_offset*0.9 + f_temp*0.1;
        }
        analog_val.I_LEG1 = f_temp - analog_val.I_LEG1_offset;

        f_temp = getVal(SCH_I_LEG2);
        if(calib_conv){
                analog_val.I_LEG2_offset = analog_val.I_LEG2_offset*0.9 + f_temp*0.1;
        }
        analog_val.I_LEG2 = f_temp - analog_val.I_LEG2_offset;


        analog_val.TEMP_EX_REF = (float)getRawIntVal(CH_T_12REF);
        analog_val.TEMP_EX_REF /= ADC_MAX_RAW;
        analog_val.TEMP_EX_REF *= ADC_REF_RANGE;
        analog_val.TEMP_EX_REF *= 2.0; //divisor de tension 12K+12K


        analog_val.TEMP_LEG1 = calcTemp(CH_T_LEG1);
        analog_val.TEMP_LEG2 = calcTemp(CH_T_LEG2);
        analog_val.TEMP_CTR_BRD = calcTemp(CH_T_BRD);

        emit newAdc();

        emit newCorrientes(analog_val.I_BAT);

        /*
        printf("ADC STAT = %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X %08X \n",ADC_RAW_VAL(CH_0A),
               ADC_RAW_VAL(CH_0B),ADC_RAW_VAL(CH_1A),ADC_RAW_VAL(CH_1B),ADC_RAW_VAL(CH_2A),ADC_RAW_VAL(CH_2B),ADC_RAW_VAL(CH_3A),
               ADC_RAW_VAL(CH_3B),ADC_RAW_VAL(CH_4A),ADC_RAW_VAL(CH_4B),ADC_RAW_VAL(CH_5A),ADC_RAW_VAL(CH_5B),ADC_RAW_VAL(CH_6A),
               ADC_RAW_VAL(CH_6B),ADC_RAW_VAL(CH_7A),ADC_RAW_VAL(CH_7B));

        temp1 = ADC_FAULT_STATE;
        temp2 = ADC_FAULT_VAL;
        printf("                        Fault State= 0x%08X   Fault Val = 0x%08X\n",temp1,temp2);
        */

        break;
    }
}

//2021-07-26: modificacion de calibracion automatica a manual
void Analog::setCalib(bool calib){
    calib_conv = calib;
}

#define RUTA_CALIB              QString("CALIB_SETTING/")
#define SET_SETTING_CALIB(m)    setting.setValue(RUTA_CALIB+ QString("/" #m),QString::number(analog_val.m,'f',3))
//2021-07-26: modificacion de calibracion automatica a manual
void Analog::saveCalib(){
    QSettings setting(QString("/home/root/dcdcICalib.ini"),QSettings::IniFormat);

    SET_SETTING_CALIB(I_LEG1_offset);
    SET_SETTING_CALIB(I_LEG2_offset);
    SET_SETTING_CALIB(I_BAT_offset);
    SET_SETTING_CALIB(I_BUS_offset);
}

#define LOAD_SETTING_CALIB(m)   if(setting.value(RUTA_CALIB + QString("/" #m))!=QVariant()){ \
                                    f_aux = setting.value(RUTA_CALIB + QString("/" #m)).toFloat(&ok); \
                                    if(ok) analog_val.m = f_aux; else analog_val.m = 0.0;} \
                                else {analog_val.m = 0.0;}
//2021-07-26: modificacion de calibracion automatica a manual
void Analog::loadCalib(){
    float f_aux;
    bool ok;
    QSettings setting(QString("/home/root/dcdcICalib.ini"),QSettings::IniFormat);

    LOAD_SETTING_CALIB(I_LEG1_offset);
    LOAD_SETTING_CALIB(I_LEG2_offset);
    LOAD_SETTING_CALIB(I_BAT_offset);
    LOAD_SETTING_CALIB(I_BUS_offset);
}

#define APPEND_LOG_ANALOG(x,z,w) linea += QByteArray::number(getFailVal(x)-w,'f',z) + puntoComa

QByteArray Analog::logLine(){
    QByteArray linea,puntoComa;

    puntoComa = QByteArray(";");

    linea.clear();

    APPEND_LOG_ANALOG(SCH_V_BAT,2,0.0);
    APPEND_LOG_ANALOG(SCH_V_BUS,2,0.0);
    APPEND_LOG_ANALOG(SCH_I_BAT,3,analog_val.I_BAT_offset);
    APPEND_LOG_ANALOG(SCH_I_BUS,3,analog_val.I_BUS_offset);
    APPEND_LOG_ANALOG(SCH_I_LEG1,3,analog_val.I_LEG1_offset);

    linea += QByteArray::number(getFailVal(SCH_I_LEG2)-analog_val.I_LEG2_offset,'f',3);

    return linea;
}


void Analog::logFail(){
    emit append2Log("FAIL", logLine());
}



void Analog::setConf(int ch, float offset, float escala){
    SC_OFFSET(ch) = offset;
    SC_ESCALA(ch) = escala;
}

float Analog::getVal(int sch){
    return  SC_VAL(sch);
}


float Analog::getFailVal(int sch){
    return SC_FAIL(sch);
}


#define TERM_R_REF		(12000.0)
#define R0_TERM         (10000.0)
float Analog::calcTemp(int ch){
    float aux,rel;
    int auxi;
    qint16 rawInt;
    float f_temp;

    rawInt = getRawIntVal(ch);
    f_temp = (float)rawInt;
    f_temp /= ADC_MAX_RAW;
    f_temp *= ADC_REF_RANGE;

    rel = f_temp / analog_val.TEMP_EX_REF;
    aux = TERM_R_REF*(1.0-rel)/rel;
    aux -= 100.0; // 2x 49.9 en serie
    if(aux < 10.0){
        return -80.0;
    }

    rel = aux/R0_TERM;
    if(rel < 1.0){
        auxi = (int)(rel*200.0);
        return (float)tablaTempMenor1(auxi);
    }else{
        auxi = (int)(rel*rel*10.0);
        return  (float)tablaTempMayor1(auxi);
    }
    return -100.0;
}


qint8 Analog::tablaTempMayor1(int RtdivR0cuad_x10){
if(RtdivR0cuad_x10 > 250) return -13;
if(RtdivR0cuad_x10 < 10) return 25;
//;Delta;;0,005;;;Kelvin;273,15;;
//;Delta2;;0,1;;;T test;25;0,04;
//;;;;;;R test;10000;;
//;;;;;;Bk;3428
//;;;;;;;;;
//;(Rt/R0)² x 10;;;Temp;;;;;
switch(RtdivR0cuad_x10){
case 250: return -12;
case 249: return -12;
case 248: return -12;
case 247: return -11;
case 246: return -11;
case 245: return -11;
case 244: return -11;
case 243: return -11;
case 242: return -11;
case 241: return -11;
case 240: return -11;
case 239: return -11;
case 238: return -11;
case 237: return -11;
case 236: return -11;
case 235: return -11;
case 234: return -11;
case 233: return -11;
case 232: return -11;
case 231: return -11;
case 230: return -11;
case 229: return -11;
case 228: return -11;
case 227: return -11;
case 226: return -11;
case 225: return -11;
case 224: return -11;
case 223: return -10;
case 222: return -10;
case 221: return -10;
case 220: return -10;
case 219: return -10;
case 218: return -10;
case 217: return -10;
case 216: return -10;
case 215: return -10;
case 214: return -10;
case 213: return -10;
case 212: return -10;
case 211: return -10;
case 210: return -10;
case 209: return -10;
case 208: return -10;
case 207: return -10;
case 206: return -10;
case 205: return -10;
case 204: return -10;
case 203: return -10;
case 202: return -9;
case 201: return -9;
case 200: return -9;
case 199: return -9;
case 198: return -9;
case 197: return -9;
case 196: return -9;
case 195: return -9;
case 194: return -9;
case 193: return -9;
case 192: return -9;
case 191: return -9;
case 190: return -9;
case 189: return -9;
case 188: return -9;
case 187: return -9;
case 186: return -9;
case 185: return -9;
case 184: return -9;
case 183: return -8;
case 182: return -8;
case 181: return -8;
case 180: return -8;
case 179: return -8;
case 178: return -8;
case 177: return -8;
case 176: return -8;
case 175: return -8;
case 174: return -8;
case 173: return -8;
case 172: return -8;
case 171: return -8;
case 170: return -8;
case 169: return -8;
case 168: return -8;
case 167: return -8;
case 166: return -7;
case 165: return -7;
case 164: return -7;
case 163: return -7;
case 162: return -7;
case 161: return -7;
case 160: return -7;
case 159: return -7;
case 158: return -7;
case 157: return -7;
case 156: return -7;
case 155: return -7;
case 154: return -7;
case 153: return -7;
case 152: return -7;
case 151: return -6;
case 150: return -6;
case 149: return -6;
case 148: return -6;
case 147: return -6;
case 146: return -6;
case 145: return -6;
case 144: return -6;
case 143: return -6;
case 142: return -6;
case 141: return -6;
case 140: return -6;
case 139: return -6;
case 138: return -6;
case 137: return -5;
case 136: return -5;
case 135: return -5;
case 134: return -5;
case 133: return -5;
case 132: return -5;
case 131: return -5;
case 130: return -5;
case 129: return -5;
case 128: return -5;
case 127: return -5;
case 126: return -5;
case 125: return -5;
case 124: return -4;
case 123: return -4;
case 122: return -4;
case 121: return -4;
case 120: return -4;
case 119: return -4;
case 118: return -4;
case 117: return -4;
case 116: return -4;
case 115: return -4;
case 114: return -4;
case 113: return -3;
case 112: return -3;
case 111: return -3;
case 110: return -3;
case 109: return -3;
case 108: return -3;
case 107: return -3;
case 106: return -3;
case 105: return -3;
case 104: return -3;
case 103: return -2;
case 102: return -2;
case 101: return -2;
case 100: return -2;
case 99: return -2;
case 98: return -2;
case 97: return -2;
case 96: return -2;
case 95: return -2;
case 94: return -1;
case 93: return -1;
case 92: return -1;
case 91: return -1;
case 90: return -1;
case 89: return -1;
case 88: return -1;
case 87: return -1;
case 86: return -1;
case 85: return 0;
case 84: return 0;
case 83: return 0;
case 82: return 0;
case 81: return 0;
case 80: return 0;
case 79: return 0;
case 78: return 1;
case 77: return 1;
case 76: return 1;
case 75: return 1;
case 74: return 1;
case 73: return 1;
case 72: return 1;
case 71: return 2;
case 70: return 2;
case 69: return 2;
case 68: return 2;
case 67: return 2;
case 66: return 2;
case 65: return 3;
case 64: return 3;
case 63: return 3;
case 62: return 3;
case 61: return 3;
case 60: return 3;
case 59: return 4;
case 58: return 4;
case 57: return 4;
case 56: return 4;
case 55: return 4;
case 54: return 5;
case 53: return 5;
case 52: return 5;
case 51: return 5;
case 50: return 5;
case 49: return 6;
case 48: return 6;
case 47: return 6;
case 46: return 6;
case 45: return 7;
case 44: return 7;
case 43: return 7;
case 42: return 7;
case 41: return 8;
case 40: return 8;
case 39: return 8;
case 38: return 9;
case 37: return 9;
case 36: return 9;
case 35: return 10;
case 34: return 10;
case 33: return 10;
case 32: return 11;
case 31: return 11;
case 30: return 11;
case 29: return 12;
case 28: return 12;
case 27: return 13;
case 26: return 13;
case 25: return 14;
case 24: return 14;
case 23: return 15;
case 22: return 15;
case 21: return 16;
case 20: return 16;
case 19: return 17;
case 18: return 18;
case 17: return 18;
case 16: return 19;
case 15: return 20;
case 14: return 21;
case 13: return 22;
case 12: return 23;
case 11: return 24;
case 10: return 25;
}
return -100;
}

qint8 Analog::tablaTempMenor1(int RtdivR0x200){
if(RtdivR0x200 > 200) return 25;
if(RtdivR0x200 < 20) return 110;
//;Delta;;0,005;;;Kelvin;273,15;;
//;Delta2;;0,1;;;T test;25;0,04;
//;;;;;;R test;10000;;
//;;;;;;Bk;3428;
//;;;;;;;;;
//;(Rt/R0) x200;;;Temp;;;;;
switch(RtdivR0x200){
case 200: return 25;
case 199: return 25;
case 198: return 25;
case 197: return 25;
case 196: return 26;
case 195: return 26;
case 194: return 26;
case 193: return 26;
case 192: return 26;
case 191: return 26;
case 190: return 26;
case 189: return 26;
case 188: return 27;
case 187: return 27;
case 186: return 27;
case 185: return 27;
case 184: return 27;
case 183: return 27;
case 182: return 27;
case 181: return 28;
case 180: return 28;
case 179: return 28;
case 178: return 28;
case 177: return 28;
case 176: return 28;
case 175: return 29;
case 174: return 29;
case 173: return 29;
case 172: return 29;
case 171: return 29;
case 170: return 29;
case 169: return 29;
case 168: return 30;
case 167: return 30;
case 166: return 30;
case 165: return 30;
case 164: return 30;
case 163: return 30;
case 162: return 31;
case 161: return 31;
case 160: return 31;
case 159: return 31;
case 158: return 31;
case 157: return 31;
case 156: return 32;
case 155: return 32;
case 154: return 32;
case 153: return 32;
case 152: return 32;
case 151: return 32;
case 150: return 33;
case 149: return 33;
case 148: return 33;
case 147: return 33;
case 146: return 33;
case 145: return 34;
case 144: return 34;
case 143: return 34;
case 142: return 34;
case 141: return 34;
case 140: return 35;
case 139: return 35;
case 138: return 35;
case 137: return 35;
case 136: return 35;
case 135: return 36;
case 134: return 36;
case 133: return 36;
case 132: return 36;
case 131: return 36;
case 130: return 37;
case 129: return 37;
case 128: return 37;
case 127: return 37;
case 126: return 37;
case 125: return 38;
case 124: return 38;
case 123: return 38;
case 122: return 38;
case 121: return 39;
case 120: return 39;
case 119: return 39;
case 118: return 39;
case 117: return 40;
case 116: return 40;
case 115: return 40;
case 114: return 40;
case 113: return 41;
case 112: return 41;
case 111: return 41;
case 110: return 41;
case 109: return 42;
case 108: return 42;
case 107: return 42;
case 106: return 42;
case 105: return 43;
case 104: return 43;
case 103: return 43;
case 102: return 44;
case 101: return 44;
case 100: return 44;
case 99: return 44;
case 98: return 45;
case 97: return 45;
case 96: return 45;
case 95: return 46;
case 94: return 46;
case 93: return 46;
case 92: return 47;
case 91: return 47;
case 90: return 47;
case 89: return 48;
case 88: return 48;
case 87: return 48;
case 86: return 49;
case 85: return 49;
case 84: return 49;
case 83: return 50;
case 82: return 50;
case 81: return 50;
case 80: return 51;
case 79: return 51;
case 78: return 52;
case 77: return 52;
case 76: return 52;
case 75: return 53;
case 74: return 53;
case 73: return 54;
case 72: return 54;
case 71: return 55;
case 70: return 55;
case 69: return 55;
case 68: return 56;
case 67: return 56;
case 66: return 57;
case 65: return 57;
case 64: return 58;
case 63: return 58;
case 62: return 59;
case 61: return 59;
case 60: return 60;
case 59: return 60;
case 58: return 61;
case 57: return 62;
case 56: return 62;
case 55: return 63;
case 54: return 63;
case 53: return 64;
case 52: return 65;
case 51: return 65;
case 50: return 66;
case 49: return 67;
case 48: return 67;
case 47: return 68;
case 46: return 69;
case 45: return 69;
case 44: return 70;
case 43: return 71;
case 42: return 72;
case 41: return 73;
case 40: return 74;
case 39: return 74;
case 38: return 75;
case 37: return 76;
case 36: return 77;
case 35: return 78;
case 34: return 79;
case 33: return 80;
case 32: return 82;
case 31: return 83;
case 30: return 84;
case 29: return 85;
case 28: return 87;
case 27: return 88;
case 26: return 89;
case 25: return 91;
case 24: return 92;
case 23: return 94;
case 22: return 96;
case 21: return 98;
case 20: return 100;
}
}





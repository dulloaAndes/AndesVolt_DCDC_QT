#ifndef DCIN_CTRL_H
#define DCIN_CTRL_H

#include <QObject>
#include <QList>
#include <QTimer>
#include "analog.h"

#include "lcd_menu.h"
#include "lcd_enc.h"
#include "otros_io.h"


#define DCDC_SETFAULTS_EXT


#ifndef ADC_MASK
#define ADC_MASK(b)    (0x00000001 << b)
#endif

#define DC_PWM_VAL          (*(mem_point+0))
#define DC_CONF             (*(mem_point+1))
#define DC_OPT              (*(mem_point+2))
#define DC_DT               (*(mem_point+3))
#define DC_STAT             (*(mem_point+4))
#define DC_EN               (*(mem_point+5))

#define DC_CONF_CE                  ADC_MASK(0)
#define DC_CONF_SCLR                ADC_MASK(4)
#define DC_CONF_L1_LOW_TRG_EN       ADC_MASK(8)
#define DC_CONF_L1_UP_TRG_EN        ADC_MASK(9)
#define DC_CONF_MODO_PIN_L1D(m)     ((0x00000003 & m)<<16)
#define DC_CONF_MODO_PIN_L1U(m)     ((0x00000003 & m)<<20)
#define DC_CONF_MODO_PIN_LOW         (0)
#define DC_CONF_MODO_PIN_TRG         (1)
#define DC_CONF_MODO_PIN_HI          (2)
#define DC_CONF_MODO_PIN_ON          DC_CONF_MODO_PIN_LOW //logica negada en pulsos de disparo
#define DC_CONF_MODO_PIN_OFF         DC_CONF_MODO_PIN_HI //logica negada en pulsos de disparo

#define DC_OPT_MODO(m)              (0x00000007 & m)
#define DC_OPT_PWM_VAL_LATCH_MODE   ADC_MASK(3)
/////////////NUEVOS!!!!!!!!!!!!!!!!!!!!!!
#define DC_OPT_MODO_ACTUACION       ADC_MASK(4)
#define DC_OPT_ICAPTURE_NEG         ADC_MASK(5)
#define DC_OPT_DESATURACION_L_POL   ADC_MASK(8)
#define DC_OPT_DESATURACION_H_POL   ADC_MASK(9)
#define DC_OPT_DESATURACION_L_AUTO_RESET    ADC_MASK(10)
#define DC_OPT_DESATURACION_H_AUTO_RESET    ADC_MASK(11)
//////////////////////////////////////////////
#define DC_OPT_MODO_FREQ(m)         ((0x00000003 & m)<<12)
#define DC_OPT_SWAP_L1              ADC_MASK(14)
#define DC_OPT_L1_EN_2F1            ADC_MASK(16)
#define DC_OPT_L1_EN_2F2            ADC_MASK(20)
#define DC_OPT_STOP_POL             ADC_MASK(21)
#define DC_OPT_L1_LOW_TRG_FAIL      ADC_MASK(24)
#define DC_OPT_L1_UP_TRG_FAIL       ADC_MASK(25)
#define DC_OPT_L1_LOW_TRG_NEG       ADC_MASK(28)
#define DC_OPT_L1_UP_TRG_NEG        ADC_MASK(29)
#define DC_OPT_MODO_L1_ONLY         (4)
#define DC_OPT_MODO_FREQ_12K2_13B   (0) //@ 100MHz AXI Bus
#define DC_OPT_MODO_FREQ_24K4_12B   (1) //@ 100MHz AXI Bus
#define DC_OPT_MODO_FREQ_48K8_11B   (2) //@ 100MHz AXI Bus
#define DC_OPT_MODO_FREQ_97K6_10B   (3) //@ 100MHz AXI Bus


#define DC_DT_L1D_PS(m)               ((0x000000FF & m)<<0)
#define DC_DT_L1U_PS(m)               ((0x000000FF & m)<<8)
#define DC_DT_400n                    (40)
#define DC_DT_800n                    (80)
#define DC_DT_1000n                   (100)
#define DC_DT_1200n                   (120)
#define DC_DT_1400n                   (140)
#define DC_DT_1600n                   (160)
#define DC_DT_1800n                   (180)
#define DC_DT_2000n                   (200)
#define DC_DT_2200n                   (220)
#define DC_DT_2400n                   (240)
//0x3901 1233
#define DC_STAT_FAIL_INT            ADC_MASK(24)
#define DC_STAT_FAIL1_INT           ADC_MASK(25)
#define DC_STAT_FAIL2_INT           ADC_MASK(26)
#define DC_STAT_STOP_INT            ADC_MASK(27)
#define DC_STAT_DESAT_L_INT         ADC_MASK(28)
#define DC_STAT_DESAT_H_INT         ADC_MASK(29)
#define DC_STAT_FAIL_ALL            (DC_STAT_FAIL_INT | DC_STAT_FAIL1_INT | DC_STAT_FAIL2_INT | DC_STAT_STOP_INT | DC_STAT_DESAT_L_INT | DC_STAT_DESAT_H_INT)

#define DC_EN_L1_EN_VAL     ADC_MASK(0)
#define DC_EN_L1_EN_POL     ADC_MASK(8)

#define FAULT_1_0          (*(mem_point_fault+0))
#define FAULT_3_2          (*(mem_point_fault+1))
#define FAULT_UP(f)        ((0x0000FFFF & f)<<16)
#define FAULT_DOWN(f)      (0x0000FFFF & f)
#define FAULT_1A           ADC_MASK(0)
#define FAULT_1B           ADC_MASK(1)
#define FAULT_2A           ADC_MASK(2)
#define FAULT_2B           ADC_MASK(3)
#define FAULT_3A           ADC_MASK(4)
#define FAULT_3B           ADC_MASK(5)
#define FAULT_4A           ADC_MASK(6)
#define FAULT_4B           ADC_MASK(7)
#define FAULT_SD           ADC_MASK(8)


#define FAULT_I_LEG1        FAULT_1A
#define FAULT_I_LEG2        FAULT_1B
#define FAULT_I_BAT         FAULT_2A
#define FAULT_I_BUS         FAULT_2B
#define FAULT_T_LEG2        FAULT_3A
#define FAULT_T_LEG1        FAULT_3B
#define FAULT_T_BRD         FAULT_4A
#define FAULT_T_12REF       FAULT_4B
#define FAULT_V_SD          FAULT_SD


#define MAX_TEMP_BOOST               (60.0)
#define NOTHOT_TEMP_BOOST            (50.0)

class BOOST;


class MENU_GENERAL_MPPT : public LCD_MENU
{
    Q_OBJECT
public:
    explicit MENU_GENERAL_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();

protected:
    BOOST * mppt;
signals:

public slots:
    virtual void onNewEnc(int delta){}
    virtual void onNewSW(){}
};

class MENU_VALORES1_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_VALORES1_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();

};

class MENU_VALORES2_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_VALORES2_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();

};

class MENU_ALARMAS_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_ALARMAS_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();

};


class MENU_SETTIPO_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_SETTIPO_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();
private:
    int tipo;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};

class MENU_SETCHMODE_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_SETCHMODE_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();
private:
    int Chr_Mode;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};

class MENU_SETACT_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_SETACT_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();
private:
    float Actuacion_L;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};

class MENU_SETSAFE_MPPT : public MENU_GENERAL_MPPT
{
    Q_OBJECT
public:
    explicit MENU_SETSAFE_MPPT(QObject *parent = 0,BOOST * mppt_pr=NULL);
    virtual void render();
private:
    bool statSafe;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};



class BOOST : public QObject
{
    Q_OBJECT
public:
    explicit BOOST(QObject *parent = 0, quint32 pr_base_addr = 0, QByteArray modo_pr = QByteArray());
    quint32 getStat(){return DC_STAT;}
    float getVBUS(){return V_BUS;}
    float getIBUS(){return I_BUS;}
    float getVBAT(){return V_BAT;}
    float getIBAT(){return I_BAT;}
    float getILEG(){return I_LEG;}
    float getTemp(){return Boost_Temp;}
    bool isEnabled(){return convEn;}
    bool getSafeMode(){return modoSafe;}
    void setSafeMode(bool val){modoSafe = val;}
    bool getConvModo(){return modoBuck_nBoost;}
    bool getModoByPass(){return modoByPass;}
    void setConvModo(bool modoBuck_nBoost_pr){modoBuck_nBoost = modoBuck_nBoost_pr;}
    quint32 getRawPwmVal();
    float getISet(){return I_LEGP_Set;}
    float getActuacion(){return Actuacion;}
    QByteArray printStatus();

    QList<MENU_GENERAL_MPPT *> *  menu_list;

    MENU_GENERAL_MPPT * setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita,int idx);

    MENU_GENERAL_MPPT * menu_general_mppt;
    MENU_VALORES1_MPPT * menu_valores1_mppt;
    MENU_VALORES2_MPPT * menu_valores2_mppt;
    MENU_ALARMAS_MPPT * menu_alarmas_mppt;
    MENU_SETTIPO_MPPT * menu_settipo_mppt;
    MENU_SETCHMODE_MPPT * menu_setchmode_mppt;
    MENU_SETACT_MPPT * menu_setact_mppt;
    MENU_SETSAFE_MPPT * menu_setsafe_mppt;

private:
    QByteArray modo;
    volatile quint32 * mem_point;
    quint32 memoria;
    quint32 base_addr;
    bool convEn;
    void checkConvCalib();
    void appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_MPPT * menu, QString nombre);

    float I_LEG;
    float I_BAT;
    float I_BUS;
    float V_BAT;
    float V_BUS;
    float I_LEGP_Set;
    float Boost_Temp;
    float Actuacion;

    bool modoSafe;
    quint32 updateMenuCount;
    bool modoBuck_nBoost;
    bool modoByPass;
    quint32 last_fault;
    quint32 fault;
    bool isHot;

    bool desat_fault_L;
    bool desat_fault_H;

signals:
    void setFaults();
    void resetFaults();
    void faultIssued(quint32 estado);
    void desatTransistor(int idx);
    void append2Log(QByteArray, QByteArray);
public slots:
    void stopReset();
    void start();
    void start2Control();
    void start2ByPass();
    void runToILeg(float I_LEG_set);
    void runUpToPwmVal(float pwmVal_p, bool modoSeguro);
    void runUpToPwmVal(float pwmVal_p);
    void runUpToPwmVal();
    void controlEvent(t_analog_val * v_analog, int ch);
    void logBoost(int mppt_idx);
};


class dcIn_ctrl : public QObject
{
    Q_OBJECT
public:
    explicit dcIn_ctrl(QObject *parent = 0, quint32 pr_base_addr_fault = 0, QByteArray modo_pr = QByteArray());
    void setAnalogInfo(t_analog_val * analog_val_p);

    volatile quint32 * mem_point_fault;
    quint32 memoria_fault;
    quint32 base_addr_fault;

    t_analog_val * analog_val;

    BOOST * boost1;
    BOOST * boost2;

private:
    quint32 faults_shadow;
    quint32 faults_shadow23;
    QByteArray modo;

signals:
    void append2Log(QByteArray, QByteArray);
public slots:
    void newAdc();
    void setFault1();
    void setFault2();
    void resetFault1();
    void resetFault2();

    void onPoweOff();

    void logAll();
    void logHub(QByteArray Head, QByteArray linea);
};

#endif // DCIN_CTRL_H

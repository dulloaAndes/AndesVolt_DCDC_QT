#ifndef BMS_CTRL_H
#define BMS_CTRL_H

#include <QObject>
#include <QList>
#include <QTimer>
#include "lcd_menu.h"
#include "lcd_enc.h"

//#define SIN_BALANCE

//#define TEST_PIN_CUETE_BALANCE
//#define PICHICATA_MEULIN

//#define ESTADO_CARGA_COEF (1.123) //Baterias Enel y Ranquil
#define ESTADO_CARGA_COEF (1.04)  //IKPP

/*
#define  CELL_COUNT_MAX         (12)
#define  CELL_COUNT_CURRENT		(8)

#define MAX_BMS_COUNT       (8)
#define CELDAS_POR_BMS          CELL_COUNT_CURRENT
#define CELDAS_TOTALES			(CELDAS_POR_BMS*bms_count)
#define MAX_CELDAS_TOTALES			(CELDAS_POR_BMS*MAX_BMS_COUNT)
#define BMS_COUNT               (bms_count)
*/

//#define MAX_DISCHR_CELL_COUNT	(7) //cantidad maxima de celdas a descargar

//Actualizado el 2022-03-07 en meulin.
#define MAX_DISCHR_CELL_COUNT	(30) //cantidad maxima de celdas a descargar

#define CELL_V1_NMC_C							(4.2)
#define CELL_C1_NMC_C							(100.0)
#define CELL_V2_NMC_C							(3.95)
#define CELL_C2_NMC_C							(80.0)
#define CELL_V3_NMC_C							(3.8)
#define CELL_C3_NMC_C							(65.0)
#define CELL_V4_NMC_C							(3.35)
#define CELL_C4_NMC_C							(5.0)
#define CELL_V5_NMC_C							(3.1)
#define CELL_C5_NMC_C							(1.0)
#define CELL_V6_NMC_C							(3.0)
#define CELL_C6_NMC_C							(0.0)

#define CELL_V1_NMC_D							(4.2)
#define CELL_C1_NMC_D							(100.0)
#define CELL_V2_NMC_D							(3.95)
#define CELL_C2_NMC_D							(80.0)
#define CELL_V3_NMC_D							(3.8)
#define CELL_C3_NMC_D							(65.0)
#define CELL_V4_NMC_D							(3.35)
#define CELL_C4_NMC_D							(5.0)
#define CELL_V5_NMC_D							(3.1)
#define CELL_C5_NMC_D							(1.0)
#define CELL_V6_NMC_D							(3.0)
#define CELL_C6_NMC_D							(1.0)
#define CELL_V7_NMC_D							(2.9)
#define CELL_C7_NMC_D							(0.0)

#define CELL_V1_NMC_M							(4.2)
#define CELL_C1_NMC_M							(100.0)
#define CELL_V2_NMC_M							(3.95)
#define CELL_C2_NMC_M							(80.0)
#define CELL_V3_NMC_M							(3.8)
#define CELL_C3_NMC_M							(65.0)
#define CELL_V4_NMC_M							(3.35)
#define CELL_C4_NMC_M							(5.0)
#define CELL_V5_NMC_M							(3.1)
#define CELL_C5_NMC_M							(1.0)
#define CELL_V6_NMC_M							(3.0)
#define CELL_C6_NMC_M							(1.0)
#define CELL_V7_NMC_M							(2.9)
#define CELL_C7_NMC_M							(0.0)
#define CELL_V8_NMC_M							(2.9)
#define CELL_C8_NMC_M							(0.0)


#define MIN_VOLT_POR_CELL_NMC               (3.0)
#define MAX_VOLT_POR_CELL_NMC               (4.1)
#define ABS_MIN_VOLT_POR_CELL_NMC           (2.9)
#define ABS_MAX_VOLT_POR_CELL_NMC           (4.3)
#define MAX_CELL_VDIFF_NMC                  (0.020) //20 mV
#define IMPOSIBLE_MAX_VOLT_POR_CELL_NMC     (5.0)

#define MAX_CELL_V_2CHR_NMC                 (MAX_VOLT_POR_CELL_NMC)
#define MAX_CELL_V_2FULLPW_NMC              (MAX_VOLT_POR_CELL_NMC-0.05)
#define VCELL_FIN_CARGA_NMC                 (MAX_VOLT_POR_CELL_NMC-0.005)
#define MIN_VCEL_DISCHR_NMC                 (MIN_VOLT_POR_CELL_NMC+0.1)
#define DELTA_VCELL_V2I_NMC                 (0.02) //0.02V
#define PESO_INTEG_CURR_NMC                 (0.97)


#define CELL_V1_LIFE_C						(3.53)
#define CELL_C1_LIFE_C						(100.0)
#define CELL_V2_LIFE_C						(3.414)
#define CELL_C2_LIFE_C						(95.0)
#define CELL_V3_LIFE_C						(3.349)
#define CELL_C3_LIFE_C						(32.0)
#define CELL_V4_LIFE_C						(3.276)
#define CELL_C4_LIFE_C						(17.0)
#define CELL_V5_LIFE_C						(3.12)
#define CELL_C5_LIFE_C						(13.0)
#define CELL_V6_LIFE_C						(3.0)
#define CELL_C6_LIFE_C						(0.0)

#define CELL_V1_LIFE_D						(3.3)
#define CELL_C1_LIFE_D						(100.0)
#define CELL_V2_LIFE_D						(3.288)
#define CELL_C2_LIFE_D						(74.0)
#define CELL_V3_LIFE_D						(3.263)
#define CELL_C3_LIFE_D						(64.0)
#define CELL_V4_LIFE_D						(3.231)
#define CELL_C4_LIFE_D						(30.0)
#define CELL_V5_LIFE_D						(3.167)
#define CELL_C5_LIFE_D						(13.0)
#define CELL_V6_LIFE_D						(3.148)
#define CELL_C6_LIFE_D						(7.0)
#define CELL_V7_LIFE_D						(2.8)
#define CELL_C7_LIFE_D						(0.0)

#define CELL_V1_LIFE_M						(3.38)
#define CELL_C1_LIFE_M						(100.0)
#define CELL_V2_LIFE_M						(3.36)
#define CELL_C2_LIFE_M						(96.0)
#define CELL_V3_LIFE_M						(3.31)
#define CELL_C3_LIFE_M						(58.0)
#define CELL_V4_LIFE_M						(3.29)
#define CELL_C4_LIFE_M						(31.0)
#define CELL_V5_LIFE_M						(3.167)
#define CELL_C5_LIFE_M						(16.0)
#define CELL_V6_LIFE_M						(3.143)
#define CELL_C6_LIFE_M						(13.0)
#define CELL_V7_LIFE_M						(3.111)
#define CELL_C7_LIFE_M						(5.0)
#define CELL_V8_LIFE_M						(3.0)
#define CELL_C8_LIFE_M						(0.0)



#define MIN_VOLT_POR_CELL_LIFE              (2.4)
#define MAX_VOLT_POR_CELL_LIFE              (3.60)
#define ABS_MIN_VOLT_POR_CELL_LIFE          (2.2)
#define ABS_MAX_VOLT_POR_CELL_LIFE          (3.70)
//#define MAX_CELL_VDIFF_LIFE                 (0.020) //20 mV
#define MAX_CELL_VDIFF_LIFE                 (0.010) //10 mV 2022-03-17 Caguach
#define IMPOSIBLE_MAX_VOLT_POR_CELL_LIFE    (4.5)

#define MAX_CELL_V_2CHR_LIFE                 (MAX_VOLT_POR_CELL_LIFE)
#define MAX_CELL_V_2FULLPW_LIFE              (MAX_VOLT_POR_CELL_LIFE-0.05)
#define VCELL_FIN_CARGA_LIFE                 (MAX_VOLT_POR_CELL_LIFE-0.005)
#define MIN_VCEL_DISCHR_LIFE                 (MIN_VOLT_POR_CELL_LIFE+0.1)
//#define DELTA_VCELL_V2I_LIFE                 (0.02) //0.02V
#define DELTA_VCELL_V2I_LIFE                 (0.01) //0.01V 2022-03-17 Caguach
#define PESO_INTEG_CURR_LIFE                 (0.97)

#define RUTA_SETTING_BMS            (QString("BMS/"))


/*
#define MIN_VOLT_POR_CELL_F		(((float)MIN_VOLT_POR_CELL)/10000.0)
#define MAX_VOLT_POR_CELL_F		(((float)MAX_VOLT_POR_CELL)/10000.0)
#define CELDAS_TOTALES_F		((float)CELDAS_TOTALES)
#define MIN_BAT_VOLT_F			(MIN_VOLT_POR_CELL_F*CELDAS_TOTALES_F)
#define MAX_BAT_VOLT_F			(MAX_VOLT_POR_CELL_F*CELDAS_TOTALES_F)

#define ABS_MIN_VOLT_POR_CELL_F		(((float)ABS_MIN_VOLT_POR_CELL)/10000.0)
#define ABS_MAX_VOLT_POR_CELL_F		(((float)ABS_MAX_VOLT_POR_CELL)/10000.0)
#define ABS_MIN_BAT_VOLT_F			(ABS_MIN_VOLT_POR_CELL_F*CELDAS_TOTALES_F)
#define ABS_MAX_BAT_VOLT_F			(ABS_MAX_VOLT_POR_CELL_F*CELDAS_TOTALES_F)
*/

/*
#define INTEG_CTRL(b)   (*(mem_point_integ+0+5*b))
#define INTEG_INIT(b)   (*(mem_point_integ+1+5*b))
#define INTEG_I1VA(b)   (*(mem_point_integ+2+5*b))
#define INTEG_I2VA(b)   (*(mem_point_integ+3+5*b))
#define INTEG_ACCU(b)   (*(mem_point_integ+4+5*b))
*/
#define INTEG_CTRL      (*(mem_point_integ+0))
#define INTEG_INIT      (*(mem_point_integ+1))
#define INTEG_I1VA      (*(mem_point_integ+2))
#define INTEG_I2VA      (*(mem_point_integ+3))
#define INTEG_ACCU      (*(mem_point_integ+4))


#define ISOSPI_DATA_DW(b)   (*(mem_point_spi+b))
#define ISOSPI_CONF         (*(mem_point_spi+60))
#define ISOSPI_CTRL         (*(mem_point_spi+61))
#define ISOSPI_STAT         (*(mem_point_spi+62))


#define ISOSPI_CONF_DIV_8M      (0x00000200)
#define ISOSPI_CONF_DIV_4M      (0x00000300)
#define ISOSPI_CONF_DIV_2M      (0x00000400)
#define ISOSPI_CONF_DIV_1M      (0x00000500)
#define ISOSPI_CONF_DIV_488K    (0x00000600)
#define ISOSPI_CONF_DIV_244K    (0x00000700)
#define ISOSPI_CONF_DIV_122K    (0x00000800)
#define ISOSPI_CONF_DIV_61K     (0x00000900)
#define ISOSPI_CONF_DIV_30K     (0x00000A00)
#define ISOSPI_CONF_DIV_15K     (0x00000B00)
#define ISOSPI_CONF_BYTES(b)    (0x000000FF & b)
#define ISOSPI_CONF_SCS0        (0x00010000)
#define ISOSPI_CONF_SCS1        (0x00100000)
#define ISOSPI_CONF_CAPTURE(b)  ((0x0000000F & b) << 24)

#define CURRENT_SPI_BAUD        ISOSPI_CONF_DIV_488K
#define CURRENT_CAPTURE_POINT   (1)

#define ISOSPI_CTRL_RUN         (0x00000001)
#define ISOSPI_CTRL_CE          (0x00000010)
#define ISOSPI_CTRL_SCLR        (0x00000100)

#define ISOSPI_STAT_DONE        (0x00000001 & ISOSPI_STAT)
#define ISOSPI_STAT_ESTADO      ((ISOSPI_STAT >> 16)&(0x00003FFF))


#define MAX_TEMP_PER_CELL           (55.0)

#define MAX_CELL_STATES             (5)
typedef enum {cc_normal=0,cc_descargada=1,cc_cargada=2,cc_faultOver=3,cc_faultUnder=4} t_cell_states;

class BATERIA;
class BMS;


class MENU_GENERAL_BAT : public LCD_MENU
{
    Q_OBJECT
public:
    explicit MENU_GENERAL_BAT(QObject *parent = 0,BATERIA * bateria_pr=NULL);
    virtual void render();

protected:    
    BATERIA * bateria;

signals:


public slots:
    virtual void onNewEnc(int delta){}
    virtual void onNewSW(){}

};

class MENU_GENERAL_BMS : public LCD_MENU
{
    Q_OBJECT
public:
    explicit MENU_GENERAL_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

protected:
    BMS * bms;

signals:


public slots:
    virtual void onNewEnc(int delta){}
    virtual void onNewSW(){}

};




class MENU_VCELL_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_VCELL_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

};

class MENU_VCELL2_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_VCELL2_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

};

class MENU_TCELL_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_TCELL_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

};

class MENU_TCELL2_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_TCELL2_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

};

class MENU_BALSTATE_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_BALSTATE_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

};

class MENU_BALSTATE2_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_BALSTATE2_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();

};


class MENU_SETCONF1_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_SETCONF1_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();
private:
    int currentState;
    int currentMBal;
    int setStat;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};

class MENU_SETMANBAL_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_SETMANBAL_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();
private:
    int setStat;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};

class MENU_SETMANBAL2_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_SETMANBAL2_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();
private:
    int setStat;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};


class MENU_SETSERIALSW_BMS : public MENU_GENERAL_BMS
{
    Q_OBJECT
public:
    explicit MENU_SETSERIALSW_BMS(QObject *parent = 0,BMS * bms_pr=NULL);
    virtual void render();
private:
    int setStat;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};




class BMS : public QObject
{
    Q_OBJECT
public:
    explicit BMS(QObject *parent = 0,QByteArray confWord_pr=QByteArray(),BATERIA * bateria_pr=NULL,int localIdx_pr=0);
    void updateValores();
    void setRawVolt(int cell, quint16 valor);
    void getConfData(quint8 * data);
    qint16 getScore(){return pec_volt_score;}
    void incScore();
    void decScore();
    void setRawTemp(quint16 val){TempRawCell[TermistorSet] = val;}
    void setRawRef(quint16 val);
    float getEOC(){return estado_caraga_bat;}
    float getVAve(){return AveCell;}
    float getMax(){return MaxCell;}
    float getMin(){return MinCell;}
    int getCellCount(){return cellCount;}
    int getCellCountEff();
    float getVoltCell(int idx){if(idx < VoltCell.count()) return VoltCell[idx]; return AveCell;}
    bool getExistCell(int idx){if(idx < existCell.count()) return existCell[idx]; return false;}
    uint16_t getBalanceManual(){return balance_manual;}
    void setBalanceManual(uint16_t val){balance_manual = val;}
    quint16 getDisChrStat() {return DisChrStat;}
    void setDisChrStat(quint16 val) {DisChrStat = val;}
    quint16 getDisChrSet(){return DisChrSet;}
    uint16_t getBalance(){return balance;}
    void setBalance(uint16_t val){balance = val;}
    float getVTotal(){return Vtotal;}
    float getVTotalEff(){return Vtotal_effectivo;}
    float getTemp(int idx){if(idx < TempCell.count()) return TempCell[idx]; return -10.0;}
    void updateMenus();
    void nextTermistor();
    t_cell_states getEstadoCeldas(){return estadoCeldas;}
    void setIBat(float val){IBat = val;}
    bool getSerialSwEn(){return serialSwStatus;}
    QByteArray printStatus();

    QList<MENU_GENERAL_BMS *> *  menu_list;

    MENU_GENERAL_BMS * setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo,int bms_idx);

    MENU_GENERAL_BMS * menu_general_bms;
    MENU_VCELL_BMS * menu_vcell_bms;
    MENU_VCELL2_BMS * menu_vcell2_bms;
    MENU_TCELL_BMS * menu_tcell_bms;
    MENU_TCELL2_BMS * menu_tcell2_bms;
    MENU_BALSTATE_BMS * menu_balstate_bms;
    MENU_BALSTATE2_BMS * menu_balstate2_bms;
    MENU_SETCONF1_BMS * menu_setconf1_bms;
    MENU_SETMANBAL_BMS * menu_setmanbal_bms;
    MENU_SETMANBAL2_BMS * menu_setmanbal2_bms;
    MENU_SETSERIALSW_BMS * menu_setserialsw_bms;



private:
    QByteArray confWord;
    BATERIA * bateria;
    QByteArray quimica;
    QList<quint16> VoltRawCell;
    QList<quint16> TempRawCell;
    QList<float> TempCell;
    QList<float> VoltCell;
    QList<bool> existCell;
    QList<bool> inlineCell;

    int cellCount;

    int localIdx;

    quint16 TermistorSet;

    quint16 DisChrStat;
    quint16 DisChrSet;
    quint16 OvrVoltStat;
    quint16 OvrVoltSet;
    quint16 UnderVoltStat;
    quint16 UnderVoltSet;

    quint16 raw_VREF;
    qint16 pec_volt_score;

    uint16_t balance;
    uint16_t balance_manual;
    t_cell_states estadoCeldas;

    float estado_caraga_bat;

    float Vref;

    float MaxCell;
    float MinCell;
    float AveCell;
    float Vtotal;
    float Vtotal_effectivo;
    float IBat;

    t_cell_states cell_checkState(void);
    void cell_calcTemp();
    qint8 tablaTempMayor1(int RtdivR0cuad_x10);
    qint8 tablaTempMenor1(int RtdivR0x200);

    float cell_estadoCarga();
    float cell_estadoCarga_D();
    float cell_estadoCarga_C();
    float cell_estadoCarga_M();

    void appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_BMS * menu, QString nombre);

    int alarmFiltCount[MAX_CELL_STATES];

    quint8 serialSwStatus;

    bool puedeCerraCto;

signals:
    void overTemp();
    void overVolt();
    void underVolt();
    void bmsDescargado();
    void bmsCargado();
    void append2Log(QByteArray, QByteArray);
public slots:
    void logBms(int bms_idx, QByteArray modo);
    void setSerialSwEn(bool val);
};


class BATERIA : public QObject
{
    Q_OBJECT
public:
    explicit BATERIA(QObject *parent = 0,volatile quint32 * mem_point_integ_offset = NULL,QByteArray confWord_pr=QByteArray(),QString ruta_curr_integ_pr = QString());
    void appendBms(BMS *bms);
    QByteArray getQuimica(){return quimica;}
    int getBmsCount(){return bmss.count();}
    BMS * getBms(int idx){return bmss.at(idx);}
    float getIbat(){return Ibat;}
    float getVBat(){return VBat;}
    float getMaxCell(){return MaxCell;}
    float getMinCell(){return MinCell;}
    float getAveCell(){return AveCell;}
    void updateValores();
    float getEstadoCarga(){return estado_caraga_bat;}
    void updateMenus();
    t_cell_states getEstadoBat();
    quint32 getIntegVal(){return integVal;}
    QByteArray printStatus();

    QList<LCD_MENU *> * menu_list;

    MENU_GENERAL_BAT * setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo,int bms_idx);

    MENU_GENERAL_BAT * menu_general_bat;

    void setIbat(float val);

private:
    t_cell_states estado;
    int unidadesPorCelda;
    float capacidadPorUnidad;
    QByteArray confWord;
    QByteArray quimica;
    QList<BMS *> bmss;
    volatile quint32 * mem_point_integ;
    float Ibat;
    float VBat;
    float estado_caraga_bat;
    quint32 integVal;
    QString ruta_curr_integ;
    quint32 max_curr_integ;
    quint32 real_max_curr_integ;
    quint32 real_min_curr_integ;
    quint32 secure_bat_delta;

    float MaxCell;
    float MinCell;
    float AveCell;

    void eoc_preProcess();
    void cell_balance();
    void cell_balance_stop(void);

    void on_timeoutRest(void);
    bool integ_eoc_en;
    QTimer *timer_rest;

    quint32 restCount;

    quint32 contadorUpdateAve;
    float globalAve;
    float globalMinimo;

signals:
    void overTemp();
    void overVolt();
    void underVolt();
    void batDescargada();
    void batCargada();
    void append2Log(QByteArray, QByteArray);
public slots:
    void setCurrInteg(quint32 valor);
    void setCurrIntegToMax();
    void setCurrIntegToMin();
    void saveCurrInteg();
    void enableIntegOEC(){integ_eoc_en = true;}
    void logBat(int bat_idx,QByteArray modo);
    void overTempHub(){emit overTemp();}
    void overVoltHub(){emit overVolt();}
    void underVoltHub(){emit underVolt();}
    void batDescargadoHub();
    void batCargadaHub();
    void setSerialSwEn(bool val);
    void setSerialSwPecarga(int bms_resistencia);
    void newGlobalAve(float promedio, float minimo);
};





#define BMS_AWAKE_CODE          (0x00000000)
#define BMS_CONF_CODE           (0x00013D6E)
#define BMS_CONVERT_CODE        (0x0370AF42)
#define BMS_READ_V1_3_CODE      (0x000407C2)
#define BMS_READ_V4_6_CODE      (0x00069A94)
#define BMS_READ_V7_9_CODE      (0x00085E52)
#define BMS_READ_V10_12_CODE    (0x000AC304)
#define BMS_CONVERT_AUX_CODE    (0x05600000)
#define BMS_READ_AUX_B_CODE     (0x000E0000)

#define  MIN_VOLT_SCORE		(-1000)
#define  MAX_VOLT_SCORE		(1000)

//#define CORRECION_INTEGRADOR        (0.77) //ni idea por que no integra correctamente
#define ROUND_TRIP_BAT      (0.98)

class bms_ctrl : public QObject
{
    Q_OBJECT
public:
    explicit bms_ctrl(QObject *parent = 0,QByteArray modo_pr=QByteArray(),quint32 pr_base_addr_spi = 0,quint32 pr_base_addr_integ = 0,QList<QByteArray> config = QList<QByteArray>());

    QList<BMS *> bmss;
    QList<BATERIA *> baterias;

    volatile quint32 * mem_point_integ;
    quint32 memoria_integ;
    quint32 base_addr_integ;

    volatile quint32 * mem_point_spi;
    quint32 memoria_spi;
    quint32 base_addr_spi;

    MENU_GENERAL_BAT * setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo,int bat_idx);

    bool cell_checkBadChain(void);

    int getBatCount(){return baterias.count();}
    BATERIA * getBat(int idx){return baterias.at(idx);}
    int getTotBmsCount(){return bmss.count();}

    float getEstadoCarga(int bat_idx);
    t_cell_states getEstadoBat(int bat_idx);

    void setCurrInteg(int bat_idx,quint32 valor);

private:
    quint8 data_in[256];
    quint8 data_out[256];

    qint16 pec15Table[256];
    qint16 CRC15_POLY;

    quint32 last_send_code;

    void sendData(quint8 * datos, int count);
    void getData(quint8 * datos, int count);
    void cell_bmsChainWake(void);
    void isoSPI_init_PEC15_Table(void);
    quint16 isoSPI_pec15 (quint8 *data , int len);
    void cell_make_conf_data(quint8 * data, BMS *bms);
    void cell_bmsConf(void);
    void cell_bmsConvert(void);
    void cell_getVolt(quint8 * data, BMS *bms, quint16 grupo);
    void cell_bmsReadV_1_3(void);
    void cell_bmsGetV_1_3(void);
    void cell_bmsReadV_4_6(void);
    void cell_bmsGetV_4_6(void);
    void cell_bmsReadV_7_9(void);
    void cell_bmsGetV_7_9(void);
    void cell_bmsReadV_10_12(void);
    void cell_bmsGetV_10_12(void);
    void cell_bmsConvertAux(void);
    void cell_getVoltAuxB(quint8 * data, BMS *bms);
    void cell_bmsReadV_AuxB(void);
    void cell_bmsGetV_AuxB(void);

    void cell_isoSpiTest(void);

    bool integ_eoc_en;

    QTimer *timer;
    QByteArray modo;

signals:
    void append2Log(QByteArray, QByteArray);

public slots:
    void logHub(QByteArray Head, QByteArray linea);
    void on_timeout(void);

    void newCorrientes(float Ibat1);
    void enableIntegOEC();
    void logAll();
    void setSerialSwEn(bool val);

};

#endif // BMS_CTRL_H

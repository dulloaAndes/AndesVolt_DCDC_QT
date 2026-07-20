#ifndef CONTROLMAQUINA_H
#define CONTROLMAQUINA_H

#include <QObject>
#include <QTimer>
#include <QByteArray>
#include <QList>
#include <QTcpServer>
#include <QTcpSocket>
#include "lcd_enc.h"
#include "lcd_menu.h"
#include "otros_io.h"
#include "bms_ctrl.h"
#include "dcin_ctrl.h"
#include "analog.h"

typedef enum {cs_none=0,cs_init=1,cs_wait1=2,cs_wait2=3,cs_wait3=4,cs_apagando=5,cs_conectada=6,cs_initStop=7,cs_waitDown=8} t_Ctrl_state;

#define MAX_ERROR_COUNT     (32)
#define ACTUAL_ERROR_COUNT  (26)
typedef enum {ce_none=0,ce_overCellTemp=1,ce_overCellChar=2,ce_overCellDisChr=3,ce_hardwareF1D1=4,ce_hardwareF2D1=5,
             ce_hardwareS1=6,ce_hardwareDH1=7,ce_hardwareDL1=8,ce_hardwareF1D2=9,ce_hardwareF2D2=10,ce_hardwareS2=11,
             ce_hardwareDH2=12,ce_hardwareDL2=13,ce_panicEloTempL1=14,ce_overEloTempL1=15,ce_overEloTempL2=16,
             ce_panicAmbTemp=17,ce_batOffLine=18,ce_overChar=19,ce_overDisChr=20,ce_toWait1=21,ce_toWait2=22,ce_toWait3=23,
             ce_panicEloTempL2=24,ce_waitDown=25} t_Ctrl_error;


typedef struct{
    bool activo;
    int estado_when_error;
    int time_out_2_clean;
} t_error;


/*
////////////////////////////////////////////////////////////////
/// ESTAS SON DEFINICIONES NUEVAS DE CARRO
////////////////////////////////////////////////////////////////
#ifdef CARGA_FORZADA_BAT_FULL
    #define SINGLE_BAT_ILEG_SET         (3.5)
#else
    #define SINGLE_BAT_ILEG_SET         (7.5)
#endif

#define DUAL_BAT_ILEG_SET           (2.0*SINGLE_BAT_ILEG_SET)

#define SINGLE_BAT_ILEG_MIN_SET     (2.0)
#define DUAL_BAT_ILEG_MIN_SET      (2.0*SINGLE_BAT_ILEG_MIN_SET)
#define SINGLE_BAT_ILEG_SLOWDOWN    (1.00)
#define DUAL_BAT_ILEG_SLOWDOWN      (2.0*SINGLE_BAT_ILEG_SLOWDOWN)

#define MAX_MPPT_RETRIES            (3)
#define MIN_POWER_2_SANO            (100.0)

//2021-07-26: Modificacion de valores para control de temperatura
//#define MAX_TEMP_Q_LOAD             (50.0)
//#define MAX_TEMP_Q_DC               (50.0)
#define MAX_TEMP_Q_LOAD             (55.0)
#define MAX_TEMP_Q_DC               (55.0)
#define MAX_TEMP_CTRL_BRD           (70.0)

//2021-07-26: Modificacion de valores para control de temperatura
//#define NOTHOT_TEMP_Q_LOAD          (40.0)
//#define NOTHOT_TEMP_Q_DC            (40.0)
#define NOTHOT_TEMP_Q_LOAD          (50.0)
#define NOTHOT_TEMP_Q_DC            (50.0)
#define PANIC_TEMP_Q_LOAD           (80.0)
#define PANIC_TEMP_Q_DC             (80.0)

#define TIMEOUT_CHR_COUNT_MAX       (50*10)//10segundos
#define MAX_BMS_OFFLINE_COUNT       (50)

#define DELAY_TO_EVAL_META          (100)

#define FAN_ON_TEMP                 (50.0)
#define FAN_OFF_TEMP                (40.0)

*/


#define MAX_DIFF_VBUS_VBAT_2_INIT       (10.0)
#define MAX_DIFF_VBUS_VBAT_2_FINAL      (20.0)
// Modulo BMS (1-based) que tiene resistencia de precarga en paralelo a su
// switch serie. Queda abierto durante la precarga; los demas modulos cierran
// y la corriente carga el bus a traves de esa R. El valor en uso se carga
// desde /home/root/dcdcConf.ini (clave DCDC_PARAM/NoBat2PreCarga) y si falta o
// es invalido se escribe/usa este default.
#define default_NoBat2PreCarga          (5)

#define TO_WAITDOWN_VAL                 (1200000) //20 minutos
#define TO_WAIT1_VAL                    (1200000) //20 minutos
#define TO_WAIT2_VAL                    (600000) //10 minuto
#define TO_WAIT3_VAL                    (600000) //10 minuto

#define TIME_4_MSJ                      (100) //2 segundos app

#define TIME_OUT_TCP_DISCONECT          (600000) //10min

#define PANIC_TEMP_LEG1                 (80.0)
#define PANIC_TEMP_LEG2                 (80.0)
#define PANIC_TEMP_CTRL_BRD             (80.0)
#define MAX_TEMP_LEG1                   (70.0)
#define MAX_TEMP_LEG2                   (70.0)
#define TEMP_ON_FAN2                    (50.0)
#define TEMP_OFF_FAN2                   (40.0)
#define TEMP_ON_FAN3                    (55.0)
#define TEMP_OFF_FAN3                   (45.0)
#define TEMP_ON_FAN1                    (60.0)
#define TEMP_OFF_FAN1                   (50.0)

#define TIME_OUT_ERROR_SEG(x)           (x*50)
#define TIME_OUT_ERROR_mSEG(x)          (x/20)
#define TIME_OUT_ERROR_DISABLE          (-1)

#define MAX_BMS_OFFLINE_COUNT       (50)

#define BMS_OFLINE_MJS_COUNT        (50*5)

class ControlMaquina;


class MENU_GENERAL_CTRL : public LCD_MENU
{
    Q_OBJECT
public:
    explicit MENU_GENERAL_CTRL(QObject *parent = 0,ControlMaquina * ctrl_pr=NULL);
    virtual void render();

protected:
    QByteArray printErrores();
    ControlMaquina * ctrl;
signals:

public slots:
    virtual void onNewEnc(int delta){}
    virtual void onNewSW(){}
};


class MENU_TEMP_CTRL : public MENU_GENERAL_CTRL
{
    Q_OBJECT
public:
    explicit MENU_TEMP_CTRL(QObject *parent = 0,ControlMaquina * ctrl_pr = NULL);
    virtual void render();
};


class MENU_CALIB_CTRL : public MENU_GENERAL_CTRL
{
    Q_OBJECT
public:
    explicit MENU_CALIB_CTRL(QObject *parent = 0,ControlMaquina * ctrl_pr=NULL);
    virtual void render();
private:
    int calibStat;
    int setStat;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};




class MENU_COMANDO_CTRL : public MENU_GENERAL_CTRL
{
    Q_OBJECT
public:
    explicit MENU_COMANDO_CTRL(QObject *parent = 0,ControlMaquina * ctrl_pr=NULL);
    virtual void render();
private:
    int Chr_Mode;
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};





class ControlMaquina : public QObject
{
    Q_OBJECT
public:
    explicit ControlMaquina(QObject *parent = 0, QByteArray modo_p = "debug", Analog * analog_p=NULL, dcIn_ctrl * dcIn_pr=NULL, bms_ctrl * batBmsCtrl_pr=NULL);

    t_analog_val * analog_val;
    BOOST * mppt1;
    BOOST * mppt2;
    BATERIA * bat1;
    Analog * analog;

    QTimer * timer_out;
    QTimer * timer_off;
    QTimer * timer_save;
    QTimer * timer_out_tcp;

    dcIn_ctrl * dcIn;
    bms_ctrl * batBmsCtrl;

    int getEstado() {return estado;}

    void saveConfig();
    void loadConfig();

    void setCalib_int(bool calib){emit setCalib(calib);}
    void saveCalib_int(){emit saveCalib();}


    QList<MENU_GENERAL_CTRL *> *  menu_list;
    void appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_CTRL * menu, QString nombre);
    MENU_GENERAL_CTRL * setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo);

    MENU_GENERAL_CTRL * menu_general_ctrl;
    MENU_TEMP_CTRL * menu_temp_ctrl;
    MENU_CALIB_CTRL * menu_calib_ctrl;
    MENU_COMANDO_CTRL * menu_comando_ctrl;

    QByteArray printStatus();
    t_error issued_error[MAX_ERROR_COUNT];
    float TEMP_LEG1;
    float TEMP_LEG2;
    float TEMP_CTR_BRD;

protected:

    QByteArray modo;

    // Parametros cargados desde /home/root/dcdcConf.ini (patron controlConf.ini)
    int NoBat2PreCarga;

    int estado;
    int estado_preError;
    int error_code;
    bool powerOff_issued;
    //bool dryBat_issued;
    bool powerOffPanic_issued;
    QByteArray statErrorMsjs[MAX_ERROR_COUNT+1];

    bool panic_temp_issued;

    int msjActual;
    int msjTime;
    bool suenaAlarma;


    bool fan1_on;
    bool fan2_on;
    bool fan3_on;

    QTcpServer * server;
    QTcpSocket * sock;
    bool conectado;

    void checkEloTemps();
    void checkErrores();
    void setError(int ecode, QByteArray mensaje, int timeOut);
    void clearError(int ecode);
    void onErrortimeOut(int ecode);
    void onError(int ecode);
    bool checkSimilar(float valor1, float valor2, float maxdiff);
    void updateStateMsj();

    void sendError(QByteArray msj);
    void sendErrorCode(int ecode,QByteArray msj);
    void sendMensaje(QByteArray header,QByteArray msj);
    void sendCtrlStatus();
    void sendBatStatus();
    void sendFullBatStatus();
    void sendMppt1Status();
    void sendMppt2Status();
signals:
    void append2Log(QByteArray, QByteArray);

    void setLED(int t_on100, float T);
    void setBuzzer(QByteArray formato, quint32 freq);
    void setFan(int idx,bool val);
    void setDrvFteEn(bool val);

    void powerOff();
    void setNewEstado(QString valor);

    void setCurrIntegToMax();
    void setCurrIntegToMin();
    void saveCurrInteg();

    void setCalib(bool calib);
    void saveCalib();

    void resetWatchDog();
    void stopWatchDog();
public slots:
//    void panicOff();
    virtual void start();
    void stop_all();
    virtual void on_main_timer();
    virtual void on_timeout();
    virtual void on_timeout_tcp();
    virtual void on_timeoFF();
    virtual void on_power_off();
    void on_timer_save();
    virtual void on_update_hmi();

    void bat1OverTemp();
    void bat1OverVolt();
    void bat1UnderVolt();
    void bat1Descargado();
    void bat1Cargada();


    void mppt1FaultIssued(quint32 estado);
    void mppt2FaultIssued(quint32 estado);

    void mppt1DesatTransistor(int idx);
    void mppt2DesatTransistor(int idx);

    void logCtrl();
    void logAll();

    void on_connect();
    void on_disconect();
    void onSockError(QAbstractSocket::SocketError socketError);
    void on_readyReadSock();

    void setTime(QByteArray msj);
};




#endif // CONTROLMAQUINA_H

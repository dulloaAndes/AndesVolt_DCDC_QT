#ifndef OTROS_IO_H
#define OTROS_IO_H

#include <QObject>
#include <QTimer>
#include <QList>
#include "lcd_menu.h"
#include "lcd_enc.h"

#define IOS_BUZZER      (*(mem_point+0))
#define IOS_LED         (*(mem_point+1))
#define IOS_RGB_LED     (*(mem_point+2))
#define IOS_DRV_FTE_EN  (*(mem_point+3))
#define IOS_FAN         (*(mem_point+4))
#define IOS_STATS       (*(mem_point+5))

#define IOS_STAT_PWnINT  (0x00000001)
#define IOS_STATS_ENT1      (0x00000002)
#define IOS_STATS_ENT2      (0x00000004)

#define IOS_485TX_EN   (*(mem_point+9))
#define IOS_DEBUG      (*(mem_point+10))
#define IOS_KILL_TO    (*(mem_point+14))

#define IOS_DBG_0      (0x00000001)
#define IOS_DBG_1      (0x00000002)
#define IOS_DBG_2      (0x00000004)
#define IOS_DBG_3      (0x00000008)

#define IOS_FAN_1       (0x00000001)
#define IOS_FAN_2       (0x00000010)
#define IOS_FAN_3       (0x00000100)


class OTROS_IO;


class MENU_GENERAL_IO : public LCD_MENU
{
    Q_OBJECT
public:
    explicit MENU_GENERAL_IO(QObject *parent = 0,OTROS_IO * otros_io_pr=NULL);
    virtual void render();

protected:
    OTROS_IO * otros_io;

signals:


public slots:
    virtual void onNewEnc(int delta){}
    virtual void onNewSW(){}

};


class MENU_SETDBG_IO : public MENU_GENERAL_IO
{
    Q_OBJECT
public:
    explicit MENU_SETDBG_IO(QObject *parent = 0,OTROS_IO * otros_io_pr=NULL);
    virtual void render();
private:
    int setStat;
    bool getStatus(int idx);
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};


class MENU_SETDRVEN_IO : public MENU_GENERAL_IO
{
    Q_OBJECT
public:
    explicit MENU_SETDRVEN_IO(QObject *parent = 0,OTROS_IO * otros_io_pr=NULL);
    virtual void render();
private:
    int setStat;
    bool getStatus();
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};


class MENU_SETFAN_IO : public MENU_GENERAL_IO
{
    Q_OBJECT
public:
    explicit MENU_SETFAN_IO(QObject *parent = 0,OTROS_IO * otros_io_pr=NULL);
    virtual void render();
private:
    int setStat;
    bool getFanStatus(int idx);
public slots:
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};


class MENU_GETENT_IO : public MENU_GENERAL_IO
{
    Q_OBJECT
public:
    explicit MENU_GETENT_IO(QObject *parent = 0,OTROS_IO * otros_io_pr=NULL);
    virtual void render();
private:
    bool getEntStatus(int idx);
};




class OTROS_IO : public QObject
{
    Q_OBJECT
public:
    explicit OTROS_IO(QObject *parent = 0,quint32 pr_base_addr = 0);

    void set4852Tx(bool val);
    void set4852TxAuto(float cpuFreq, quint16 baud);

    quint32 getFullStatus(){return IOS_STATS;}
    quint32 getDebug(){return IOS_DEBUG;}
    quint32 getFan(){return IOS_FAN;}
    quint32 getDrvFteEn(){return IOS_DRV_FTE_EN;}


    QList<MENU_GENERAL_IO *> *  menu_list;
    void appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_IO * menu, QString nombre);
    MENU_GENERAL_IO * setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo);

    MENU_GENERAL_IO * menu_general_io;
    MENU_SETDBG_IO * menu_setdbg_io;
    MENU_SETDRVEN_IO * menu_setdrven_io;
    MENU_SETFAN_IO * menu_setfan_io;
    MENU_GETENT_IO * menu_getent_io;

private:
    volatile quint32 * mem_point;
    quint32 memoria;
    quint32 base_addr;

    QTimer * timer_buzzer;
    quint32 buzzer_point;
    quint32 buzzer_freq;
    QByteArray buzzer_format;
    quint32 debug_shadow;
    quint32 fans_shadow;

    QTimer * timer_inSig;
    bool send_pwInt;
    quint32 entrada1_last;
    quint32 entrada2_last;

signals:
    void onPwInt();
    void onEnt1(bool val);
    void onEnt2(bool val);
public slots:
    void on_timeout_buzzer();
    void on_timeout_insig();    
    void setLED(int t_on100, float T);
    void setBuzzer(QByteArray formato, quint32 freq);
    void buzzerStop();    
    void setRGBLed(quint8 R,quint8 G,quint8 B);
    void setFan(int idx,bool val);
    void setDebug(int idx, bool val);
    void setKillTimeOut();
    void onPowerOff();
    void setDrvFteEn(bool val);

    void on_update_hmi();
};

#endif // OTROS_IO_H

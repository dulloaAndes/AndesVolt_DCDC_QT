#ifndef PRINCIPAL_H
#define PRINCIPAL_H

#include <QObject>
#include <QTimer>
#include "lcd_enc.h"
#include "lcd_menu.h"
#include "otros_io.h"
#include "bms_ctrl.h"
#include "dcin_ctrl.h"
#include "analog.h"
#include "controlmaquina.h"
#include "logs.h"


class MENU_GENERAL : public LCD_MENU
{
    Q_OBJECT
public:
    explicit MENU_GENERAL(QObject *parent = 0);
    virtual void render();    

private:
signals:

public slots:
};



class Principal : public QObject
{
    Q_OBJECT
public:
    explicit Principal(QObject *parent = 0, QByteArray modo_p = QByteArray(), QByteArray ruta_logs_p = QByteArray("."),QList<QByteArray> config = QList<QByteArray>());

    LCD_ENC * lcd_enc;
    OTROS_IO * otros_ios;
    bms_ctrl * bms;
    LCD_MENU * primero;
    LCD_MAIN_MENU * main_menu;
    MENU_GENERAL * menu_general;
    dcIn_ctrl   * dcin;
    ControlMaquina * controlMaquina;
    Analog * analog;
    LOGS * logs;

    QByteArray modo;
    QByteArray ruta_logs;

    QList<QByteArray> batConfig;
private:
    int encoder_pos;
    QTimer * timer_main_menu;
    QTimer * timer_entrada_alt;
    QTimer * timer_2_start;

    QFile watchDog;

    void constructor_2a_parte();
signals:

public slots:
    void goHome();
    void on_power_off();

    void on_timer_main_menu();
    void on_timer_entrada_alt();
    void on_entrada_alt();
    void on_timer_2_start();

    void arranque_control();

    void resetWatchDog();
    void stopWatchDog();

};






#endif // PRINCIPAL_H

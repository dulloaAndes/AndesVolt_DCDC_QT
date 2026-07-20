#ifndef LCD_MENU_H
#define LCD_MENU_H

#include <QObject>
#include <QList>
#include <QString>
#include "lcd_enc.h"

class LCD_MENU : public QObject
{
    Q_OBJECT
public:
    explicit LCD_MENU(QObject *parent = 0);
    void setNombre(QString pr_noombre){nombre = pr_noombre;}
    QString getNombre(){return nombre;}
    void addToMenu(LCD_MENU * nvoMenu){menu->append(nvoMenu);}
    QList<LCD_MENU *> * getMenu(){return menu;}
    void setTaita(LCD_MENU * pr_taita){taita = pr_taita;}
    LCD_MENU * getTaita(){return taita;}
    void setLCD_ENC(LCD_ENC * pr_lcd_enc){lcd_enc=pr_lcd_enc;}
    void setActive(bool val){active = val;}
    void saveLastMenuPos(int p){last_menuPos = p;}
    int getLastMenuPos(){return last_menuPos;}
    virtual void render();
    bool getCaptureEvents(){return captureEvents;}
    void setCanCaptureEvents(bool val){canCaptureEvents = val;}
    bool getCanCaptureEvents(){return canCaptureEvents;}
private:
    QString nombre;
    QList<LCD_MENU *> * menu;
    LCD_MENU * taita;
    int last_menuPos;
    bool canCaptureEvents;
protected:
    LCD_ENC * lcd_enc;
    bool active;
    bool captureEvents;
    bool activeForEvents;
    quint32 appendField(QByteArray * linea, QByteArray nombre, QByteArray valor, quint32 fill);
    quint32 appendField(QByteArray * linea, QByteArray nombre, int valor, quint32 fill,QByteArray unidad = QByteArray());
    quint32 appendField(QByteArray * linea, QByteArray nombre, float valor, quint32 dig, quint32 fill, QByteArray unidad = QByteArray());
signals:

public slots:
    virtual void on_update();
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};


#define MAIN_TXT_2_ESTADO   (25)
#define MAIN_MENU_CENTER    (10)

class LCD_MAIN_MENU : public LCD_MENU
{
    Q_OBJECT
public:
    explicit LCD_MAIN_MENU(QObject *parent = 0);
    virtual void render();
    void setMainTxt(QString txt){mainTxt = txt;}
    QString setMainTxt(){return mainTxt;}
    void setWActivo(LCD_MENU * aW){wActivo = aW;}
    LCD_MENU * getWActivo(){return wActivo;}
    void restoreMainMenu(){menuActivo = this->getMenu();menuPos=0;}

private:
    QString mainTxt;
    QString estadoTxt;
    int menuPos;

    QList<LCD_MENU *> * menuActivo;
    LCD_MENU * wActivo;
    QByteArray makeMenu();
signals:

public slots:
    void setNewEstado(QString txt){estadoTxt = txt;render();}
    virtual void onNewEnc(int delta);
    virtual void onNewSW();
};




#endif // LCD_MENU_H

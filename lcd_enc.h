#ifndef LCD_ENC_H
#define LCD_ENC_H

#include <QObject>
#include <QList>
#include <QTimer>

#define LCD_MAX_DATA    (96)
#define LCD_MAX_CHAR    (80)

#define LCD_DATA(b)     (*(mem_point+b))
#define LCD_STAT        (*(mem_point+123))

#define LCD_LED         (*(mem_point+124))
#define LCD_CTRL        (*(mem_point+125))
#define LCD_SIZE        (*(mem_point+126))
#define LCD_CLK         (*(mem_point+127))

#define LCD_CTRL_RUN    (0x00000001)
#define LCD_CTRL_SCLR   (0x00000010)

#define LCD_STAT_DONE   (LCD_STAT & (0x80000000))
#define LCD_STAT_TXSTAT (LCD_STAT & (0x000003FF))

#define ENC_STAT        (*(mem_point+120))
#define ENC_POS         (*(mem_point+122))
#define ENC_SWC         (*(mem_point+121))

#define LCD_STD_DLY_DAT    (0x000F)
#define LCD_CMD_DLY_DAT    (0x001F)
#define LCD_STD_DLY_CMD    (0xFFF0)


class lcd_rec : public QObject
{
    Q_OBJECT
public:
    explicit lcd_rec(QObject *parent = 0);
    quint32 dat;
    quint32 D_nC;//RS
    quint32 subDisp;//Ex
    quint32 delay;
};


class LCD_ENC : public QObject
{
    Q_OBJECT
public:
    explicit LCD_ENC(QObject *parent = 0,quint32 pr_base_addr = 0,bool autoLedOff_p = true);
    void send2LCD(QList<lcd_rec *> * comandos);
    void printLCD(QByteArray data,quint32 lcd_idx);
    void printLCDcursorAt(QByteArray data,quint32 lcd_idx,quint32 cursor_pos);
    void printfProgreso(QByteArray linea,float prog);
    void lcd_init();
    quint32 getEncState();
    void setAutoLedOff(bool a){autoLedOff = a;}
private:
    volatile quint32 * mem_point;
    quint32 memoria;
    quint32 base_addr;
    QTimer * timer;
    quint32 last_encoder;
    quint32 last_sw;

    QTimer * timer_home;
    QTimer * timer_ledOff;
    bool autoLedOff;

signals:
    void newEncoder(int delta);
    void newSw();
    void goHome();
public slots:
    void on_timer();
    void on_timer_home();
    void on_timer_ledOff();
};

#endif // LCD_ENC_H

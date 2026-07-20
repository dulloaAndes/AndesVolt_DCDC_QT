#include "lcd_enc.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define TIMEOUT_HOME    (60000)
#define TIMEOUT_LEDOFF  (10000)



lcd_rec::lcd_rec(QObject *parent) : QObject(parent){

}


LCD_ENC::LCD_ENC(QObject *parent, quint32 pr_base_addr, bool autoLedOff_p) : QObject(parent)
{
    autoLedOff = autoLedOff_p;
    base_addr = pr_base_addr;
    memoria = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria, base_addr);

    timer = new QTimer(this);
    timer->setSingleShot(false);
    timer->setInterval(20);
    connect(timer,SIGNAL(timeout()),this,SLOT(on_timer()));
    timer->start();

    last_encoder = ENC_POS;
    last_sw = ENC_SWC;

    timer_home = new QTimer(this);
    timer_home->setSingleShot(true);
    connect(timer_home,SIGNAL(timeout()),this,SLOT(on_timer_home()));
    timer_home->start(TIMEOUT_HOME);

    timer_ledOff = new QTimer(this);
    timer_ledOff->setSingleShot(true);
    connect(timer_ledOff,SIGNAL(timeout()),this,SLOT(on_timer_ledOff()));

}

void LCD_ENC::on_timer(){
    quint32 encoder,sw;
    int d_encoder,d_sw;
    encoder = ENC_POS;
    sw = ENC_SWC;
    d_encoder = encoder - last_encoder;
    d_sw = sw -last_sw;
    if(d_encoder != 0) {
        emit newEncoder(d_encoder);
        timer_home->start(TIMEOUT_HOME);
        LCD_LED = 1;
    }
    if(d_sw != 0){
        emit newSw();
        timer_home->start(TIMEOUT_HOME);
        LCD_LED = 1;
    }
    last_encoder = encoder;
    last_sw = sw;
}

void LCD_ENC::send2LCD(QList<lcd_rec *> * comandos){
    quint32 count,i,temp;
    lcd_rec *rec;

    //espera que se ejecuten los comandos anteriores
    if(LCD_CTRL & LCD_CTRL_RUN){
        while(!(LCD_STAT_DONE)) LCD_CTRL = LCD_CTRL_RUN;
    }

    LCD_CTRL = LCD_CTRL_SCLR;
    count = comandos->count();
    if(count > LCD_MAX_DATA) count = LCD_MAX_DATA;
    for(i=0;i<count;i++){
        rec = (*comandos)[i];
        temp = rec->dat;
        temp |= (rec->delay)<<16;
        temp |= ((rec->D_nC)&(0x00000001)) << 10;
        temp |= ((rec->subDisp)&(0x00000003)) << 8;
        //printf("%08X\n",temp);
        LCD_DATA(i) = temp;
    }
    LCD_SIZE = count;

    //espera que termine de resetearse
    while(LCD_STAT_TXSTAT != 0) LCD_CTRL = LCD_CTRL_SCLR;
    //ejecuta los comandos
    LCD_CTRL = LCD_CTRL_RUN;
}

void LCD_ENC::lcd_init(){
    QList<lcd_rec *> comandos;
    lcd_rec *registro;
    //comandos = new QList<lcd_rec *>;

    LCD_LED = 1;
    LCD_CLK = 10;

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x30; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 1; //set display
        registro->deleteLater();
        comandos.append(registro);


        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x30; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);


        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x3C; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 1; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x3C; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x0C; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 1; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x0C; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x01; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 1; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x01; //move to addr 0;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x06; //entry mode normal, no shift;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 1; //set display
        registro->deleteLater();
        comandos.append(registro);

        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_CMD;
        registro->dat = 0x06; //entry mode normal, no shift;
        registro->D_nC = 0; //es un comando
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);

        send2LCD(&comandos);

}


void LCD_ENC::printLCD(QByteArray data,quint32 lcd_idx){
    quint32 count,i;
    QList<lcd_rec *> comandos;
    lcd_rec *registro;

    //if(lcd_idx==2) return;

    count = data.count();
    if(count > LCD_MAX_CHAR) count = LCD_MAX_CHAR;

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    registro->dat = 0x0C; //display on, cursor off;
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    registro->dat = 0x06; //entry mode normal, no shift;
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    //    registro->dat = 0x02; //move to addr 0;
    registro->dat = 0x80; //move to addr 0;
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);

    for(i=0;i<count;i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        registro->dat = data[i];
        registro->D_nC = 1; //es un dato
        registro->subDisp = lcd_idx; //set display
        registro->deleteLater();
        comandos.append(registro);
    }

    send2LCD(&comandos);
}


void LCD_ENC::printLCDcursorAt(QByteArray data,quint32 lcd_idx,quint32 cursor_pos){
    quint32 count,i;
    QList<lcd_rec *> comandos;
    lcd_rec *registro;

    //if(lcd_idx==2) return;

    count = data.count();
    if(count > LCD_MAX_CHAR) count = LCD_MAX_CHAR;

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    registro->dat = 0x0F; //display on, cursor on-parpadeando;
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    registro->dat = 0x06; //entry mode normal, no shift;
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    //registro->dat = 0x02; //move to addr 0;
    registro->dat = 0x80; //move to addr 0;
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);

    for(i=0;i<count;i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        if(i==cursor_pos) registro->dat = '<';
        else registro->dat = data[i];
        registro->D_nC = 1; //es un dato
        registro->subDisp = lcd_idx; //set display
        registro->deleteLater();
        comandos.append(registro);
    }
/*
    registro = new lcd_rec(this);
    registro->delay = LCD_STD_DLY_DAT;
    registro->dat = (cursor_pos & 0x0000007F) | 0x00000080;//mueve el cursor a la posicion indicada
    registro->D_nC = 0; //es un comando
    registro->subDisp = lcd_idx; //set display
    registro->deleteLater();
    comandos.append(registro);
*/

    send2LCD(&comandos);
}

void LCD_ENC::printfProgreso(QByteArray linea,float pr_prog){
    int prog_i,i;
    float prog;
    quint32 count,txt_count;
    QList<lcd_rec *> comandos;
    lcd_rec * registro;
    QByteArray txt;
    //comandos = new QList<lcd_rec *>;
    count = linea.count();

    //return;

    prog = pr_prog;
    if(pr_prog > 100.0) prog = 100.0;
    if(pr_prog < 0.0) prog = 0.0;

    if(count > LCD_MAX_CHAR/2) count = LCD_MAX_CHAR/2;


    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    registro->dat = 0x0C; //display on, cursor off;
    registro->D_nC = 0; //es un comando
    registro->subDisp = 2; //set display
    registro->deleteLater();
    comandos.append(registro);

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    registro->dat = 0x06; //entry mode normal, no shift;
    registro->D_nC = 0; //es un comando
    registro->subDisp = 2; //set display
    registro->deleteLater();
    comandos.append(registro);

    registro = new lcd_rec(this);
    registro->delay = LCD_CMD_DLY_DAT;//LCD_STD_DLY_DAT;
    //    registro->dat = 0x02; //move to addr 0;
    registro->dat = 0x80; //move to addr 0;
    registro->D_nC = 0; //es un comando
    registro->subDisp = 2; //set display
    registro->deleteLater();
    comandos.append(registro);

    for(i=0;i<count;i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        registro->dat = linea[i];
        registro->D_nC = 1; //es un dato
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);
    }

    for(i=count;i<(LCD_MAX_CHAR/2);i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        registro->dat = ' ';
        registro->D_nC = 1; //es un dato
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);
    }

    prog_i = (int)(35.0*prog/100.0 + 0.5);
    txt = QByteArray::number(((int)prog))+QByteArray("\%");
    txt_count = txt.count();
    for(i=0;i<prog_i;i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        registro->dat = 0xFF;
        registro->D_nC = 1; //es un dato
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);
    }

    for(i=prog_i;i<(35+(5-txt_count));i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        registro->dat = ' ';
        registro->D_nC = 1; //es un dato
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);
    }

    for(i=0;i<txt_count;i++){
        registro = new lcd_rec(this);
        registro->delay = LCD_STD_DLY_DAT;
        registro->dat = txt[i];
        registro->D_nC = 1; //es un dato
        registro->subDisp = 2; //set display
        registro->deleteLater();
        comandos.append(registro);
    }



    send2LCD(&comandos);

}


void LCD_ENC::on_timer_home(){
    emit goHome();
    timer_ledOff->start(TIMEOUT_LEDOFF);
}

void LCD_ENC::on_timer_ledOff(){
    if(!autoLedOff) return;
    LCD_LED = 0;
}


quint32 LCD_ENC::getEncState(){
    return (*(mem_point+120));
}







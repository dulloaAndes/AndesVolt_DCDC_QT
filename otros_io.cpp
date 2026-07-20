#include "otros_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>


MENU_GENERAL_IO::MENU_GENERAL_IO(QObject * parent, OTROS_IO * otros_io_pr) : LCD_MENU(parent){
    otros_io = otros_io_pr;
}

void MENU_GENERAL_IO::render(){
    quint32 valor;
    QByteArray linea,relleno;

    if(!active) return;

    valor = otros_io->getFullStatus();
    linea = QByteArray("VALOR STATUS   = 0x")+QByteArray::number(valor,16).toUpper().rightJustified(8,'0');
    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}



MENU_SETDBG_IO::MENU_SETDBG_IO(QObject * parent,OTROS_IO * otros_io_pr) : MENU_GENERAL_IO(parent,otros_io_pr){
    setCanCaptureEvents(true);
    setStat = -1;
}

bool MENU_SETDBG_IO::getStatus(int idx){
    switch(idx){
    default:
    case 0:
        return (otros_io->getDebug() & IOS_DBG_0);
    case 1:
        return (otros_io->getDebug() & IOS_DBG_1);
    case 2:
        return (otros_io->getDebug() & IOS_DBG_2);
    case 3:
        return (otros_io->getDebug() & IOS_DBG_3);
    }
}

void MENU_SETDBG_IO::render(){
    QByteArray linea,nombre;
    quint32 cursor[4];
    int i;
    if(!active) return;
    linea.clear();
    for(i=0;i<4;i++){

        nombre = QByteArray("DBG_")+QByteArray::number(i+1)+QByteArray("=");
        if(getStatus(i)){
            cursor[i]=appendField(&linea,nombre,"ON",(i+1)*20);
        }else{
            cursor[i]=appendField(&linea,nombre,"OFF",(i+1)*20);
        }
    }

    if(captureEvents){
        if(setStat < 4){
            lcd_enc->printLCDcursorAt(linea,2,cursor[setStat]);
        }else{
            lcd_enc->printLCD(linea,2);
        }

    }else{
        lcd_enc->printLCD(linea,2);
    }
}
void MENU_SETDBG_IO::onNewEnc(int delta){
    if(setStat < 4){
        if(getStatus(setStat)){
            otros_io->setDebug(setStat+1,false);
        }else{
            otros_io->setDebug(setStat+1,true);
        }
        render();
    }
}
void MENU_SETDBG_IO::onNewSW(){
    if(captureEvents){
        if(setStat < 3){
            setStat++;
            render();
        }else{
            setStat = 0;
            captureEvents = false;
            render();
        }
    } else {
        captureEvents = true;
        setStat = 0;
        render();
    }
}



MENU_SETDRVEN_IO::MENU_SETDRVEN_IO(QObject * parent,OTROS_IO * otros_io_pr) : MENU_GENERAL_IO(parent,otros_io_pr){
    setCanCaptureEvents(true);
    setStat = -1;
}

bool MENU_SETDRVEN_IO::getStatus(){
    return otros_io->getDrvFteEn();
}

void MENU_SETDRVEN_IO::render(){
    QByteArray linea,nombre;
    quint32 cursor;
    int i;
    if(!active) return;
    linea.clear();

    nombre = QByteArray("DRV FTE EN = ");
    if(getStatus()){
        cursor=appendField(&linea,nombre,"ON",80);
    }else{
        cursor=appendField(&linea,nombre,"OFF",80);
    }


    if(captureEvents){
        lcd_enc->printLCDcursorAt(linea,2,cursor);
    }else{
        lcd_enc->printLCD(linea,2);
    }
}

void MENU_SETDRVEN_IO::onNewEnc(int delta){
    if(getStatus()){
        otros_io->setDrvFteEn(false);
    }else{
        otros_io->setDrvFteEn(true);
    }
    render();
}

void MENU_SETDRVEN_IO::onNewSW(){
    if(captureEvents){
        setStat = 0;
        captureEvents = false;
        render();
    } else {
        captureEvents = true;
        setStat = 0;
        render();
    }
}


MENU_SETFAN_IO::MENU_SETFAN_IO(QObject * parent,OTROS_IO * otros_io_pr) : MENU_GENERAL_IO(parent,otros_io_pr){
    setCanCaptureEvents(true);
    setStat = -1;
}

bool MENU_SETFAN_IO::getFanStatus(int idx){
    switch(idx){
    default:
    case 0:
        return (otros_io->getFan() & IOS_FAN_1);
    case 1:
        return (otros_io->getFan() & IOS_FAN_2);
    case 2:
        return (otros_io->getFan() & IOS_FAN_3);
    }
}

void MENU_SETFAN_IO::render(){
    QByteArray linea,nombre,relleno;
    quint32 cursor[3];
    int i;
    if(!active) return;
    linea.clear();
    for(i=0;i<3;i++){

        nombre = QByteArray("FAN_")+QByteArray::number(i+1)+QByteArray("=");
        if(getFanStatus(i)){
            cursor[i]=appendField(&linea,nombre,"ON",(i+1)*20);
        }else{
            cursor[i]=appendField(&linea,nombre,"OFF",(i+1)*20);
        }
    }

    relleno.fill(' ',80-linea.count());
    linea += relleno;

    if(captureEvents){
        if(setStat < 3){
            lcd_enc->printLCDcursorAt(linea,2,cursor[setStat]);
        }else{
            lcd_enc->printLCD(linea,2);
        }

    }else{
        lcd_enc->printLCD(linea,2);
    }
}

void MENU_SETFAN_IO::onNewEnc(int delta){
    if(setStat < 3){
        if(getFanStatus(setStat)){
            otros_io->setFan(setStat+1,false);
        }else{
            otros_io->setFan(setStat+1,true);
        }
        render();
    }
}

void MENU_SETFAN_IO::onNewSW(){
    if(captureEvents){
        if(setStat < 2){
            setStat++;
            render();
        }else{
            setStat = 0;
            captureEvents = false;
            render();
        }
    } else {
        captureEvents = true;
        setStat = 0;
        render();
    }
}




MENU_GETENT_IO::MENU_GETENT_IO(QObject * parent,OTROS_IO * otros_io_pr) : MENU_GENERAL_IO(parent,otros_io_pr){
    setCanCaptureEvents(false);
}

bool MENU_GETENT_IO::getEntStatus(int idx){
    switch(idx){
    default:
    case 0:
        return (otros_io->getFullStatus() & IOS_STATS_ENT1);
    case 1:
        return (otros_io->getFullStatus() & IOS_STATS_ENT2);
    }
}

void MENU_GETENT_IO::render(){
    QByteArray linea,nombre;
    int i;
    if(!active) return;
    linea.clear();
    for(i=0;i<2;i++){

        nombre = QByteArray("Entrada ")+QByteArray::number(i+1)+QByteArray(" = ");
        if(getEntStatus(i)){
            appendField(&linea,nombre,"ON",(i+1)*40);
        }else{
            appendField(&linea,nombre,"OFF",(i+1)*40);
        }
    }

    lcd_enc->printLCD(linea,2);
}





OTROS_IO::OTROS_IO(QObject *parent, quint32 pr_base_addr) : QObject(parent)
{
    base_addr = pr_base_addr;
    memoria = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria, base_addr);

    timer_buzzer = new QTimer(this);
    timer_buzzer->setSingleShot(true);
    connect(timer_buzzer,SIGNAL(timeout()),this,SLOT(on_timeout_buzzer()));
    buzzer_point = 0;
    buzzer_freq = 0x01000000;

    IOS_FAN = 0;

    timer_inSig = new QTimer(this);
    timer_inSig->setSingleShot(false);
    timer_inSig->setInterval(10);
    connect(timer_inSig,SIGNAL(timeout()),this,SLOT(on_timeout_insig()));
    timer_inSig->start();

    send_pwInt = false;


    debug_shadow = 0;
    IOS_DEBUG = 0;

    fans_shadow = 0;

    entrada1_last = IOS_STATS & IOS_STATS_ENT1;
    entrada2_last = IOS_STATS & IOS_STATS_ENT2;

    menu_list = new QList<MENU_GENERAL_IO *>;
    menu_list->clear();

    menu_general_io = NULL;
    menu_setdbg_io = NULL;
    menu_setdrven_io = NULL;
    menu_setfan_io = NULL;
    menu_getent_io = NULL;

    setDrvFteEn(true);
}

MENU_GENERAL_IO * OTROS_IO::setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo){

    menu_general_io = new MENU_GENERAL_IO(this,this);
    menu_general_io->setNombre("OTROS_IOs");
    menu_general_io->setActive(false);
    menu_general_io->setLCD_ENC(pr_lcd_enc);
    menu_general_io->setTaita(taita);
    menu_list->append(menu_general_io);

    menu_setdbg_io = new MENU_SETDBG_IO(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setdbg_io,"Debug");

    menu_setdrven_io = new MENU_SETDRVEN_IO(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setdrven_io,"DrvEn");

    menu_setfan_io = new MENU_SETFAN_IO(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setfan_io,"Ventiador");

    menu_getent_io = new MENU_GETENT_IO(this,this);
    appendMenu(pr_lcd_enc,taita,menu_getent_io,"Entradas");

    return menu_general_io;
}


void OTROS_IO::appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_IO * menu, QString nombre){
    menu->setNombre(nombre);
    menu->setActive(false);
    menu->setLCD_ENC(pr_lcd_enc);
    menu->setTaita(taita);
    menu_list->append(menu);
    menu_general_io->addToMenu(menu);
}

void OTROS_IO::on_update_hmi(){
    int i;
    MENU_GENERAL_IO * menu;
    for(i=0;i<menu_list->count();i++){
        menu = (*menu_list)[i];
        menu->on_update();
    }
}





#define LED_T_MAX   (5.37*2.0)
#define LED_T_MIN   (0.01)

void OTROS_IO::setLED(int t_on100,float T){
    float T_int;
    int ttemp;
    quint32 peri,ton;

    T_int = T;
    if(T_int > LED_T_MAX) T_int = LED_T_MAX;
    if(T_int < LED_T_MIN) T_int = LED_T_MIN;

    peri = (quint32)(65535.0*T_int/LED_T_MAX);

    ttemp = t_on100;
    if(ttemp > 100) ttemp = 100;
    if(ttemp < 0) ttemp = 0;

    if(ttemp == 100){
        IOS_LED = 0xFFFFFFFF;
        return;
    }
    if(ttemp == 0){
        IOS_LED = 0;
        return;
    }

    ton = peri*(100-ttemp)/100;
    IOS_LED = (peri<<16) | ton;
}


#define BUZZER_PUNTO_MS   (50)
#define BUZZER_RAYA_MS    (400)
#define BUZZER_SEP_MS     (100)
#define BUZZER_PAUSA_MS   (1000)
#define BUZZER_STEP_PERI  (1.0/99999999.0)
#define BUZZER_MAX_FREQ  (4000.0)
#define BUZZER_MIN_FREQ  (100.0)

void OTROS_IO::setBuzzer(QByteArray formato,quint32 freq){
    float temp;

    buzzer_point = 0;
    if(formato.count()==0) return;
    temp = (float)freq;
    if(temp > BUZZER_MAX_FREQ) temp = BUZZER_MAX_FREQ;
    if(temp < BUZZER_MIN_FREQ) temp = BUZZER_MIN_FREQ;
    temp = 1.0/temp;
    temp = temp/BUZZER_STEP_PERI;
    buzzer_freq = (quint32)temp;
    buzzer_format = formato;
    switch(buzzer_format[buzzer_point]){
    case '.':
        IOS_BUZZER = buzzer_freq;
        timer_buzzer->start(BUZZER_PUNTO_MS);
        break;
    case '-':
        IOS_BUZZER = buzzer_freq;
        timer_buzzer->start(BUZZER_RAYA_MS);
        break;
    case 's':
        IOS_BUZZER = 0;
        timer_buzzer->start(BUZZER_SEP_MS);
        break;
    case 'p':
        IOS_BUZZER = 0;
        timer_buzzer->start(BUZZER_PAUSA_MS);
        break;
    }
    buzzer_point++;
}

void OTROS_IO::on_timeout_buzzer(){
    if(buzzer_point >= buzzer_format.count()){
        buzzer_point = 0;
        return;
    }
    switch(buzzer_format[buzzer_point]){
    case '.':
        IOS_BUZZER = buzzer_freq;
        timer_buzzer->start(BUZZER_PUNTO_MS);
        break;
    case '-':
        IOS_BUZZER = buzzer_freq;
        timer_buzzer->start(BUZZER_RAYA_MS);
        break;
    case 's':
        IOS_BUZZER = 0;
        timer_buzzer->start(BUZZER_SEP_MS);
        break;
    case 'p':
        IOS_BUZZER = 0;
        timer_buzzer->start(BUZZER_PAUSA_MS);
        break;
    case 'r':
        if(buzzer_point == 0) return;
        buzzer_point = 0;
        on_timeout_buzzer();
        return;
    }
    buzzer_point++;
}


void OTROS_IO::buzzerStop(){
    timer_buzzer->stop();
    IOS_BUZZER = 0;
}


void OTROS_IO::setRGBLed(quint8 R,quint8 G,quint8 B){
    quint32 temp;
    if((R==0)&&(G==0)&&(B==0)){
        IOS_RGB_LED = 0;
        return;
    }
    temp = (quint32)R;
    temp |= (((quint32)G) << 8);
    temp |= (((quint32)B) << 16);
    temp |= 0x80000000;
}


void OTROS_IO::setFan(int idx,bool val){
    if(val){
        switch(idx){
        case 1:
            fans_shadow |= IOS_FAN_1;
            break;
        case 2:
            fans_shadow |= IOS_FAN_2;
            break;
        case 3:
            fans_shadow |= IOS_FAN_3;
            break;
        default:
            fans_shadow = 0;
            break;
        }
    }else{
        switch(idx){
        case 1:
            fans_shadow &= ~(IOS_FAN_1);
            break;
        case 2:
            fans_shadow &= ~(IOS_FAN_2);
            break;
        case 3:
            fans_shadow &= ~(IOS_FAN_3);
            break;
        default:
            fans_shadow = 0;
            break;
        }
    }

    IOS_FAN = fans_shadow;
}

quint32 hmi_count = 0;

void OTROS_IO::on_timeout_insig(){
    quint32 entrada1;
    quint32 entrada2;

    hmi_count++;
    if(!(hmi_count%32)) on_update_hmi();

    if(!(IOS_STATS & IOS_STAT_PWnINT)){
        if(!send_pwInt){
            send_pwInt = true;
            emit onPwInt();
        }else{

        }
    }else{
        send_pwInt = false;
    }

    entrada1 = IOS_STATS & IOS_STATS_ENT1;
    entrada2 = IOS_STATS & IOS_STATS_ENT2;
    if(entrada1_last != entrada1){
        emit onEnt1(entrada1);
        entrada1_last = entrada1;
    }
    if(entrada2_last != entrada2){
        emit onEnt2(entrada2);
        entrada2_last = entrada2;
    }
}


void OTROS_IO::set4852Tx(bool val){
    if(val)
        IOS_485TX_EN = 1;
    else
        IOS_485TX_EN = 0;
}


void OTROS_IO::set4852TxAuto(float cpuFreq, quint16 baud){
    float aux;
    quint32 dato;
    aux = (float)baud;
    aux = cpuFreq/aux;
    aux = aux*10.0;
    dato = (quint32) aux;
    dato = dato<<8;
    dato |= 0x00000010;
    IOS_485TX_EN = dato;
    printf("IOS_485TX_EN seteado en %08X\n",dato);
}

void OTROS_IO::setDebug(int idx, bool val){
    if(val){
        switch (idx) {
        case 1:
            debug_shadow |= IOS_DBG_0;
            break;
        case 2:
            debug_shadow |= IOS_DBG_1;
            break;
        case 3:
            debug_shadow |= IOS_DBG_2;
            break;
        case 4:
            debug_shadow |= IOS_DBG_3;
            break;
        }
    }else{
        switch (idx) {
        case 1:
            debug_shadow &= ~IOS_DBG_0;
            break;
        case 2:
            debug_shadow &= ~IOS_DBG_1;
            break;
        case 3:
            debug_shadow &= ~IOS_DBG_2;
            break;
        case 4:
            debug_shadow &= ~IOS_DBG_3;
            break;
        }
    }
    IOS_DEBUG = debug_shadow;

}


void OTROS_IO::setKillTimeOut(){
    IOS_KILL_TO = 0xD9682F00; // EN + 15 segundos
}

void OTROS_IO::setDrvFteEn(bool val){
    if(val){
        IOS_DRV_FTE_EN = 1;
    }else{
        IOS_DRV_FTE_EN = 0;
    }
}

void OTROS_IO::onPowerOff(){
    setDrvFteEn(false);
}




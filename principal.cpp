#include "principal.h"
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <QCoreApplication>
#include <QSettings>
#include <QVariant>

MENU_GENERAL::MENU_GENERAL(QObject * parent) : LCD_MENU(parent)
{

}

void MENU_GENERAL::render(){
    if(!active) return;
    //lcd_enc->printLCD("NO INFO",2);
    lcd_enc->printfProgreso("BAT EOC",78);

}



Principal::Principal(QObject *parent, QByteArray modo_p, QByteArray ruta_logs_p, QList<QByteArray> config) : QObject(parent)
{

    QString comand;
    int status;

    batConfig = config;

    QCoreApplication::setOrganizationName("Unmanned Industrial");
    QCoreApplication::setOrganizationDomain("unmannedindusrial.com");
    QCoreApplication::setApplicationName("AndesVolt_Carrpo");

    watchDog.setFileName("/dev/watchdog0");

    modo = modo_p;
    ruta_logs = ruta_logs_p;

    otros_ios = new OTROS_IO(this,0x43c70000);
    otros_ios->setLED(100,1);
    otros_ios->set4852TxAuto(100000000.0,115200);//solo por si se usa el puerto por fuera


    lcd_enc = new LCD_ENC(this,0x43c10000);
    lcd_enc->lcd_init();


    if((lcd_enc->getEncState() & 0x00000001) == 0){
        timer_entrada_alt = new QTimer(this);
        timer_entrada_alt->setSingleShot(true);
        connect(timer_entrada_alt,SIGNAL(timeout()),this,SLOT(on_timer_entrada_alt()));
        connect(otros_ios,SIGNAL(onPwInt()),this,SLOT(on_entrada_alt()));
        timer_entrada_alt->start(3000);
        return;
    }

    constructor_2a_parte();
    //NO EDITAR BAJO ESTA LINEA
    //SEGUIR EDITANDO EN constructor_2a_parte()
}

void Principal::constructor_2a_parte(){

    int i;

    if(modo == "debug") connect(otros_ios,SIGNAL(onPwInt()),this,SLOT(on_power_off()));

    otros_ios->setBuzzer(".p",1000);

    analog = new Analog(this,0x43c30000,0x43c80000,0x43c90000);
    connect(analog,SIGNAL(adc_ok()),this,SLOT(arranque_control()));


    bms = new bms_ctrl(this,modo,0x43c00000,0x43c20000,batConfig);

    connect(analog,SIGNAL(newCorrientes(float)),bms,SLOT(newCorrientes(float)));

    dcin = new dcIn_ctrl(this,0x43ca0000,modo);

    dcin->setAnalogInfo(analog->getAnalogInfo());

    main_menu = new LCD_MAIN_MENU(this);
    main_menu->setLCD_ENC(lcd_enc);
    main_menu->setActive(true);
    main_menu->setMainTxt("ANDESVOLT Copyright");
    main_menu->setNewEstado("NO STATE");
    main_menu->setTaita(main_menu);

    connect(lcd_enc,SIGNAL(newEncoder(int)),main_menu,SLOT(onNewEnc(int)));
    connect(lcd_enc,SIGNAL(newSw()),main_menu,SLOT(onNewSW()));
    connect(lcd_enc,SIGNAL(goHome()),this,SLOT(goHome()));

    menu_general = new MENU_GENERAL(this);
    menu_general->setActive(true);
    menu_general->setActive(false);
    menu_general->setLCD_ENC(lcd_enc);
    menu_general->setNombre("General");
    menu_general->setTaita(main_menu);


    primero = bms->setLcd(lcd_enc,main_menu,modo,0);
    primero->setActive(true);
    main_menu->addToMenu(primero);
    main_menu->setWActivo(primero);
    for(i=1;i<bms->getBatCount();i++){
        if(modo == "fte")
            main_menu->addToMenu(bms->setLcd(lcd_enc,main_menu,"normal",i));
        else
            main_menu->addToMenu(bms->setLcd(lcd_enc,main_menu,modo,i));
    }

    main_menu->addToMenu(dcin->boost1->setLcd(lcd_enc,main_menu,0));
    main_menu->addToMenu(dcin->boost2->setLcd(lcd_enc,main_menu,1));

    //menu_general->on_update();
    primero->on_update();
    main_menu->on_update();

    timer_main_menu = new QTimer(this);
    timer_main_menu->setSingleShot(false);
    timer_main_menu->setInterval(20000);
    connect(timer_main_menu,SIGNAL(timeout()),SLOT(on_timer_main_menu()));
    timer_main_menu->start();

    timer_2_start = new QTimer(this);
    timer_2_start->setSingleShot(true);
    timer_2_start->setInterval(2000);
    connect(timer_2_start,SIGNAL(timeout()),SLOT(on_timer_2_start()));

    if(modo == "normal"){
    }else if(modo == "debug"){

    }

    controlMaquina = new ControlMaquina(this,modo,analog,dcin,bms);

    main_menu->addToMenu(controlMaquina->setLcd(lcd_enc,main_menu,modo));

    if(modo == "debug") main_menu->addToMenu(otros_ios->setLcd(lcd_enc,main_menu,modo));

    connect(analog,SIGNAL(newAdc()),dcin,SLOT(newAdc()));


    connect(controlMaquina,SIGNAL(setLED(int,float)),otros_ios,SLOT(setLED(int,float)));
    connect(controlMaquina,SIGNAL(setBuzzer(QByteArray,quint32)),otros_ios,SLOT(setBuzzer(QByteArray,quint32)));
    connect(controlMaquina,SIGNAL(setFan(int,bool)),otros_ios,SLOT(setFan(int,bool)));
    connect(controlMaquina,SIGNAL(powerOff()),this,SLOT(on_power_off()));
    connect(controlMaquina,SIGNAL(setNewEstado(QString)),main_menu,SLOT(setNewEstado(QString)));

    //2021-07-26: modificacion de calibracion automatica a manual
    connect(controlMaquina,SIGNAL(setCalib(bool)),analog,SLOT(setCalib(bool)));
    connect(controlMaquina,SIGNAL(saveCalib()),analog,SLOT(saveCalib()));

    ///////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////
    ///Temporalmente desconectado el watchDog hasta estabilizar el sistema
//    connect(controlMaquina,SIGNAL(resetWatchDog()),this,SLOT(resetWatchDog()));
//    connect(controlMaquina,SIGNAL(stopWatchDog()),this,SLOT(stopWatchDog()));
    ///////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////

    connect(otros_ios,SIGNAL(onPwInt()),controlMaquina,SLOT(on_power_off()));


    logs = new LOGS(this,ruta_logs,modo,bms->getBatCount());

    connect(controlMaquina,SIGNAL(append2Log(QByteArray, QByteArray)),logs,SLOT(append2File(QByteArray,QByteArray)));
    connect(analog,SIGNAL(append2Log(QByteArray,QByteArray)),logs,SLOT(append2File(QByteArray,QByteArray)));
    connect(bms,SIGNAL(append2Log(QByteArray,QByteArray)),logs,SLOT(append2File(QByteArray,QByteArray)));
    connect(dcin,SIGNAL(append2Log(QByteArray,QByteArray)),logs,SLOT(append2File(QByteArray,QByteArray)));

}

void Principal::arranque_control(){

    //no arranca si aun no hay ADC
    if(!analog->isAdcOk()) return;

    printf("Arrancando sistema de Control\n");

    timer_2_start->start();
}


void Principal::on_timer_2_start(){
    int i;
    QList<quint32> lastInteg;

    bms->enableIntegOEC();
    connect(analog,SIGNAL(newAdc()),controlMaquina,SLOT(on_main_timer()));

    logs->doWithLast();
    lastInteg = logs->getLastIntegVal();

    for(i=0;i<lastInteg.count();i++){
        bms->setCurrInteg(i,lastInteg[i]);
    }


    bms->logAll();
    dcin->logAll();

}


void Principal::resetWatchDog(){
    if(watchDog.open(QIODevice::WriteOnly)){
        watchDog.putChar('s');
        watchDog.flush();
        watchDog.close();
    }
}

void Principal::stopWatchDog(){
    if(watchDog.open(QIODevice::WriteOnly)){
            watchDog.putChar('V');
            watchDog.flush();
            watchDog.close();
        }
}

void Principal::on_power_off(){
    stopWatchDog();
    dcin->onPoweOff();
    otros_ios->onPowerOff();
    otros_ios->setKillTimeOut();
    otros_ios->setBuzzer(".s",1000);
    printf("Apagando el Systema...\n");
    otros_ios->setLED(50,0.3);
    //TODO TODO LO NECESARIO
    otros_ios->buzzerStop();
    //system("halt");
    exit(44);
}



void Principal::goHome(){
    if(modo == "debug") return;
    main_menu->getWActivo()->setActive(false);
    //main_menu->setWActivo(menu_general);
    main_menu->setWActivo(primero);
    //menu_general->setActive(true);
    primero->setActive(true);
    main_menu->restoreMainMenu();
    main_menu->on_update();
    //menu_general->on_update();
    primero->on_update();
}


bool main_menu_flag = false;
void Principal::on_timer_main_menu(){
    if(main_menu_flag)
        main_menu->setMainTxt("ANDESVOLT TVC v1.0.0");
    else
        main_menu->setMainTxt("ANDESVOLT Copyright");
    main_menu_flag = !main_menu_flag;
}


void Principal::on_timer_entrada_alt(){
    exit(22);
}

void Principal::on_entrada_alt(){
    timer_entrada_alt->stop();
    modo = QByteArray("debug");//sobreescribe el modo a debug
    disconnect(otros_ios,SIGNAL(onPwInt()),this,SLOT(on_entrada_alt()));
    constructor_2a_parte();
}

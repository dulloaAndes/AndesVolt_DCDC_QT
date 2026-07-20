#include <math.h>
#include "controlmaquina.h"
#include <QSettings>
#include <QVariant>
#include <QDateTime>


MENU_GENERAL_CTRL::MENU_GENERAL_CTRL(QObject * parent, ControlMaquina *ctrl_pr) : LCD_MENU(parent)
{
    ctrl = ctrl_pr;
}

#define CASE_TASK(m)            case m: if(ctrl->issued_error[m].activo) linea+=QByteArray(#m)+QByteArray(",");break

QByteArray MENU_GENERAL_CTRL::printErrores(){
    int i;
    QByteArray linea;
    linea.clear();
    for(i=0;i<MAX_ERROR_COUNT;i++){
        switch(i){
        CASE_TASK(ce_none);
        CASE_TASK(ce_overCellTemp);
        CASE_TASK(ce_overCellChar);
        CASE_TASK(ce_overCellDisChr);
        CASE_TASK(ce_hardwareF1D1);
        CASE_TASK(ce_hardwareF2D1);
        CASE_TASK(ce_hardwareS1);
        CASE_TASK(ce_hardwareDH1);
        CASE_TASK(ce_hardwareDL1);
        CASE_TASK(ce_hardwareF1D2);
        CASE_TASK(ce_hardwareF2D2);
        CASE_TASK(ce_hardwareS2);
        CASE_TASK(ce_hardwareDH2);
        CASE_TASK(ce_hardwareDL2);
        CASE_TASK(ce_panicEloTempL1);
        CASE_TASK(ce_overEloTempL1);
        CASE_TASK(ce_overEloTempL2);
        CASE_TASK(ce_panicAmbTemp);
        CASE_TASK(ce_batOffLine);
        CASE_TASK(ce_overChar);
        CASE_TASK(ce_overDisChr);
        CASE_TASK(ce_toWait1);
        CASE_TASK(ce_toWait2);
        CASE_TASK(ce_toWait3);
        CASE_TASK(ce_panicEloTempL2);
        }
    }
    if(linea.count() > 30){
        return linea.left(30);
    }

    return linea;
}

void MENU_GENERAL_CTRL::render(){
    QByteArray linea,relleno;

    if(!active) return;
    linea = QByteArray("Estado : ");
    switch(ctrl->getEstado()){
    case cs_none:
        linea += QByteArray("NONE");
        break;
    case cs_init:
        linea += QByteArray("CHECK INICIAL");
        break;
    case cs_wait1:
        linea += QByteArray("ESPERA Descarga VBATin");
        break;
    case cs_wait2:
        linea += QByteArray("ESPERA VBATin = VBUS");
        break;
    case cs_wait3:
        linea += QByteArray("ESPERA VBAT = VBUS");
        break;
    case cs_conectada:
        linea += QByteArray("BATERIA CONECTADA");
        break;
    case cs_initStop:
        linea += QByteArray("Init Desconeccion");
        break;
    case cs_apagando:
        linea += QByteArray("APAGANDO");
        break;
    case cs_waitDown:
        linea += QByteArray("ESPERA VBUS < 10.0");
        break;
    default:
        linea += QByteArray("UNKW");
        break;
    }
    relleno.fill(' ',40-linea.count());
    linea += relleno;

    linea += QByteArray("Errores:")+printErrores();
    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}


MENU_TEMP_CTRL::MENU_TEMP_CTRL(QObject * parent,ControlMaquina * ctrl_pr) : MENU_GENERAL_CTRL(parent,ctrl_pr){}
void MENU_TEMP_CTRL::render(){
    QByteArray linea,relleno;

    if(!active) return;
    linea = QByteArray("TL1=") + QByteArray::number(ctrl->TEMP_LEG1,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    relleno.fill(' ',20-linea.count());
    linea += relleno;
    linea += QByteArray("TL2=") + QByteArray::number(ctrl->TEMP_LEG2,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    relleno.fill(' ',40-linea.count());
    linea += relleno;
    linea += QByteArray("Tbrd=") + QByteArray::number(ctrl->TEMP_CTR_BRD,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    relleno.fill(' ',80-linea.count());
    linea += relleno;
    lcd_enc->printLCD(linea,2);
}


MENU_CALIB_CTRL::MENU_CALIB_CTRL(QObject * parent, ControlMaquina * ctrl_pr) : MENU_GENERAL_CTRL(parent,ctrl_pr){
    setCanCaptureEvents(true);
    calibStat = 0;
    setStat = 0;
}

void MENU_CALIB_CTRL::render(){
    QByteArray linea;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    appendField(&linea,"Iba=",ctrl->bat1->getIbat(),2,10);
    appendField(&linea,"Ibu=",ctrl->mppt1->getIBUS(),2,20);
    appendField(&linea,"IL1=",ctrl->mppt1->getILEG(),2,30);
    appendField(&linea,"IL2=",ctrl->mppt2->getILEG(),2,40);


    if(calibStat){
        cursor0 = appendField(&linea,"ESTADO = ","CALIBRANDO",80);
    }else{
        cursor0 = appendField(&linea,"ESTADO = ","NORMAL",80);
    }

    if(captureEvents){
            lcd_enc->printLCDcursorAt(linea,2,cursor0);
    }else{
        lcd_enc->printLCD(linea,2);
    }

}

void MENU_CALIB_CTRL::onNewEnc(int delta){
    if(setStat){
        calibStat += delta;
        while(calibStat > 1) calibStat -= 2;
        while(calibStat < 0) calibStat += 2;
        render();
    }
}

void MENU_CALIB_CTRL::onNewSW(){
    if(captureEvents){
        if(calibStat){
            ctrl->setCalib_int(true);
        }else{
            ctrl->setCalib_int(false);
            ctrl->saveCalib_int();
        }
        captureEvents = false;
        setStat = 0;
        render();

    } else {
        captureEvents = true;
        setStat = 1;
        render();
    }
}




MENU_COMANDO_CTRL::MENU_COMANDO_CTRL(QObject * parent, ControlMaquina * ctrl_pr) : MENU_GENERAL_CTRL(parent,ctrl_pr){
    setCanCaptureEvents(true);
    Chr_Mode = 0;
}
void MENU_COMANDO_CTRL::render(){
    QByteArray linea,relleno;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    linea = QByteArray("Estado : ");
    switch(ctrl->getEstado()){
    case cs_none:
        linea += QByteArray("NONE");
        break;
    case cs_init:
        linea += QByteArray("CHECK INICIAL");
        break;
    case cs_wait1:
        linea += QByteArray("ESPERA Descarga VBATin");
        break;
    case cs_wait2:
        linea += QByteArray("ESPERA VBATin = VBUS");
        break;
    case cs_wait3:
        linea += QByteArray("ESPERA VBAT = VBUS");
        break;
    case cs_conectada:
        linea += QByteArray("BATERIA CONECTADA");
        break;
    case cs_apagando:
        linea += QByteArray("APAGANDO");
        break;
    default:
        linea += QByteArray("UNKW");
        break;
    }
    relleno.fill(' ',40-linea.count());
    linea += relleno;

    switch (Chr_Mode) {
    case 0:
        cursor0 = appendField(&linea,"Comando = ","STOP",80);
        break;
    case 1:
        cursor0 = appendField(&linea,"Comando = ","START",80);
        break;
    default:
        cursor0 = appendField(&linea,"SettState=","SALIR",80);
        break;
    }


    if(captureEvents){
            lcd_enc->printLCDcursorAt(linea,2,cursor0);
    }else{
        lcd_enc->printLCD(linea,2);
    }

}
void MENU_COMANDO_CTRL::onNewEnc(int delta){
    if(captureEvents){
        Chr_Mode += delta;
        while(Chr_Mode > 2) Chr_Mode = 0;
        while(Chr_Mode < 0) Chr_Mode = 2;
        render();
    }
}
void MENU_COMANDO_CTRL::onNewSW(){
    if(captureEvents){
        switch(Chr_Mode){
        case 0:
            ctrl->stop_all();
            break;
        case 1:
            ctrl->start();
            break;
        default:
            break;
        }
        captureEvents = false;
        render();

    } else {
        captureEvents = true;
        render();
    }
}





/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////


ControlMaquina::ControlMaquina(QObject *parent, QByteArray modo_p, Analog *analog_p, dcIn_ctrl * dcIn_pr, bms_ctrl * batBmsCtrl_pr) : QObject(parent)
{
    int i;
    modo = modo_p;
    analog = analog_p;
    analog_val = analog->getAnalogInfo();
    dcIn = dcIn_pr;
    batBmsCtrl = batBmsCtrl_pr;

    mppt1 = dcIn->boost1;
    mppt2 = dcIn->boost2;


    bat1 = batBmsCtrl->baterias.at(0);

    fan1_on = false;
    fan2_on = false;
    fan3_on = false;

    panic_temp_issued = false;

    TEMP_LEG1 = 0.0;
    TEMP_LEG2 = 0.0;
    TEMP_CTR_BRD = 0.0;

    // Inicializacion defensiva (hardware): si loadConfig() no lograra setearlo,
    // queda el valor por defecto seguro. loadConfig() puede sobreescribirlo.
    NoBat2PreCarga = default_NoBat2PreCarga;

    loadConfig();

    mppt1->stopReset();
    mppt2->stopReset();
    bat1->setSerialSwEn(false);

    connect(bat1,SIGNAL(overTemp()),this,SLOT(bat1OverTemp()));
    connect(bat1,SIGNAL(overVolt()),this,SLOT(bat1OverVolt()));
    connect(bat1,SIGNAL(underVolt()),this,SLOT(bat1UnderVolt()));
    connect(bat1,SIGNAL(batDescargada()),this,SLOT(bat1Descargado()));
    connect(bat1,SIGNAL(batCargada()),this,SLOT(bat1Cargada()));

    connect(mppt1,SIGNAL(faultIssued(quint32)),this,SLOT(mppt1FaultIssued(quint32)));
    connect(mppt2,SIGNAL(faultIssued(quint32)),this,SLOT(mppt2FaultIssued(quint32)));

    connect(mppt1,SIGNAL(desatTransistor(int)),this,SLOT(mppt1DesatTransistor(int)));
    connect(mppt2,SIGNAL(desatTransistor(int)),this,SLOT(mppt2DesatTransistor(int)));

    menu_list = new QList<MENU_GENERAL_CTRL *>;
    menu_list->clear();

    menu_general_ctrl = NULL;
    menu_temp_ctrl = NULL;
    menu_calib_ctrl = NULL;
    menu_comando_ctrl = NULL;

    estado = cs_none;
    error_code = ce_none;

    powerOff_issued = false;
    //dryBat_issued = false;
    powerOffPanic_issued = false;

    timer_out = new QTimer(this);
    timer_out->setSingleShot(true);
    connect(timer_out,SIGNAL(timeout()),this,SLOT(on_timeout()));

    timer_off = new QTimer(this);
    timer_off->setSingleShot(true);
    connect(timer_off,SIGNAL(timeout()),this,SLOT(on_timeoFF()));

    suenaAlarma = false;
    for(i=0;i<MAX_ERROR_COUNT;i++){
        issued_error[i].activo = false;
        issued_error[i].time_out_2_clean = -1;
    }

    msjActual = MAX_ERROR_COUNT;
    msjTime = TIME_4_MSJ;
    statErrorMsjs[MAX_ERROR_COUNT] = QByteArray("Init Ctrl");

    timer_save = new QTimer(this);
    timer_save->setSingleShot(false);
    timer_save->setInterval(150000); //2.5min
    connect(timer_save,SIGNAL(timeout()),this,SLOT(on_timer_save()));
    timer_save->start();

    conectado = false;
    sock = NULL;
    server = new QTcpServer(this);
    connect(server,SIGNAL(newConnection()),this,SLOT(on_connect()));
    server->listen(QHostAddress::Any,1000);

    timer_out_tcp = new QTimer(this);
    timer_out_tcp->setSingleShot(true);
    connect(timer_out_tcp,SIGNAL(timeout()),this,SLOT(on_timeout_tcp()));
}


MENU_GENERAL_CTRL * ControlMaquina::setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo){

    menu_general_ctrl = new MENU_GENERAL_CTRL(this,this);
    menu_general_ctrl->setNombre("CONTROL");
    menu_general_ctrl->setActive(false);
    menu_general_ctrl->setLCD_ENC(pr_lcd_enc);
    menu_general_ctrl->setTaita(taita);
    menu_list->append(menu_general_ctrl);

    menu_temp_ctrl = new MENU_TEMP_CTRL(this,this);
    appendMenu(pr_lcd_enc,taita,menu_temp_ctrl,"Temperaturas");

    if(modo == "debug"){
        menu_calib_ctrl = new MENU_CALIB_CTRL(this,this);
        appendMenu(pr_lcd_enc,taita,menu_calib_ctrl,"Calibracion");


        menu_comando_ctrl = new MENU_COMANDO_CTRL(this,this);
        appendMenu(pr_lcd_enc,taita,menu_comando_ctrl,"Comandos");
    }

    return menu_general_ctrl;
}


void ControlMaquina::appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_CTRL * menu, QString nombre){
    menu->setNombre(nombre);
    menu->setActive(false);
    menu->setLCD_ENC(pr_lcd_enc);
    menu->setTaita(taita);
    menu_list->append(menu);
    menu_general_ctrl->addToMenu(menu);
}

void ControlMaquina::on_update_hmi(){
    int i;
    MENU_GENERAL_CTRL * menu;
    for(i=0;i<menu_list->count();i++){
        menu = (*menu_list)[i];
        menu->on_update();
    }
}

#define RUTA_SET            QString("CTRL_SETTING/")
#define SET_SETTING(m)      setting.setValue(RUTA_SET+ QString("/" #m),m)

// ====== Mecanismo de configuracion persistente (mismo patron que
// controlConf.ini en AndesVolt_Ctrl_Islas10) ======
// - RUTACONFBASE: prefijo de grupo dentro de /home/root/dcdcConf.ini
// - default_<PARAM>: valor por defecto definido en el .h
// - SET_LOC_PARAM_INT(PARAM, var): lee la clave RUTACONFBASE/PARAM; si no existe
//   o no parsea como int, la (sobre)escribe con default_PARAM y la asigna a var.
#define RUTACONFBASE                    (QString("DCDC_PARAM/"))

#define SET_LOC_PARAM_INT(z,y)  if(setting.value(RUTACONFBASE + QString(#z))!=QVariant()){ \
                                tempI = setting.value(RUTACONFBASE + QString(#z)).toInt(&ok);\
                                if(!ok){\
                                    tempI = default_##z;\
                                    setting.setValue(RUTACONFBASE + QString(#z),tempI);\
                                }\
                                y = tempI;\
                            }else{\
                                tempI = default_##z;\
                                setting.setValue(RUTACONFBASE + QString(#z),tempI);\
                                y = tempI;\
                            }

void ControlMaquina::saveConfig(){
    QSettings setting(QString("/home/root/dcdcConf.ini"),QSettings::IniFormat);
}

#define LOAD_I_SETTING(m)       if(setting.value(RUTA_SET + QString("/" #m))!=QVariant()){ \
                                i = setting.value(RUTA_SET + QString("/" #m)).toInt(&ok); \
                                if(ok) m = i;}

#define LOAD_BOOL_SETTING(m)    if(setting.value(RUTA_SET + QString("/" #m))!=QVariant()){ \
                                m = setting.value(RUTA_SET + QString("/" #m)).toBool();}

#define LOAD_TIME_SETTING(m)    if(setting.value(RUTA_SET + QString("/" #m))!=QVariant()){ \
                                m = setting.value(RUTA_SET + QString("/" #m)).toTime();}

void ControlMaquina::loadConfig(){
    QSettings setting(QString("/home/root/dcdcConf.ini"),QSettings::IniFormat);
    int i;
    int tempI;
    bool ok;

    // ====== Parametros DCDC cargados desde dcdcConf.ini ======
    // Modulo BMS (1-based) con resistencia de precarga. Default = default_NoBat2PreCarga (5).
    SET_LOC_PARAM_INT(NoBat2PreCarga, NoBat2PreCarga)
}

void ControlMaquina::bat1OverTemp(){
 //   setError(ce_overCellTemp,QByteArray("ERR TempC"),TIME_OUT_ERROR_SEG(10));
}

void ControlMaquina::bat1OverVolt(){
    setError(ce_overCellChar,QByteArray("ERR CellOChr"),TIME_OUT_ERROR_SEG(10));
}

void ControlMaquina::bat1UnderVolt(){
    setError(ce_overCellDisChr,QByteArray("ERR CellODchr"),TIME_OUT_ERROR_SEG(10));
}

void ControlMaquina::bat1Descargado(){
    sendMensaje("BAT","DESCARGADA");
}

void ControlMaquina::bat1Cargada(){
    sendMensaje("BAT","CARGADA");
}

void ControlMaquina::mppt1FaultIssued(quint32 estado){
    if(estado & DC_STAT_FAIL1_INT){
        setError(ce_hardwareF1D1,QByteArray("ERR Fail1D1"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_FAIL2_INT){
        setError(ce_hardwareF2D1,QByteArray("ERR Fail2D1"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_STOP_INT){
        setError(ce_hardwareS1,QByteArray("ERR StopD1"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_DESAT_H_INT){
        setError(ce_hardwareDH1,QByteArray("ERR desatHD1"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_DESAT_L_INT){
        setError(ce_hardwareDL1,QByteArray("ERR desatLD1"),TIME_OUT_ERROR_DISABLE);
    }
    analog->logFail();
}

void ControlMaquina::mppt2FaultIssued(quint32 estado){
    if(estado & DC_STAT_FAIL1_INT){
        setError(ce_hardwareF1D2,QByteArray("ERR Fail1D2"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_FAIL2_INT){
        setError(ce_hardwareF2D2,QByteArray("ERR Fail2D2"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_STOP_INT){
        setError(ce_hardwareS2,QByteArray("ERR StopD2"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_DESAT_H_INT){
        setError(ce_hardwareDH2,QByteArray("ERR desatHD2"),TIME_OUT_ERROR_DISABLE);
    }
    if(estado & DC_STAT_DESAT_L_INT){
        setError(ce_hardwareDL2,QByteArray("ERR desatLD2"),TIME_OUT_ERROR_DISABLE);
    }
    analog->logFail();
}

void ControlMaquina::mppt1DesatTransistor(int idx){
    if(idx == 1){
        emit append2Log("DESATURACION", "MPPT1 LOW");
    }else if(idx == 2){
        emit append2Log("DESATURACION", "MPPT1 HIGH");
    }else {
        emit append2Log("DESATURACION", "MPPT1 OTRO");
    }
}

void ControlMaquina::mppt2DesatTransistor(int idx){
    if(idx == 1){
        emit append2Log("DESATURACION", "MPPT2 LOW");
    }else if(idx == 2){
        emit append2Log("DESATURACION", "MPPT2 HIGH");
    }else {
        emit append2Log("DESATURACION", "MPPT2 OTRO");
    }
}


QByteArray ControlMaquina::printStatus(){
    QByteArray linea,puntoComa;
    int i;
    linea.clear();
    puntoComa = QByteArray(";");

    linea = QByteArray::number(estado) + puntoComa;
    linea += QByteArray::number(error_code) + puntoComa;
    for(i=0;i<ACTUAL_ERROR_COUNT;i++){
        if(issued_error[i].activo) linea += QByteArray("1;"); else linea += QByteArray("0;");
    }
    linea += QByteArray::number(TEMP_LEG1,'f',0) + puntoComa;
    linea += QByteArray::number(TEMP_LEG2,'f',0) + puntoComa;
    linea += QByteArray::number(TEMP_CTR_BRD,'f',0) + puntoComa;

    if(powerOff_issued) linea += QByteArray("1;"); else linea += QByteArray("0;");
    if(powerOffPanic_issued) linea += QByteArray("1;"); else linea += QByteArray("0;");
    if(fan1_on) linea += QByteArray("1;"); else linea += QByteArray("0;");
    if(fan2_on) linea += QByteArray("1;"); else linea += QByteArray("0;");
    if(fan3_on) linea += QByteArray("1;"); else linea += QByteArray("0;");
    if((conectado)&&(sock != NULL)){
        linea += QByteArray("1;");
        linea += sock->peerAddress().toString().toLatin1();
    }
    else {
        linea += QByteArray("0;0.0.0.0");
    }
    return linea;
}

void ControlMaquina::logCtrl(){
    emit append2Log("CTR",printStatus());
}

void ControlMaquina::logAll(){
    logCtrl();
    batBmsCtrl->logAll();
    dcIn->logAll();
}



#define LOG_HMI_CHG_STATE(x)    emit append2Log("STATE", x); statErrorMsjs[MAX_ERROR_COUNT] = QByteArray(x); sendMensaje("STATE", x)
#define LOG_HMI_CHG_ERROR(x)    emit append2Log("ERROR", x)


void ControlMaquina::updateStateMsj(){
    int i;
    msjTime--;
    if(msjTime <= 0){
        msjTime = TIME_4_MSJ;
        if((msjActual >= MAX_ERROR_COUNT)||(msjActual < 0)){
            msjActual = 0;
        }else{
            msjActual++;
        }
        if(msjActual == MAX_ERROR_COUNT){
            emit setNewEstado(statErrorMsjs[MAX_ERROR_COUNT]);
        }else{
            for(i=msjActual;i<MAX_ERROR_COUNT;i++){
                if(issued_error[msjActual].activo)
                    break;
            }
            msjActual = i;
            if(msjActual > MAX_ERROR_COUNT){
                msjActual = MAX_ERROR_COUNT;
            }
            if(msjActual < 0){
                msjActual = 0;
            }
            emit setNewEstado(statErrorMsjs[msjActual]);
        }
    }
}



void ControlMaquina::start(){
    if(estado == cs_none){
        estado = cs_init;
        LOG_HMI_CHG_STATE("cs_init");
    }else{

    }
}


void ControlMaquina::stop_all(){
    mppt1->stopReset();
    mppt2->stopReset();
    bat1->setSerialSwEn(false);
    estado = cs_none;
    LOG_HMI_CHG_STATE("cs_none");
}

//Lo mismo que antes pero sin el pito
void ControlMaquina::setError(int ecode, QByteArray mensaje,int timeOut){
    if(ecode < 0) return;
    if(ecode >= MAX_ERROR_COUNT){
        emit append2Log("ERROR", mensaje);
        sendError(mensaje);
        return;
    }
    if(issued_error[ecode].activo) return;// no activa dos veces el mismo error
    emit setBuzzer(".ss-pr",1000);
    suenaAlarma = true;
    issued_error[ecode].activo = true;
    issued_error[ecode].estado_when_error = estado;
    issued_error[ecode].time_out_2_clean = timeOut;
    statErrorMsjs[ecode] = mensaje;
    LOG_HMI_CHG_ERROR(mensaje);
    sendErrorCode(ecode,mensaje);
    logAll();
    onError(ecode);
}

void ControlMaquina::clearError(int ecode){
    if(ecode >= MAX_ERROR_COUNT) return;
    if(ecode < 0) return;
    issued_error[ecode].activo = false;
    issued_error[ecode].estado_when_error = estado;
    issued_error[ecode].time_out_2_clean = -1;
}


void ControlMaquina::checkErrores(){
    int i;
    bool existe_error;
    existe_error = false;
    for(i=0;i<MAX_ERROR_COUNT;i++){
        if(issued_error[i].activo){
            existe_error = true;
            if(issued_error[i].time_out_2_clean > 0){
                issued_error[i].time_out_2_clean--;
            }else if(issued_error[i].time_out_2_clean == 0){
                issued_error[i].time_out_2_clean--;
                onErrortimeOut(i);
            }
        }
    }
    if(existe_error && suenaAlarma){
        emit setBuzzer("ssss",1000);
        suenaAlarma = false;
    }
}

void ControlMaquina::checkEloTemps(){

    if(!panic_temp_issued){
        if(TEMP_LEG1 > PANIC_TEMP_LEG1){
            setError(ce_panicEloTempL1,QByteArray("PANIC TL1"),TIME_OUT_ERROR_DISABLE);
        }else if(TEMP_LEG1 > MAX_TEMP_LEG1){
            setError(ce_overEloTempL1,QByteArray("ERR TL1"),TIME_OUT_ERROR_SEG(10));
        }

        if(TEMP_LEG2 > PANIC_TEMP_LEG2){
            setError(ce_panicEloTempL2,QByteArray("PANIC TL2"),TIME_OUT_ERROR_DISABLE);
        }else if(TEMP_LEG2 > MAX_TEMP_LEG2){
            setError(ce_overEloTempL2,QByteArray("ERR TL2"),TIME_OUT_ERROR_SEG(10));
        }

        if(TEMP_CTR_BRD > PANIC_TEMP_CTRL_BRD){
            setError(ce_panicAmbTemp,QByteArray("ERR TA"),TIME_OUT_ERROR_DISABLE);
        }

        if(modo == "debug") return; //Si el modo es DEBUG no Accione ventilador


        if((TEMP_LEG1 > TEMP_ON_FAN1) || (TEMP_LEG2 > TEMP_ON_FAN1) || (TEMP_CTR_BRD > TEMP_ON_FAN1)){
            emit setFan(1,true);
            fan1_on = true;

        }

        if((TEMP_LEG1 > TEMP_ON_FAN3) || (TEMP_LEG2 > TEMP_ON_FAN3) || (TEMP_CTR_BRD > TEMP_ON_FAN3)){
            emit setFan(3,true);
            fan3_on = true;
        }

        if((TEMP_LEG1 > TEMP_ON_FAN2) || (TEMP_LEG2 > TEMP_ON_FAN2) || (TEMP_CTR_BRD > TEMP_ON_FAN2)){
            emit setFan(2,true);
            fan2_on = true;
        }


        if((TEMP_LEG1 < TEMP_OFF_FAN1) && (TEMP_LEG2 < TEMP_OFF_FAN1) && (TEMP_CTR_BRD < TEMP_OFF_FAN1)){
            emit setFan(1,false);
            fan1_on = false;

        }

        if((TEMP_LEG1 < TEMP_OFF_FAN3) && (TEMP_LEG2 < TEMP_OFF_FAN3) && (TEMP_CTR_BRD < TEMP_OFF_FAN3)){
            emit setFan(3,false);
            fan3_on = false;

        }

        if((TEMP_LEG1 < TEMP_OFF_FAN2) && (TEMP_LEG2 < TEMP_OFF_FAN2) && (TEMP_CTR_BRD < TEMP_OFF_FAN2)){
            emit setFan(2,false);
            fan2_on = false;

        }
    }else{ //panic_temp_issued = TRUE
        if((TEMP_LEG1 < TEMP_OFF_FAN2) && (TEMP_LEG2 < TEMP_OFF_FAN2) && (TEMP_CTR_BRD < TEMP_OFF_FAN2)){
            emit setFan(1,false);
            emit setFan(2,false);
            emit setFan(3,false);
            fan1_on = false;
            fan2_on = false;
            fan3_on = false;
            emit setBuzzer(".ss-p",1000);
            powerOff_issued = true;
            LOG_HMI_CHG_STATE("panic_temp_Off");
        }else{
            emit setFan(1,true);fan1_on = true;
            emit setFan(2,true);fan2_on = true;
            emit setFan(3,true);fan3_on = true;
        }
    }

}


bool ControlMaquina::checkSimilar(float valor1, float valor2, float maxdiff){
    float diff;

    diff = valor1-valor2;
    if(diff > (maxdiff)) return false;
    if(diff < (-maxdiff)) return false;

    return true;
}


quint32 update_hmi_count = 0;
quint32 bms_ofline_count = 0;
float old_vdc_bus = 0.0;
float delta_vdc_bus = 0.0;
quint32 bms_ofline_mjs_count = 0;

quint32 faultsOnTimer = 0;

//Se llama cuando hay nuevos datos del ADC y existen 2 baterias configuradas. Conectada en Principal
void ControlMaquina::on_main_timer(){
    int i,cellCount,b;
    bool bmsOffLine;
    float batVoltMax;
    float batVoltMin;
    BATERIA * bat_temp;
    QByteArray linea;

    update_hmi_count++;
    if(!(update_hmi_count%20)){
        on_update_hmi();
        emit setLED((int)(bat1->getEstadoCarga()),1.0);
    }

    if(!(update_hmi_count%500)){
        if(!(powerOff_issued)){
            emit resetWatchDog();
        }
    }

    updateStateMsj();


    if(powerOff_issued){
        stop_all();
        if(!(powerOffPanic_issued)){
            emit stopWatchDog();
            timer_off->start(1000); // se apagara en 1seg
            powerOffPanic_issued = true;
            estado = cs_apagando;
            LOG_HMI_CHG_STATE("PwOff");
            logAll();
        }
        return;
    }

    TEMP_LEG1 = analog_val->TEMP_LEG1;
    TEMP_LEG2 = analog_val->TEMP_LEG2;
    TEMP_CTR_BRD = analog_val->TEMP_CTR_BRD;




    checkEloTemps();

    checkErrores();
    if(modo == "normal"){
        //Espera que el BMS este con buenos datos
        if(bms_ofline_mjs_count > BMS_OFLINE_MJS_COUNT){
            bms_ofline_mjs_count = 0;
            bmsOffLine = false;
            for(i=0;i<batBmsCtrl->bmss.count();i++){
                //printf("BM_%02d=%03d ",i+1,batBmsCtrl->bmss[i]->getScore());
                if(batBmsCtrl->bmss[i]->getScore() < ((MAX_VOLT_SCORE)/2)){
                    linea = QByteArray("score BM_");
                    linea += QByteArray::number(i+1);
                    linea += QByteArray(" = ");
                    linea += QByteArray::number(batBmsCtrl->bmss[i]->getScore());
                    if(bms_ofline_count >= MAX_BMS_OFFLINE_COUNT){
                        linea += QByteArray("-> MAX_ERRORES");
                    }
                    linea += QByteArray("\n");
                    sendMensaje("PROBLEMA",linea);
                    bmsOffLine = true;
                }
            }
        }else{
            bms_ofline_mjs_count++;
        }
        if(bmsOffLine){
            if(estado == cs_none){
                stop_all();
                return;
            }
            bms_ofline_count++;
        }else{
            bms_ofline_count = 0;
        }
        //ERROR DE MINIMA PRIORIDAD
        if(bms_ofline_count > MAX_BMS_OFFLINE_COUNT){
            bms_ofline_count = MAX_BMS_OFFLINE_COUNT;
            //setError(ce_batOffLine,QByteArray("ERR BMSOFFL"),TIME_OUT_ERROR_SEG(10));
        }


        for(b=0;b<batBmsCtrl->getBatCount();b++){
            bat_temp = batBmsCtrl->getBat(b);
            cellCount = 0;
            for(i=0;i<bat_temp->getBmsCount();i++){
                cellCount += bat_temp->getBms(i)->getCellCountEff();
            }
            if(bat_temp->getQuimica() == "L"){
                batVoltMax = cellCount*MAX_VOLT_POR_CELL_LIFE + 0.1;
                batVoltMin = cellCount*MIN_VOLT_POR_CELL_LIFE - 0.1;
                if(bat_temp->getMaxCell() < MAX_VOLT_POR_CELL_LIFE){
                    clearError(ce_overCellChar);
                }
                if(bat_temp->getMinCell() > MIN_VOLT_POR_CELL_LIFE){
                    clearError(ce_overCellDisChr);
                }
            }else if(bat_temp->getQuimica() == "N"){
                batVoltMax = cellCount*MAX_VOLT_POR_CELL_NMC + 0.1;
                batVoltMin = cellCount*MIN_VOLT_POR_CELL_NMC - 0.1;
                if(bat_temp->getMaxCell() < MAX_VOLT_POR_CELL_NMC){
                    clearError(ce_overCellChar);
                }
                if(bat_temp->getMinCell() > MIN_VOLT_POR_CELL_NMC){
                    clearError(ce_overCellDisChr);
                }
            }else{
                batVoltMax = 0.0;
                batVoltMin = cellCount*MIN_VOLT_POR_CELL_NMC;
            }
            if(bat_temp->getVBat() > batVoltMax){
                setError(ce_overChar,QByteArray("ERR BOC")+QByteArray::number(b+1),TIME_OUT_ERROR_SEG(10));
            }else{
                clearError(ce_overChar);
            }
            if(bat_temp->getVBat() < batVoltMin){
                setError(ce_overDisChr,QByteArray("ERR BOD")+QByteArray::number(b+1),TIME_OUT_ERROR_SEG(10));
            }else{
                clearError(ce_overDisChr);
            }


        }

    }


    switch(estado){
    case cs_none:
        if(modo == "normal"){
            mppt1->stopReset();
            mppt2->stopReset();
            bat1->setSerialSwEn(false);
        }
        break;
    case cs_init:
        if(checkSimilar(mppt1->getVBAT(),mppt1->getVBUS(),MAX_DIFF_VBUS_VBAT_2_INIT)){
            mppt1->start2ByPass();
            mppt2->start2ByPass();
            bat1->setSerialSwPecarga(NoBat2PreCarga);
            estado = cs_wait3;
            old_vdc_bus = mppt1->getVBUS();
            delta_vdc_bus = bat1->getVBat() - mppt1->getVBUS();
            LOG_HMI_CHG_STATE("wait3");
            timer_out->start(TO_WAIT3_VAL);
            break;
        }else{
            if(mppt1->getVBUS() < mppt1->getVBAT()){
                estado = cs_wait1;
                LOG_HMI_CHG_STATE("wait1");
                timer_out->start(TO_WAIT1_VAL);
                break;
            }else{
                bat1->setSerialSwPecarga(NoBat2PreCarga);
                estado = cs_wait2;
                LOG_HMI_CHG_STATE("wait2");
                timer_out->start(TO_WAIT2_VAL);
                break;
            }
        }
        break;
    case cs_wait1:
        if(modo == "normal"){
            if((!checkSimilar(mppt1->getVBAT(),mppt1->getVBUS(),MAX_DIFF_VBUS_VBAT_2_INIT))&&(mppt1->getVBAT() > mppt1->getVBUS())){
                break;
            }
        }else{
            if(!checkSimilar(mppt1->getVBAT(),mppt1->getVBUS(),MAX_DIFF_VBUS_VBAT_2_INIT)){
                printf("%f  ->   %f\n",mppt1->getVBAT(),mppt1->getVBUS());
                break;
            }
        }
        timer_out->stop();
        mppt1->start2ByPass();
        mppt2->start2ByPass();
        bat1->setSerialSwPecarga(NoBat2PreCarga);
        estado = cs_wait3;
        old_vdc_bus = mppt1->getVBUS();
        delta_vdc_bus = bat1->getVBat() - mppt1->getVBUS();
        LOG_HMI_CHG_STATE("wait3");
        timer_out->start(TO_WAIT3_VAL);
        break;
    case cs_wait2:
        if((mppt1->getVBAT() > mppt1->getVBUS())||checkSimilar(mppt1->getVBAT(),mppt1->getVBUS(),MAX_DIFF_VBUS_VBAT_2_INIT)){
            timer_out->stop();
            mppt1->start2ByPass();
            mppt2->start2ByPass();
            estado = cs_wait3;
            old_vdc_bus = mppt1->getVBUS();
            delta_vdc_bus = bat1->getVBat() - mppt1->getVBUS();
            LOG_HMI_CHG_STATE("wait3");
            timer_out->start(TO_WAIT3_VAL);
            break;
        }else{
            break;
        }
        break;
    case cs_wait3:
        delta_vdc_bus = 0.9*delta_vdc_bus + 0.1*(mppt1->getVBUS() - old_vdc_bus);
        old_vdc_bus = mppt1->getVBUS();
        //if(checkSimilar(bat1->getVBat(),mppt1->getVBUS(),MAX_DIFF_VBUS_VBAT_2_FINAL)){
        if(delta_vdc_bus < 0.02){
            if(checkSimilar(bat1->getVBat(),mppt1->getVBUS(),0.06*bat1->getVBat())){
                timer_out->stop();
                //Conexion final completa
                bat1->setSerialSwEn(true);
                emit setBuzzer(".p",1000);
                estado = cs_conectada;
                faultsOnTimer = 0;
                LOG_HMI_CHG_STATE("conectada");
                sendMensaje("START","DONE");
                break;
            }else{
                break;
            }
        }
        break;
    case cs_conectada:
#ifdef DCDC_SETFAULTS_EXT
        if(faultsOnTimer < 100){
            faultsOnTimer++;
        }else if(faultsOnTimer == 100){
            dcIn->setFault1();
            dcIn->setFault2();
            faultsOnTimer++;
        }

#endif
        break;
    case cs_initStop:
        //Conexion final completa
        bat1->setSerialSwEn(false);
        estado = cs_waitDown;
        LOG_HMI_CHG_STATE("desconectando");
        timer_out->start(TO_WAITDOWN_VAL);
        break;
    case cs_waitDown:
        //if(!checkSimilar(bat1->getVBat(),20.0,10.0)){
        if(mppt2->getVBUS() > 10.0){
            break;
        }
        timer_out->stop();
        sendMensaje("STOP","DONE");
        emit setBuzzer(".p",1000);
        stop_all();
        break;
    case cs_apagando:
    default:
        break;
    }
}

void ControlMaquina::onError(int ecode){
    switch(ecode){
    case ce_toWait1:
        sendMensaje("START","FAIL#ce_toWait1");
        stop_all();
        clearError(ce_toWait1);
        break;
    case ce_toWait2:
        sendMensaje("START","FAIL#ce_toWait2");
        stop_all();
        clearError(ce_toWait2);
        break;
    case ce_toWait3:
        sendMensaje("START","FAIL#ce_toWait3");
        stop_all();
        clearError(ce_toWait3);
        break;
    case ce_waitDown:
        sendMensaje("STOP","FAIL#ce_waitDown");
        stop_all();
        clearError(ce_toWait3);
        break;
    case ce_panicAmbTemp:
    case ce_panicEloTempL2:
    case ce_panicEloTempL1:
        //fallas graves de temperatura
        stop_all();
        panic_temp_issued = true;
        LOG_HMI_CHG_STATE("PanicTemp");
        break;
    case ce_hardwareDL2:
    case ce_hardwareDH2:
    case ce_hardwareS2:
    case ce_hardwareF2D2:
    case ce_hardwareF1D2:
    case ce_hardwareDL1:
    case ce_hardwareDH1:
    case ce_hardwareS1:
    case ce_hardwareF2D1:
    case ce_hardwareF1D1:
        //fallas de hardware
        stop_all();
        clearError(ecode); //solo detiene y limpia falla por si es posible reiniciar el HW
        break;
    case ce_overDisChr:
    case ce_overChar:
    case ce_batOffLine:
    case ce_overEloTempL2:
    case ce_overEloTempL1:
    case ce_overCellDisChr:
    case ce_overCellChar:
    case ce_overCellTemp:
        //espera por timeout;
        break;
    case ce_none:
    default:
        break;
    }
}


void ControlMaquina::onErrortimeOut(int ecode){
    switch(ecode){
    case ce_toWait1:
    case ce_toWait2:
    case ce_toWait3:
    case ce_panicAmbTemp:
    case ce_panicEloTempL2:
    case ce_panicEloTempL1:
    case ce_hardwareDL2:
    case ce_hardwareDH2:
    case ce_hardwareS2:
    case ce_hardwareF2D2:
    case ce_hardwareF1D2:
    case ce_hardwareDL1:
    case ce_hardwareDH1:
    case ce_hardwareS1:
    case ce_hardwareF2D1:
    case ce_hardwareF1D1:
        //fallas que se deben resolver sin time out
        break;
    case ce_overDisChr:
    case ce_overChar:
    case ce_batOffLine:
    case ce_overEloTempL2:
    case ce_overEloTempL1:
    case ce_overCellDisChr:
    case ce_overCellChar:
    case ce_overCellTemp:
        //se cumple el timeout por estas fallas
        emit setBuzzer(".ss-p",1000);
        powerOff_issued = true;
        LOG_HMI_CHG_STATE("TIMEOUT FAIL");
        break;
    case ce_none:
    default:
        break;
    }
}


void ControlMaquina::on_timeout(){
    switch(estado){
    case cs_wait1:
        setError(ce_toWait1,QByteArray("ERR TOW1"),TIME_OUT_ERROR_DISABLE);
        break;
    case cs_wait2:
        setError(ce_toWait2,QByteArray("ERR TOW2"),TIME_OUT_ERROR_DISABLE);
        break;
    case cs_wait3:
        setError(ce_toWait3,QByteArray("ERR TOW3"),TIME_OUT_ERROR_DISABLE);
        break;
    case  cs_waitDown:
        setError(ce_waitDown,QByteArray("ERR TOWD"),TIME_OUT_ERROR_DISABLE);
        break;
    case cs_none:
    case cs_init:
    case cs_apagando:
    case cs_conectada:
        break;
    }
}



quint32 save_count = 0;

void ControlMaquina::on_timer_save(){
    save_count++;
    if(save_count%2){
        logAll();
    }else{
        //emit saveCurrInteg();//ahora queda registrado en los logs
    }
}


void ControlMaquina::on_timeoFF(){

    emit powerOff();
}

/*
void ControlMaquina::panicOff(){

    emit powerOff();
}
*/


void ControlMaquina::on_power_off(){
    emit setBuzzer(".ss-p",1000);
    powerOff_issued = true;
    LOG_HMI_CHG_STATE("BOTPWOFF");
}


void ControlMaquina::on_connect(){
    if(sock != NULL){
        sock->disconnectFromHost();
        sock->disconnect();
        //sock->deleteLater();
    }
    sock = server->nextPendingConnection();
    connect(sock,SIGNAL(readyRead()),this,SLOT(on_readyReadSock()));
    connect(sock,SIGNAL(disconnected()),this,SLOT(on_disconect()));
    connect(sock,SIGNAL(error(QAbstractSocket::SocketError)),this,SLOT(onSockError(QAbstractSocket::SocketError)));
    conectado = true;
    timer_out_tcp->stop();
    emit append2Log("TCP", QByteArray("Conectado desde ")+sock->peerAddress().toString().toLatin1());
}

void ControlMaquina::on_disconect(){
    //sock->deleteLater();
    sock = NULL;
    conectado = false;
    timer_out_tcp->start(TIME_OUT_TCP_DISCONECT);
    emit append2Log("TCP","Deconectado");
}

void ControlMaquina::onSockError(QAbstractSocket::SocketError socketError){
    conectado = false;
}

void ControlMaquina::on_timeout_tcp(){
    stop_all();
    emit append2Log("TCP","TimeOut para reconexion");
}

void ControlMaquina::sendError(QByteArray msj){
    QByteArray linea;
    if((sock == NULL)||(!conectado)) return;
    linea = QByteArray("ERROR#");
    linea += msj;
    linea += QByteArray("\n");
    sock->write(linea);
    sock->flush();
}

void ControlMaquina::sendErrorCode(int ecode,QByteArray msj){
    QByteArray linea;
    if((sock == NULL)||(!conectado)) return;
    linea = QByteArray("ERROR#");
    linea += QByteArray::number(ecode);
    linea += QByteArray("#");
    linea += msj;
    linea += QByteArray("\n");
    sock->write(linea);
    sock->flush();
}


void ControlMaquina::sendMensaje(QByteArray header,QByteArray msj){
    QByteArray linea;
    if((sock == NULL)||(!conectado)) return;
    linea = header;
    linea += QByteArray("#");
    linea += msj;
    linea += QByteArray("\n");
    sock->write(linea);
    sock->flush();
}


void ControlMaquina::sendCtrlStatus(){
    QByteArray mensaje;
    mensaje = QByteArray("CTRL#") + printStatus() + QByteArray("\n");
    if((sock == NULL)||(!conectado)) return;
    sock->write(mensaje);
    sock->flush();
}

void ControlMaquina::sendBatStatus(){
    QByteArray mensaje;
    mensaje = QByteArray("ESTADO_BAT#BAT;") + bat1->printStatus() + QByteArray("\n");
    if((sock == NULL)||(!conectado)) return;
    sock->write(mensaje);
    sock->flush();
}

void ControlMaquina::sendFullBatStatus(){
    int i;
    BMS * bms;
    QByteArray mensaje;
    mensaje = QByteArray("ESTADO_BATFULL#BAT;") + bat1->printStatus() + QByteArray("\n");

    for(i=0;i<bat1->getBmsCount();i++){
        bms = bat1->getBms(i);
        mensaje += QByteArray("ESTADO_BATFULL#BM_")+QByteArray::number(i+1)+QByteArray(";");
        mensaje += bms->printStatus() + QByteArray("\n");
    }
    if((sock == NULL)||(!conectado)) return;
    sock->write(mensaje);
    sock->flush();
}


void ControlMaquina::sendMppt1Status(){
    QByteArray mensaje;
    mensaje = QByteArray("ESTADO_MPPT1#") + mppt1->printStatus() + QByteArray("\n");
    if((sock == NULL)||(!conectado)) return;
    sock->write(mensaje);
    sock->flush();
}

void ControlMaquina::sendMppt2Status(){
    QByteArray mensaje;
    mensaje = QByteArray("ESTADO_MPPT2#") + mppt2->printStatus() + QByteArray("\n");
    if((sock == NULL)||(!conectado)) return;
    sock->write(mensaje);
    sock->flush();
}



//Sag012021

void ControlMaquina::on_readyReadSock(){
    QByteArray linea;
    QList<QByteArray> campos;
    float tempF,tempF2;
    bool ok;

    while(sock->canReadLine()){
        linea = sock->readLine();
        linea.replace("\n","");
        linea.replace("\r","");
        linea.replace("\t","");
        campos = linea.split('#');

        if(campos[0]=="START"){
            if(!panic_temp_issued){
                start();
            }else{
                sendMensaje("START","FAIL#panic_temp_issued");
            }
        }else if(campos[0]=="STOP"){
            estado = cs_initStop;
            LOG_HMI_CHG_STATE("initStop");
        }else if(campos[0]=="ESTADO_CTRL"){
            sendCtrlStatus();
        }else if(campos[0]=="SETMAXINTEG"){
            bat1->setCurrIntegToMax();
        }else if(campos[0]=="SETMININTEG"){
            bat1->setCurrIntegToMin();
        }else if(campos[0]=="ESTADO_BAT"){
            sendBatStatus();
        }else if(campos[0]=="ESTADO_FULLBAT"){
            sendFullBatStatus();
        }else if(campos[0]=="POWEROFF"){
            if(!panic_temp_issued){
                emit setBuzzer(".ss-p",1000);
                powerOff_issued = true;
                LOG_HMI_CHG_STATE("RemoteOff");
            }else{
                sendMensaje("POWEROFF","FAIL#panic_temp_issued");
            }
        }else if(campos[0]=="ESTADO_MPPT1"){
            sendMppt1Status();
        }else if(campos[0]=="ESTADO_MPPT2"){
            sendMppt2Status();
        }else if(campos[0]=="TIME"){
            if(campos.count() == 2){
                setTime(campos[1]);
            }
        }else if(campos[0]=="GLOBAL_AVE"){
            if(campos.count() == 3){
                tempF = campos[1].toFloat(&ok);
                if(!ok){
                    continue;
                }
                tempF2 = campos[2].toFloat(&ok);
                if(ok){
                    bat1->newGlobalAve(tempF,tempF2);
                }
            }
        }
    }

}

void ControlMaquina::setTime(QByteArray msj){
    QByteArray linea;
    QList<QByteArray> campos;
    int tempI;
    int ano,mes,dia,hora,min,seg;
    bool ok;
    QString comand;
    int status;
    QDateTime momento;
    QDate fecha;
    QTime hr;

    linea = msj;
    linea.replace("\n","");
    linea.replace("\r","");
    linea.replace("\t","");

    campos = linea.split(';');
    if(campos.count() != 6) return;
    tempI = campos[0].toInt(&ok);
    if(ok) ano = tempI;
    else return;
    tempI = campos[1].toInt(&ok);
    if(ok) mes = tempI;
    else return;
    tempI = campos[2].toInt(&ok);
    if(ok) dia = tempI;
    else return;
    tempI = campos[3].toInt(&ok);
    if(ok) hora = tempI;
    else return;
    tempI = campos[4].toInt(&ok);
    if(ok) min = tempI;
    else return;
    tempI = campos[5].toInt(&ok);
    if(ok) seg = tempI;
    else return;

    fecha = QDate(ano,mes,dia);
    hr = QTime(hora,min,seg);
    momento = QDateTime(fecha,hr);

    comand = QString("date -s ") + momento.toString("\"yyyy-MM-dd hh:mm:ss\"");
    status = system(comand.toStdString().c_str());
    if(status == -1){
        printf("Fallo Seteando hora desde TCP\n");
    }
}






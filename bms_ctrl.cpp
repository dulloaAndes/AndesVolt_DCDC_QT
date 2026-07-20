#include "bms_ctrl.h"
#include <QSettings>
#include <QVariant>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include "controlmaquina.h"

MENU_GENERAL_BAT::MENU_GENERAL_BAT(QObject * parent, BATERIA *bateria_pr) : LCD_MENU(parent){
    bateria = bateria_pr;
}

void MENU_GENERAL_BAT::render(){
    if(!active) return;
    lcd_enc->printfProgreso(QByteArray("VBat=")+QByteArray::number(bateria->getVBat(),'f',2)+
                            QByteArray(" IBat=")+QByteArray::number(bateria->getIbat(),'f',2)+
                            QByteArray(" Bat EOC:"),(bateria->getEstadoCarga())*ESTADO_CARGA_COEF);
}


MENU_GENERAL_BMS::MENU_GENERAL_BMS(QObject * parent, BMS *bms_pr) : LCD_MENU(parent){
    bms = bms_pr;
}

void MENU_GENERAL_BMS::render(){
    if(!active) return;
    lcd_enc->printfProgreso("BMS EOC",(bms->getEOC())*ESTADO_CARGA_COEF);
}



MENU_VCELL_BMS::MENU_VCELL_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){}

void MENU_VCELL_BMS::render(){
    QByteArray linea,relleno;
    float vcell;
    if(!active) return;

    if(bms->getExistCell(0)){
        vcell = (float)(bms->getVoltCell(0));
        linea = QByteArray("C1=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea = QByteArray("          ");
    if(bms->getExistCell(1)){
        vcell = (float)(bms->getVoltCell(1));
        linea += QByteArray("C2=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(2)){
        vcell = (float)(bms->getVoltCell(2));
        linea += QByteArray("C3=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(3)){
        vcell = (float)(bms->getVoltCell(3));
        linea += QByteArray("C4=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    relleno.fill(' ',40-linea.count());
    linea += relleno;
    if(bms->getExistCell(4)){
        vcell = (float)(bms->getVoltCell(4));
        linea += QByteArray("C5=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(5)){
        vcell = (float)(bms->getVoltCell(5));
        linea += QByteArray("C6=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(6)){
        vcell = (float)(bms->getVoltCell(6));
        linea += QByteArray("C7=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(7)){
        vcell = (float)(bms->getVoltCell(7));
        linea += QByteArray("C8=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea += QByteArray("          ");
    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}

MENU_VCELL2_BMS::MENU_VCELL2_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){}

void MENU_VCELL2_BMS::render(){
    QByteArray linea,relleno;
    float vcell;
    if(!active) return;

    if(bms->getExistCell(8)){
        vcell = (float)(bms->getVoltCell(8));
        linea = QByteArray("C9=") + QByteArray::number(vcell,'f',2)+QByteArray("V  ");
    }else linea = QByteArray("          ");
    if(bms->getExistCell(9)){
        vcell = (float)(bms->getVoltCell(9));
        linea += QByteArray("C10=") + QByteArray::number(vcell,'f',2)+QByteArray("V ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(10)){
        vcell = (float)(bms->getVoltCell(10));
        linea += QByteArray("C11=") + QByteArray::number(vcell,'f',2)+QByteArray("V ");
    }else linea += QByteArray("          ");
    if(bms->getExistCell(11)){
        vcell = (float)(bms->getVoltCell(11));
        linea += QByteArray("C12=") + QByteArray::number(vcell,'f',2)+QByteArray("V ");
    }else linea += QByteArray("          ");

    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}



MENU_TCELL_BMS::MENU_TCELL_BMS(QObject * parent,BMS* bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){}

void MENU_TCELL_BMS::render(){
    QByteArray linea,relleno;
    float vcell;
    if(!active) return;

    if(bms->getExistCell(0)){
        vcell = bms->getTemp(0);
        linea = QByteArray("T1=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea = QByteArray("         ");
    if(bms->getExistCell(1)){
        vcell = bms->getTemp(1);
        linea += QByteArray("T2=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(2)){
        vcell = bms->getTemp(2);
        linea += QByteArray("T3=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(3)){
        vcell = bms->getTemp(3);
        linea += QByteArray("T4=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");
    relleno.fill(' ',40-linea.count());
    linea += relleno;
    if(bms->getExistCell(4)){
        vcell = bms->getTemp(4);
        linea += QByteArray("T5=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(5)){
        vcell = bms->getTemp(5);
        linea += QByteArray("T6=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(6)){
        vcell = bms->getTemp(6);
        linea += QByteArray("T7=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(7)){
        vcell = bms->getTemp(7);
        linea += QByteArray("T8=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea += QByteArray("         ");

    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}

MENU_TCELL2_BMS::MENU_TCELL2_BMS(QObject * parent,BMS* bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){}

void MENU_TCELL2_BMS::render(){
    QByteArray linea,relleno;
    float vcell;
    if(!active) return;

    if(bms->getExistCell(8)){
        vcell = bms->getTemp(8);
        linea = QByteArray("T9=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C  ");
    }else linea = QByteArray("         ");
    if(bms->getExistCell(9)){
        vcell = bms->getTemp(9);
        linea += QByteArray("T10=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(10)){
        vcell = bms->getTemp(10);
        linea += QByteArray("T11=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C ");
    }else linea += QByteArray("         ");
    if(bms->getExistCell(11)){
        vcell = bms->getTemp(11);
        linea += QByteArray("T12=") + QByteArray::number(vcell,'f',0)+QByteArray("\xDF")+QByteArray("C ");
    }else linea += QByteArray("         ");

    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}



MENU_BALSTATE_BMS::MENU_BALSTATE_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){}

void MENU_BALSTATE_BMS::render(){
    QByteArray linea,nombre;
    quint32 balState;
    int i;
    if(!active) return;
    linea.clear();
    if(bms->getBalanceManual()) balState = bms->getBalance();
    else balState = bms->getDisChrStat();
    for(i=0;i<8;i++){
        if(bms->getExistCell(i)){
            nombre = QByteArray("C_")+QByteArray::number(i+1)+QByteArray("=");
            if(balState & (1<<i)){
                appendField(&linea,nombre,"BAL",(i+1)*10);
            }else{
                appendField(&linea,nombre,"---",(i+1)*10);
            }
        }else linea += QByteArray("          ");
    }

    lcd_enc->printLCD(linea,2);
}


MENU_BALSTATE2_BMS::MENU_BALSTATE2_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){}

void MENU_BALSTATE2_BMS::render(){
    QByteArray linea,nombre,relleno;
    quint32 balState;
    int i;
    if(!active) return;
    linea.clear();
    if(bms->getBalanceManual()) balState = bms->getBalance();
    else balState = bms->getDisChrStat();
    for(i=8;i<12;i++){
        if(bms->getExistCell(i)){
            nombre = QByteArray("C_")+QByteArray::number(i+1)+QByteArray("=");
            if(balState & (1<<i)){
                appendField(&linea,nombre,"BAL",(i+1)*10);
            }else{
                appendField(&linea,nombre,"---",(i+1)*10);
            }
        }else linea += QByteArray("          ");
    }
    relleno.fill(' ',80-linea.count());
    linea += relleno;

    lcd_enc->printLCD(linea,2);
}



MENU_SETCONF1_BMS::MENU_SETCONF1_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){
    setCanCaptureEvents(true);
    currentState = 0;
    currentMBal = 0;
    setStat = -1;
}

void MENU_SETCONF1_BMS::render(){
    QByteArray linea;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    if(bms->getBalanceManual()){
        appendField(&linea,"ManBalAct=","ON",20);
    }else{
        appendField(&linea,"ManBalAct=","OFF",20);
    }

    if(currentMBal){
        cursor0 = appendField(&linea,"ManBalSet=","ON",80);
    }else{
        cursor0 = appendField(&linea,"ManBalSet=","OFF",80);
    }


    if(captureEvents){
            lcd_enc->printLCDcursorAt(linea,2,cursor0);
    }else{
        lcd_enc->printLCD(linea,2);
    }

}

void MENU_SETCONF1_BMS::onNewEnc(int delta){
    if(setStat == 0){
        currentMBal += delta;
        while(currentMBal > 1) currentMBal -= 2;
        while(currentMBal < 0) currentMBal += 2;
        render();
    }
}

void MENU_SETCONF1_BMS::onNewSW(){
    if(captureEvents){
        bms->setBalanceManual(currentMBal); //indica seteo de estado
        captureEvents = false;
        setStat = -1;
        render();

    } else {
        captureEvents = true;
        setStat = 0;
        render();
    }
}


MENU_SETMANBAL_BMS::MENU_SETMANBAL_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){
    setCanCaptureEvents(true);
    setStat = -1;
}

void MENU_SETMANBAL_BMS::render(){
    QByteArray linea,nombre;
    quint32 balState, cursor[8];
    int i;
    if(!active) return;
    linea.clear();
    balState = bms->getBalance();
    for(i=0;i<8;i++){
        nombre = QByteArray("C_")+QByteArray::number(i+1)+QByteArray("=");
        if(bms->getExistCell(i)){
            if(balState & (1<<i)){
                cursor[i]=appendField(&linea,nombre,"BAL",(i+1)*10);
            }else{
                cursor[i]=appendField(&linea,nombre,"---",(i+1)*10);
            }
        }else cursor[i]=appendField(&linea," "," ",(i+1)*10);
    }

    if(captureEvents){
        if(setStat < 8){
            lcd_enc->printLCDcursorAt(linea,2,cursor[setStat]);
        }else{
            lcd_enc->printLCD(linea,2);
        }

    }else{
        lcd_enc->printLCD(linea,2);
    }
}

void MENU_SETMANBAL_BMS::onNewEnc(int delta){
    int valor;
    if(setStat < 8){
        valor = ((bms->getBalance()) >> setStat)&0x00000001;
        valor += delta;
        while(valor > 1) valor -= 2;
        while(valor < 0) valor += 2;
        if(valor){
            valor = 0x00000001 << setStat;
            bms->setBalance(bms->getBalance() | valor);
        }else{
            valor = 0x00000001 << setStat;
            valor = ~valor;
            bms->setBalance(bms->getBalance() & valor);
        }
        render();
    }
}

void MENU_SETMANBAL_BMS::onNewSW(){
    if(captureEvents){
        if(setStat < 7){
            setStat++;
            while(!bms->getExistCell(setStat)){
                setStat++;
                if(setStat >= 7){
                    setStat = 0;
                    captureEvents = false;
                    render();
                }
            }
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

MENU_SETMANBAL2_BMS::MENU_SETMANBAL2_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){
    setCanCaptureEvents(true);
    setStat = -1;
}

void MENU_SETMANBAL2_BMS::render(){
    QByteArray linea,nombre;
    quint32 balState, cursor[12];
    int i;
    if(!active) return;
    linea.clear();
    balState = bms->getBalance();
    for(i=8;i<12;i++){
        nombre = QByteArray("C_")+QByteArray::number(i+1)+QByteArray("=");
        if(bms->getExistCell(i)){
            if(balState & (1<<i)){
                cursor[i]=appendField(&linea,nombre,"BAL",(i+1-8)*10);
            }else{
                cursor[i]=appendField(&linea,nombre,"---",(i+1-8)*10);
            }
        }else cursor[i]=appendField(&linea," "," ",(i+1-8)*10);
    }

    if(captureEvents){
        if((setStat >= 8)&&(setStat < 12)){
            lcd_enc->printLCDcursorAt(linea,2,cursor[setStat]);
        }else{
            lcd_enc->printLCD(linea,2);
        }

    }else{
        lcd_enc->printLCD(linea,2);
    }
}

void MENU_SETMANBAL2_BMS::onNewEnc(int delta){
    int valor;
    if((setStat >= 8)&&(setStat < 12)){
        valor = ((bms->getBalance()) >> setStat)&0x00000001;
        valor += delta;
        while(valor > 1) valor -= 2;
        while(valor < 0) valor += 2;
        if(valor){
            valor = 0x00000001 << setStat;
            bms->setBalance(bms->getBalance() | valor);
        }else{
            valor = 0x00000001 << setStat;
            valor = ~valor;
            bms->setBalance(bms->getBalance() & valor);
        }
        render();
    }
}

void MENU_SETMANBAL2_BMS::onNewSW(){
    if(captureEvents){
        if(setStat < 12){
            setStat++;
            while(!bms->getExistCell(setStat)){
                setStat++;
                if(setStat >= 12){
                    setStat = 8;
                    captureEvents = false;
                    render();
                }
            }
            render();
        }else{
            setStat = 8;
            captureEvents = false;
            render();
        }
    } else {
        captureEvents = true;
        setStat = 8;
        render();
    }
}

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////


MENU_SETSERIALSW_BMS::MENU_SETSERIALSW_BMS(QObject * parent,BMS * bms_pr) : MENU_GENERAL_BMS(parent,bms_pr){
    setCanCaptureEvents(true);
    setStat = 0;
}

void MENU_SETSERIALSW_BMS::render(){
    QByteArray linea;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    if(bms->getSerialSwEn()){
        appendField(&linea,"CurrState=","DESACTIVADO",40);
    }else{
        appendField(&linea,"CurrState=","SW SERIAL CONECTADO",40);
    }


    switch (setStat) {
    case 0:
        cursor0 = appendField(&linea,"SettState=","DESACTIVADO",80);
        break;
    case 1:
        cursor0 = appendField(&linea,"SettState=","SW SERIAL CONECTADO",80);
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

void MENU_SETSERIALSW_BMS::onNewEnc(int delta){
    if(captureEvents){
        setStat += delta;
        while(setStat > 2) setStat = 0;
        while(setStat < 0) setStat = 2;
        render();
    }
}

void MENU_SETSERIALSW_BMS::onNewSW(){
    if(captureEvents){
        switch(setStat){
        case 0:
            bms->setSerialSwEn(false);
            break;
        case 1:
            bms->setSerialSwEn(true);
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

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////


BMS::BMS(QObject *parent, QByteArray confWord_pr, BATERIA * bateria_pr, int localIdx_pr) : QObject(parent)
{
    int i;
    int i_conf_temp1;

    bateria = bateria_pr;
    confWord = confWord_pr;
    localIdx = localIdx_pr;
    alarmFiltCount[cc_normal] = 0;
    alarmFiltCount[cc_descargada] = 0;
    alarmFiltCount[cc_cargada] = 0;
    alarmFiltCount[cc_faultOver] = 0;
    alarmFiltCount[cc_faultUnder] = 0;


    if(bateria == NULL){
        printf("ERROR EN BMS %s, BATERIA == NULL\n",confWord.data());
        exit(0);
    }

    quimica = bateria->getQuimica();

    //CONFIG BMS: 0:11111111 = 8 celdas, de la 0 a la 7 en la bateria 0
    //CONFIG BMS: 1:110101100101 = 8 celdas, en las posiciones 0-1,3,5-6,9,11 en la bateria 1
    //CONFIG BMS: 0:nnnnnnnn = 8 celdas, de la 0 a la 7 en la bateria 0, no se consideran para el calculo de voltaje general, solo para pruebas de bateria incompleta

    if(confWord.count() > 12){
        printf("ERROR EN BMS %s, mas de 12 celdas por BMS\n",confWord.data());
        exit(0);
    }
    if(confWord.count() == 0){
        printf("ERROR EN BMS %s, BMS con 0 celdas\n",confWord.data());
        exit(0);
    }

    puedeCerraCto = true;

    i_conf_temp1 = 0;
    for(i=0;i<confWord.count();i++){
        if(confWord[i] == '1'){
            i_conf_temp1++;
            existCell.append(true);
            inlineCell.append(true);
        }else if(confWord[i] == 'n'){
            i_conf_temp1++;
            existCell.append(true);
            inlineCell.append(false);
            puedeCerraCto = false;
        }else{
            existCell.append(false);
            inlineCell.append(false);
        }
        TempRawCell.append(0);
        TempCell.append(25.0);
        if(quimica == "L"){
            VoltRawCell.append(32000);
            VoltCell.append(3.2);
        }else if(quimica == "N"){
            VoltRawCell.append(37000);
            VoltCell.append(3.7);
        }
    }
    for(i=confWord.count();i<12;i++){
        existCell.append(false);
        inlineCell.append(false);
    }


    cellCount = i_conf_temp1;
    if(cellCount < 4){
        printf("ERROR EN BMS %s, BMS con menos de 4 celdas\n",confWord.data());
        exit(0);
    }
    TermistorSet = 0;
    DisChrSet = 7;
    DisChrStat = 0x00;
    pec_volt_score = MAX_VOLT_SCORE; //para partir bien!!!
    if(quimica == "L"){
        UnderVoltSet = 1562; // 2.5V
        OvrVoltSet = 2313; // 3.7V
    }else if(quimica == "N"){
        OvrVoltSet = 2688; // 4.3V
        UnderVoltSet = 1812; // 2.9V
    }
    balance = 0;
    balance_manual = 0;

    Vref = 3.0;

    MaxCell = 100.0;
    MinCell = 0.0;
    AveCell = 0.0;
    Vtotal = 0.0;
    Vtotal_effectivo = 0.0;
    estadoCeldas = cc_normal;

    estado_caraga_bat = 50.0;

    menu_list = new QList<MENU_GENERAL_BMS *>;
    menu_list->clear();

    IBat = 0.0;

    serialSwStatus = 0x80;

}


void BMS::setSerialSwEn(bool val){
    if(val){        
        if(puedeCerraCto)
            serialSwStatus = 0x00;
        else
            serialSwStatus = 0x80; //no cierra el cto con otras baterias ya que esta en pruebas y debe estar desconectada
    }else{
        serialSwStatus = 0x80;
    }
}


MENU_GENERAL_BMS * BMS::setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo, int bms_idx){
    bool check1_8;
    bool check9_12;
    int i;

    menu_general_bms = new MENU_GENERAL_BMS(this,this);
    if(bms_idx == -1) menu_general_bms->setNombre("BMS");
    else{
        menu_general_bms->setNombre(QString("BMS_")+QString::number(bms_idx+1));
    }
    menu_general_bms->setActive(false);
    menu_general_bms->setLCD_ENC(pr_lcd_enc);
    menu_general_bms->setTaita(taita);
    menu_list->append(menu_general_bms);

    check1_8 = false;
    for(i=0;i<8;i++){
        if(i<existCell.count()){
            if(existCell[i]) check1_8 = true;
        }
    }
    check9_12 = false;
    for(i=8;i<12;i++){
        if(i<existCell.count()){
            if(existCell[i]) check9_12 = true;
        }
    }

    if(check1_8){
        menu_vcell_bms = new MENU_VCELL_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_vcell_bms,"CellVolt[1-8]");
    }
    if(check9_12){
        menu_vcell2_bms = new MENU_VCELL2_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_vcell2_bms,"CellVolt[9-12]");
    }

    if(check1_8){
        menu_tcell_bms = new MENU_TCELL_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_tcell_bms,"CellTemp[1-8]");
    }
    if(check9_12){
        menu_tcell2_bms = new MENU_TCELL2_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_tcell2_bms,"CellTemp[9-12]");
    }

    if(check1_8){
        menu_balstate_bms = new MENU_BALSTATE_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_balstate_bms,"Balance[1-8]");
    }
    if(check9_12){
        menu_balstate2_bms = new MENU_BALSTATE2_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_balstate2_bms,"Balance[1-8]");
    }

    if(modo != "debug") return menu_general_bms;


    menu_setconf1_bms = new MENU_SETCONF1_BMS(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setconf1_bms,"Configuracion");

    if(check1_8){
        menu_setmanbal_bms = new MENU_SETMANBAL_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_setmanbal_bms,"BalMan[1-8]");
    }
    if(check9_12){
        menu_setmanbal2_bms = new MENU_SETMANBAL2_BMS(this,this);
        appendMenu(pr_lcd_enc,taita,menu_setmanbal2_bms,"BalMan[9-12]");
    }

    menu_setserialsw_bms = new MENU_SETSERIALSW_BMS(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setserialsw_bms,"Switch Serial");

    return menu_general_bms;
}



void BMS::appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_BMS * menu, QString nombre){
    menu->setNombre(nombre);
    menu->setActive(false);
    menu->setLCD_ENC(pr_lcd_enc);
    menu->setTaita(taita);
    menu_list->append(menu);
    menu_general_bms->addToMenu(menu);
}

void BMS::updateMenus(){
    int menu_idx;
    LCD_MENU * menu;
    for(menu_idx = 0; menu_idx < menu_list->count();menu_idx++){
        menu = menu_list->at(menu_idx);
        menu->on_update();
    }
}

void BMS::updateValores(){
    int i;
    float temp,temp_max,temp_min,temp_ave,Vtot_ef;
    temp_max = 0.0;
    temp_min = 100.0;
    temp_ave = 0.0;
    Vtot_ef = 0.0;

    for(i=0;i<VoltRawCell.count();i++){
        if(!existCell[i]) continue;
        temp = (float)VoltRawCell[i];
        temp /= 10000.0;
        VoltCell[i] = 0.5*VoltCell[i] + 0.5*temp;               
        temp_ave += VoltCell[i];//temp;
        if(inlineCell[i]) Vtot_ef+= temp;        
        if(temp_max < temp) temp_max = temp;
        if(temp_min > temp) temp_min = temp;
    }
    Vtotal = temp_ave;
    Vtotal_effectivo = Vtot_ef;
    temp_ave /= (float)cellCount;
    AveCell = temp_ave;

    for(i=0;i<VoltRawCell.count();i++){
        if(!existCell[i]) continue;

        if(temp_max < VoltCell[i]) temp_max = VoltCell[i];
        if(temp_min > VoltCell[i]) temp_min = VoltCell[i];
    }

#ifdef PICHICATA_MEULIN
    MaxCell = AveCell+0.005;
    MinCell = AveCell-0.005;
#else
    MaxCell = temp_max;
    MinCell = temp_min;
#endif
    cell_calcTemp();

    estadoCeldas = cell_checkState();
    estado_caraga_bat = cell_estadoCarga();

}

int BMS::getCellCountEff(){
    int i,cuenta;
    cuenta = 0;
    for(i=0;i<VoltRawCell.count();i++){
        if(inlineCell[i]) cuenta++;
    }
    return cuenta;
}


#define MAX_ALARM_FILT_COUNT        (100)


t_cell_states BMS::cell_checkState(void){
    bool descargada = false;
    bool cargada = false;

    if(quimica == "L"){
        if(MaxCell > ABS_MAX_VOLT_POR_CELL_LIFE){
            if(MaxCell < IMPOSIBLE_MAX_VOLT_POR_CELL_LIFE){ //esto es por que en el balance manual salta el voltaje como alto                
                alarmFiltCount[cc_faultOver]++;
                if(alarmFiltCount[cc_faultOver] > MAX_ALARM_FILT_COUNT){
                    emit overVolt();
                    alarmFiltCount[cc_faultOver] = MAX_ALARM_FILT_COUNT;
                    return cc_faultOver;
                }
            }
        }else{
            alarmFiltCount[cc_faultOver]--;
            if(alarmFiltCount[cc_faultOver] < 0) alarmFiltCount[cc_faultOver] = 0;
        }
        if(MinCell < ABS_MIN_VOLT_POR_CELL_LIFE){
            alarmFiltCount[cc_faultUnder]++;
            if(alarmFiltCount[cc_faultUnder] > MAX_ALARM_FILT_COUNT){
                alarmFiltCount[cc_faultUnder] = MAX_ALARM_FILT_COUNT;
                emit underVolt();
                return cc_faultUnder;
            }
        }else{
            alarmFiltCount[cc_faultUnder]--;
            if(alarmFiltCount[cc_faultUnder] < 0) alarmFiltCount[cc_faultUnder] = 0;
        }
        if(MaxCell > MAX_VOLT_POR_CELL_LIFE) cargada = true;
        if(MinCell < MIN_VOLT_POR_CELL_LIFE) descargada = true;
    }else if(quimica == "N"){
        if(MaxCell > ABS_MAX_VOLT_POR_CELL_NMC){
            if(MaxCell < IMPOSIBLE_MAX_VOLT_POR_CELL_NMC){ //esto es por que en el balance manual salta el voltaje como alto
                alarmFiltCount[cc_faultOver]++;
                if(alarmFiltCount[cc_faultOver] > MAX_ALARM_FILT_COUNT){
                    alarmFiltCount[cc_faultOver] = MAX_ALARM_FILT_COUNT;
                    emit overVolt();
                    return cc_faultOver;
                }
            }
        }else{
            alarmFiltCount[cc_faultOver]--;
            if(alarmFiltCount[cc_faultOver] < 0) alarmFiltCount[cc_faultOver] = 0;
        }
        if(MinCell < ABS_MIN_VOLT_POR_CELL_NMC){
            alarmFiltCount[cc_faultUnder]++;
            if(alarmFiltCount[cc_faultUnder] > MAX_ALARM_FILT_COUNT){
                alarmFiltCount[cc_faultUnder] = MAX_ALARM_FILT_COUNT;
                emit underVolt();//no se por que esto no estaba 20210404
                return cc_faultUnder;
            }
        }else{
            alarmFiltCount[cc_faultUnder]--;
            if(alarmFiltCount[cc_faultUnder] < 0) alarmFiltCount[cc_faultUnder] = 0;
        }
        if(MaxCell > MAX_VOLT_POR_CELL_NMC) cargada = true;
        if(MinCell < MIN_VOLT_POR_CELL_NMC) descargada = true;
    }
    if(descargada){
        alarmFiltCount[cc_descargada]++;
        if(alarmFiltCount[cc_descargada] > MAX_ALARM_FILT_COUNT){
            alarmFiltCount[cc_descargada] = MAX_ALARM_FILT_COUNT;
            emit bmsDescargado();
            return cc_descargada;
        }
    }else{
        alarmFiltCount[cc_descargada]--;
        if(alarmFiltCount[cc_descargada] < 0) alarmFiltCount[cc_descargada] = 0;
    }
    if(cargada){
        alarmFiltCount[cc_cargada]++;
        if(alarmFiltCount[cc_cargada] > MAX_ALARM_FILT_COUNT){
            alarmFiltCount[cc_cargada] = MAX_ALARM_FILT_COUNT;
            emit bmsCargado();
            return cc_cargada;
        }
    }else{
        alarmFiltCount[cc_cargada]--;
        if(alarmFiltCount[cc_cargada] < 0) alarmFiltCount[cc_cargada] = 0;
    }

    return cc_normal;
}


void BMS::nextTermistor(){
    TermistorSet++;
    if(TermistorSet > 7) TermistorSet=0;
}


#define COEF_REF        (1.0/10000.0)
#define TERM_R_REF		(6200.0)
#define R0_TERM		(10000.0)
void BMS::cell_calcTemp(){
    float aux,rel,raw,aux2;
    int auxi;

    raw = (float)(TempRawCell[TermistorSet]);


    rel = raw *COEF_REF;
    rel /= Vref;

    aux = TERM_R_REF*(1.0-rel)/rel;

    //en proyecto ISLAS no van estas resistencias
    //aux -= 100.0; // 2x 49.9 en serie

    if(aux < 10.0){
        TempCell[TermistorSet] = -80.0;
        return;
    }

    rel = aux/R0_TERM;
    if(rel < 1.0){
        auxi = (int)(rel*200.0);
        aux2 = (float)tablaTempMenor1(auxi);

    }else{
        auxi = (int)(rel*rel*10.0);
        aux2 = (float)tablaTempMayor1(auxi);
    }

    TempCell[TermistorSet] = 0.9*TempCell[TermistorSet] + 0.1*aux2;

    if(TempCell[TermistorSet] > MAX_TEMP_PER_CELL) emit overTemp();
}


void BMS::setRawRef(quint16 val){
    raw_VREF = val;
    Vref = (float)raw_VREF;
    Vref *= COEF_REF;
}




void BMS::setRawVolt(int cell, quint16 valor){
    if(cell >= VoltRawCell.count()) return;
    VoltRawCell[cell] = valor;
}

void BMS::getConfData(quint8 * data){
    quint16 temp;

    temp = (quint8)(TermistorSet);
    temp <<= 3;
    data[0] = temp | 0x44 | serialSwStatus;// Addr Mux Temp y mantiene la referencia encendida
    data[1] = (quint8)(UnderVoltSet & 0x00FF);
    data[2] = (quint8)((UnderVoltSet >> 8) & 0x000F);
    data[2] |= (quint8)((OvrVoltSet << 4) & 0x00F0);
    data[3] = (quint8)((OvrVoltSet >> 4) & 0x00FF);
    data[4] = (quint8)(DisChrStat & 0x00FF);
    data[5] = (quint8)((DisChrStat >> 8) & 0x000F);
    data[5] |= (quint8)((DisChrSet << 4) & 0x00F0);
}

void BMS::incScore(){
    pec_volt_score += 10;
    if(pec_volt_score > MAX_VOLT_SCORE){
        pec_volt_score = MAX_VOLT_SCORE;
    }
}

void BMS::decScore(){
    pec_volt_score--;
    if(pec_volt_score < MIN_VOLT_SCORE){
        pec_volt_score = MIN_VOLT_SCORE;
    }
}


float BMS::cell_estadoCarga(){

    if(IBat < -1.0){
        return cell_estadoCarga_C();
    }else if(IBat > 1.0){
        return cell_estadoCarga_D();
    }

    return cell_estadoCarga_M();
}


float BMS::cell_estadoCarga_D(){
    float Carga_V;
    float VCell_F;

    VCell_F = AveCell;

    if(quimica == "L"){
        if(VCell_F > CELL_V1_LIFE_D){
            Carga_V = 100.0;
        }else if(VCell_F > CELL_V2_LIFE_D){
            Carga_V = (VCell_F - CELL_V2_LIFE_D)/(CELL_V1_LIFE_D - CELL_V2_LIFE_D)*(CELL_C1_LIFE_D - CELL_C2_LIFE_D) + CELL_C2_LIFE_D;
        }else if(VCell_F > CELL_V3_LIFE_D){
            Carga_V = (VCell_F - CELL_V3_LIFE_D)/(CELL_V2_LIFE_D - CELL_V3_LIFE_D)*(CELL_C2_LIFE_D - CELL_C3_LIFE_D) + CELL_C3_LIFE_D;
        }else if(VCell_F > CELL_V4_LIFE_D){
            Carga_V = (VCell_F - CELL_V4_LIFE_D)/(CELL_V3_LIFE_D - CELL_V4_LIFE_D)*(CELL_C3_LIFE_D - CELL_C4_LIFE_D) + CELL_C4_LIFE_D;
        }else if(VCell_F > CELL_V5_LIFE_D){
            Carga_V = (VCell_F - CELL_V5_LIFE_D)/(CELL_V4_LIFE_D - CELL_V5_LIFE_D)*(CELL_C4_LIFE_D - CELL_C5_LIFE_D) + CELL_C5_LIFE_D;
        }else if(VCell_F > CELL_V6_LIFE_D){
            Carga_V = (VCell_F - CELL_V6_LIFE_D)/(CELL_V5_LIFE_D - CELL_V6_LIFE_D)*(CELL_C5_LIFE_D - CELL_C6_LIFE_D) + CELL_C6_LIFE_D;
        }else if(VCell_F > CELL_V7_LIFE_D){
            Carga_V = (VCell_F - CELL_V7_LIFE_D)/(CELL_V6_LIFE_D - CELL_V7_LIFE_D)*(CELL_C6_LIFE_D - CELL_C7_LIFE_D) + CELL_C7_LIFE_D;
        }else{
            Carga_V = 0.0;
        }
    }else if(quimica == "N"){
        if(VCell_F > CELL_V1_NMC_D){
            Carga_V = 100.0;
        }else if(VCell_F > CELL_V2_NMC_D){
            Carga_V = (VCell_F - CELL_V2_NMC_D)/(CELL_V1_NMC_D - CELL_V2_NMC_D)*(CELL_C1_NMC_D - CELL_C2_NMC_D) + CELL_C2_NMC_D;
        }else if(VCell_F > CELL_V3_NMC_D){
            Carga_V = (VCell_F - CELL_V3_NMC_D)/(CELL_V2_NMC_D - CELL_V3_NMC_D)*(CELL_C2_NMC_D - CELL_C3_NMC_D) + CELL_C3_NMC_D;
        }else if(VCell_F > CELL_V4_NMC_D){
            Carga_V = (VCell_F - CELL_V4_NMC_D)/(CELL_V3_NMC_D - CELL_V4_NMC_D)*(CELL_C3_NMC_D - CELL_C4_NMC_D) + CELL_C4_NMC_D;
        }else if(VCell_F > CELL_V5_NMC_D){
            Carga_V = (VCell_F - CELL_V5_NMC_D)/(CELL_V4_NMC_D - CELL_V5_NMC_D)*(CELL_C4_NMC_D - CELL_C5_NMC_D) + CELL_C5_NMC_D;
        }else if(VCell_F > CELL_V6_NMC_D){
            Carga_V = (VCell_F - CELL_V6_NMC_D)/(CELL_V5_NMC_D - CELL_V6_NMC_D)*(CELL_C5_NMC_D - CELL_C6_NMC_D) + CELL_C6_NMC_D;
        }else if(VCell_F > CELL_V7_NMC_D){
            Carga_V = (VCell_F - CELL_V7_NMC_D)/(CELL_V6_NMC_D - CELL_V7_NMC_D)*(CELL_C6_NMC_D - CELL_C7_NMC_D) + CELL_C7_NMC_D;
        }else{
            Carga_V = 0.0;
        }
    }

    return (Carga_V);
}


float BMS::cell_estadoCarga_C(){
    float Carga_V;
    float VCell_F;

    VCell_F = AveCell;

    if(quimica == "L"){
        if(VCell_F > CELL_V1_LIFE_C){
            Carga_V = 100.0;
        }else if(VCell_F > CELL_V2_LIFE_C){
            Carga_V = (VCell_F - CELL_V2_LIFE_C)/(CELL_V1_LIFE_C - CELL_V2_LIFE_C)*(CELL_C1_LIFE_C - CELL_C2_LIFE_C) + CELL_C2_LIFE_C;
        }else if(VCell_F > CELL_V3_LIFE_C){
            Carga_V = (VCell_F - CELL_V3_LIFE_C)/(CELL_V2_LIFE_C - CELL_V3_LIFE_C)*(CELL_C2_LIFE_C - CELL_C3_LIFE_C) + CELL_C3_LIFE_C;
        }else if(VCell_F > CELL_V4_LIFE_C){
            Carga_V = (VCell_F - CELL_V4_LIFE_C)/(CELL_V3_LIFE_C - CELL_V4_LIFE_C)*(CELL_C3_LIFE_C - CELL_C4_LIFE_C) + CELL_C4_LIFE_C;
        }else if(VCell_F > CELL_V5_LIFE_C){
            Carga_V = (VCell_F - CELL_V5_LIFE_C)/(CELL_V4_LIFE_C - CELL_V5_LIFE_C)*(CELL_C4_LIFE_C - CELL_C5_LIFE_C) + CELL_C5_LIFE_C;
        }else if(VCell_F > CELL_V6_LIFE_C){
            Carga_V = (VCell_F - CELL_V6_LIFE_C)/(CELL_V5_LIFE_C - CELL_V6_LIFE_C)*(CELL_C5_LIFE_C - CELL_C6_LIFE_C) + CELL_C6_LIFE_C;
        }else{
            Carga_V = 0.0;
        }
    }else if(quimica == "N"){
        if(VCell_F > CELL_V1_NMC_C){
            Carga_V = 100.0;
        }else if(VCell_F > CELL_V2_NMC_C){
            Carga_V = (VCell_F - CELL_V2_NMC_C)/(CELL_V1_NMC_C - CELL_V2_NMC_C)*(CELL_C1_NMC_C - CELL_C2_NMC_C) + CELL_C2_NMC_C;
        }else if(VCell_F > CELL_V3_NMC_C){
            Carga_V = (VCell_F - CELL_V3_NMC_C)/(CELL_V2_NMC_C - CELL_V3_NMC_C)*(CELL_C2_NMC_C - CELL_C3_NMC_C) + CELL_C3_NMC_C;
        }else if(VCell_F > CELL_V4_NMC_C){
            Carga_V = (VCell_F - CELL_V4_NMC_C)/(CELL_V3_NMC_C - CELL_V4_NMC_C)*(CELL_C3_NMC_C - CELL_C4_NMC_C) + CELL_C4_NMC_C;
        }else if(VCell_F > CELL_V5_NMC_C){
            Carga_V = (VCell_F - CELL_V5_NMC_C)/(CELL_V4_NMC_C - CELL_V5_NMC_C)*(CELL_C4_NMC_C - CELL_C5_NMC_C) + CELL_C5_NMC_C;
        }else if(VCell_F > CELL_V6_NMC_C){
            Carga_V = (VCell_F - CELL_V6_NMC_C)/(CELL_V5_NMC_C - CELL_V6_NMC_C)*(CELL_C5_NMC_C - CELL_C6_NMC_C) + CELL_C6_NMC_C;
        }else{
            Carga_V = 0.0;
        }
    }

    return (Carga_V);
}


float BMS::cell_estadoCarga_M(){
    float Carga_V;
    float VCell_F;

    VCell_F = AveCell;

    if(quimica == "L"){
        if(VCell_F > CELL_V1_LIFE_M){
            Carga_V = 100.0;
        }else if(VCell_F > CELL_V2_LIFE_M){
            Carga_V = (VCell_F - CELL_V2_LIFE_M)/(CELL_V1_LIFE_M - CELL_V2_LIFE_M)*(CELL_C1_LIFE_M - CELL_C2_LIFE_M) + CELL_C2_LIFE_M;
        }else if(VCell_F > CELL_V3_LIFE_M){
            Carga_V = (VCell_F - CELL_V3_LIFE_M)/(CELL_V2_LIFE_M - CELL_V3_LIFE_M)*(CELL_C2_LIFE_M - CELL_C3_LIFE_M) + CELL_C3_LIFE_M;
        }else if(VCell_F > CELL_V4_LIFE_M){
            Carga_V = (VCell_F - CELL_V4_LIFE_M)/(CELL_V3_LIFE_M - CELL_V4_LIFE_M)*(CELL_C3_LIFE_M - CELL_C4_LIFE_M) + CELL_C4_LIFE_M;
        }else if(VCell_F > CELL_V5_LIFE_M){
            Carga_V = (VCell_F - CELL_V5_LIFE_M)/(CELL_V4_LIFE_M - CELL_V5_LIFE_M)*(CELL_C4_LIFE_M - CELL_C5_LIFE_M) + CELL_C5_LIFE_M;
        }else if(VCell_F > CELL_V6_LIFE_M){
            Carga_V = (VCell_F - CELL_V6_LIFE_M)/(CELL_V5_LIFE_M - CELL_V6_LIFE_M)*(CELL_C5_LIFE_M - CELL_C6_LIFE_M) + CELL_C6_LIFE_M;
        }else if(VCell_F > CELL_V7_LIFE_M){
            Carga_V = (VCell_F - CELL_V7_LIFE_M)/(CELL_V6_LIFE_M - CELL_V7_LIFE_M)*(CELL_C6_LIFE_M - CELL_C7_LIFE_M) + CELL_C7_LIFE_M;
        }else if(VCell_F > CELL_V8_LIFE_M){
            Carga_V = (VCell_F - CELL_V8_LIFE_M)/(CELL_V7_LIFE_M - CELL_V8_LIFE_M)*(CELL_C7_LIFE_M - CELL_C8_LIFE_M) + CELL_C8_LIFE_M;
        }else{
            Carga_V = 0.0;
        }
    }else if(quimica == "N"){
        if(VCell_F > CELL_V1_NMC_M){
            Carga_V = 100.0;
        }else if(VCell_F > CELL_V2_NMC_M){
            Carga_V = (VCell_F - CELL_V2_NMC_M)/(CELL_V1_NMC_M - CELL_V2_NMC_M)*(CELL_C1_NMC_M - CELL_C2_NMC_M) + CELL_C2_NMC_M;
        }else if(VCell_F > CELL_V3_NMC_M){
            Carga_V = (VCell_F - CELL_V3_NMC_M)/(CELL_V2_NMC_M - CELL_V3_NMC_M)*(CELL_C2_NMC_M - CELL_C3_NMC_M) + CELL_C3_NMC_M;
        }else if(VCell_F > CELL_V4_NMC_M){
            Carga_V = (VCell_F - CELL_V4_NMC_M)/(CELL_V3_NMC_M - CELL_V4_NMC_M)*(CELL_C3_NMC_M - CELL_C4_NMC_M) + CELL_C4_NMC_M;
        }else if(VCell_F > CELL_V5_NMC_M){
            Carga_V = (VCell_F - CELL_V5_NMC_M)/(CELL_V4_NMC_M - CELL_V5_NMC_M)*(CELL_C4_NMC_M - CELL_C5_NMC_M) + CELL_C5_NMC_M;
        }else if(VCell_F > CELL_V6_NMC_M){
            Carga_V = (VCell_F - CELL_V6_NMC_M)/(CELL_V5_NMC_M - CELL_V6_NMC_M)*(CELL_C5_NMC_M - CELL_C6_NMC_M) + CELL_C6_NMC_M;
        }else if(VCell_F > CELL_V7_NMC_M){
            Carga_V = (VCell_F - CELL_V7_NMC_M)/(CELL_V6_NMC_M - CELL_V7_NMC_M)*(CELL_C6_NMC_M - CELL_C7_NMC_M) + CELL_C7_NMC_M;
        }else if(VCell_F > CELL_V8_NMC_M){
            Carga_V = (VCell_F - CELL_V8_NMC_M)/(CELL_V7_NMC_M - CELL_V8_NMC_M)*(CELL_C7_NMC_M - CELL_C8_NMC_M) + CELL_C8_NMC_M;
        }else{
            Carga_V = 0.0;
        }
    }

    return (Carga_V);
}


QByteArray BMS::printStatus(){
    QByteArray linea,puntoComa;
    int i;

    puntoComa = QByteArray(";");

    linea.clear();

    for(i=0;i<VoltCell.count();i++){
        if(existCell[i])
            linea += QByteArray::number(VoltCell[i],'f',3) + puntoComa;
        else
            linea += QByteArray("XXXXX") + puntoComa;
    }
    for(i=0;i<TempCell.count();i++){
        if(existCell[i])
            linea += QByteArray::number(TempCell[i],'f',1) + puntoComa;
        else
            linea += QByteArray("XXXX") + puntoComa;
    }
    linea += QByteArray::number(Vtotal,'f',2) + puntoComa;
    linea += QByteArray::number(Vref,'f',2) + puntoComa;
    linea += QByteArray::number(estado_caraga_bat,'f',2) + puntoComa;
    linea += QByteArray::number(DisChrStat,16).toUpper() + puntoComa;
    linea += QByteArray::number(DisChrSet,16).toUpper() + puntoComa;
    linea += QByteArray::number(OvrVoltStat) + puntoComa;
    linea += QByteArray::number(OvrVoltSet) + puntoComa;
    linea += QByteArray::number(UnderVoltStat) + puntoComa;
    linea += QByteArray::number(UnderVoltSet) + puntoComa;
    linea += QByteArray::number(MaxCell,'f',3) + puntoComa;
    linea += QByteArray::number(MinCell,'f',3) + puntoComa;
    linea += QByteArray::number(AveCell,'f',3) + puntoComa;
    linea += QByteArray::number(pec_volt_score)+ puntoComa;
    linea += QByteArray::number(estadoCeldas);

    return linea;
}

void BMS::logBms(int bms_idx,QByteArray modo){
    QByteArray linea,puntoComa;

    linea = printStatus();

    if(modo=="debug"){
        puntoComa = QByteArray("DBG_BM")+QByteArray::number(bms_idx+1);
    }else{
        puntoComa = QByteArray("BM")+QByteArray::number(bms_idx+1);
    }
    emit append2Log(puntoComa,linea);
}



BATERIA::BATERIA(QObject *parent, volatile quint32 * mem_point_integ_offset, QByteArray confWord_pr, QString ruta_curr_integ_pr) : QObject(parent)
{
    int i;
    QList<QByteArray> parametros;
    bool ok;

    mem_point_integ = mem_point_integ_offset;

    confWord = confWord_pr;
    //CONFIG BATERIAS: L_4_6.0 = Bateria de celdas de Life de 4 pilas de 6.0 Ah
    //CONFIG BATERIAS: N_16_2.5 = Bateria de celdas de NMC de 16 pilas de 2.5 Ah
    parametros = confWord.split('_');
    if(parametros.count() != 3){
        printf("ERROR EN BAT %s, faltan parametros\n",confWord.data());
        exit(0);
    }
    quimica = parametros[0];
    if((quimica != "L")&&(quimica != "N")){
        printf("ERROR EN BAT %s, quimica no soportada\n",confWord.data());
        exit(0);
    }
    unidadesPorCelda = parametros[1].toInt(&ok);
    if(!ok){
        printf("ERROR EN BAT %s, cantidad de pilas no entero\n",confWord.data());
        exit(0);
    }
    capacidadPorUnidad = parametros[2].toFloat(&ok);
    if(!ok){
        printf("ERROR EN BAT %s, capacidad de pilas no flotante\n",confWord.data());
        exit(0);
    }

    Ibat = 0.0;
    VBat = 330.0;
    MaxCell = 3.4;
    MinCell = 3.4;
    AveCell = 3.4;
    estado_caraga_bat = 0.0;
    integVal = 0;
/*
    ///Desde el proyecto Enel que no se por que el 100MHz/2^25 no funciona
    /// y se debe reemplazar por un 4.0. De ahi sale el coeficiente de ajuste
    /// CORRECION_INTEGRADOR=0.77 de IKPP
    max_curr_integ = (quint32)(((float)unidadesPorCelda)*capacidadPorUnidad*1000.0*3600.0*4.0);
*/


    //se ajusta lo anterior a x 2.0 debido a la disminucion de frecuenca del bus a 50MHz
    max_curr_integ = (quint32)(((float)unidadesPorCelda)*capacidadPorUnidad*1000.0*3600.0*2.0);

    secure_bat_delta = max_curr_integ/100; //1%
    real_max_curr_integ = max_curr_integ;
    real_max_curr_integ -= secure_bat_delta;
    real_min_curr_integ = secure_bat_delta;
    ruta_curr_integ = ruta_curr_integ_pr;

    INTEG_CTRL = 0x80000001;
    INTEG_INIT = 0x00000000;
    INTEG_I1VA = 0x00000000;
    INTEG_I2VA = 0x00000000;

    integ_eoc_en = false;

    menu_list = new QList<LCD_MENU *>;
    menu_list->clear();
    restCount = 0;

    contadorUpdateAve = 100;
    globalAve = 3.3;
    globalMinimo = 3.3;


    timer_rest = new QTimer(this);
    timer_rest->setSingleShot(false);
    timer_rest->setInterval(1000); //100ms
    connect(timer_rest,SIGNAL(timeout()),this,SLOT(on_timeoutRest()));
    timer_rest->start();
}

MENU_GENERAL_BAT * BATERIA::setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo,int bms_idx){
    int i;
    MENU_GENERAL_BMS * menuBms;

    menu_general_bat = new MENU_GENERAL_BAT(this,this);
    if(bms_idx == -1) menu_general_bat->setNombre("BATTERY");
    else{
        menu_general_bat->setNombre(QString("BATTERY_")+QString::number(bms_idx+1));
    }
    menu_general_bat->setActive(false);
    menu_general_bat->setLCD_ENC(pr_lcd_enc);
    menu_general_bat->setTaita(taita);
    menu_list->append(menu_general_bat);

    for(i=0;i<bmss.count();i++){
        menuBms = bmss[i]->setLcd(pr_lcd_enc,taita,modo,i);
        menu_general_bat->addToMenu(menuBms);
        menu_list->append(menuBms);
        //printf("agregando en bat %d el bms %d al menu\n",bms_idx,i);
    }

    return menu_general_bat;
}

void BATERIA::updateMenus(){
    int menu_idx;
    LCD_MENU * menu;
    for(menu_idx = 0; menu_idx < menu_list->count();menu_idx++){
        menu = menu_list->at(menu_idx);
        menu->on_update();
    }
}

void BATERIA::appendBms(BMS *bms){
    bmss.append(bms);
    connect(bms,SIGNAL(overTemp()),this,SLOT(overTempHub()));
#ifndef TEST_PIN_CUETE_BALANCE
#ifndef PICHICATA_MEULIN
    connect(bms,SIGNAL(overVolt()),this,SLOT(overVoltHub()));
    connect(bms,SIGNAL(underVolt()),this,SLOT(underVoltHub()));
#endif
#endif
    connect(bms,SIGNAL(bmsDescargado()),this,SLOT(batDescargadoHub()));
    connect(bms,SIGNAL(bmsCargado()),this,SLOT(batCargadaHub()));
}

quint32 balance_count = 0;

void BATERIA::updateValores(){
    float MaxCell_I;
    float MinCell_I;
    float AveCell_I;
    float VBat_I;
    int i;
/*
// mejor hacer estos calculos con mediciones sin balanceador activo para evitar el problema de pines cueteados en tarjeta E
    MaxCell_I = -10.0;
    MinCell_I = 10.0;
    AveCell_I = 0.0;
    VBat_I = 0.0;

    for(i=0;i<bmss.count();i++){
        if(MaxCell_I < bmss[i]->getMax()) MaxCell_I = bmss[i]->getMax();
        if(MinCell_I > bmss[i]->getMin()) MinCell_I = bmss[i]->getMin();
        AveCell_I += bmss[i]->getVAve();
        VBat_I += bmss[i]->getVTotalEff();
    }
    MaxCell = MaxCell_I;
    MinCell = MinCell_I;
    AveCell = AveCell_I/((float)bmss.count());
    VBat = VBat_I;
    */

    eoc_preProcess();

    balance_count++;
    if((balance_count > 1000)&&(balance_count < 1050)){
        cell_balance_stop(); //detiene el balance para hacer buenas mediciones
    }else if(balance_count > 1050){

#ifndef SIN_BALANCE
  ///Problema En COLDITA, parece que el pinde medicion esta pegado al del gate de balance
  /// se detiene balance para ver si funciona 2022-02-22


        cell_balance(); //recalcula nuevamente el balanace por unica vez

#endif
        balance_count=0; //comienza denuevo

        MaxCell_I = -10.0;
        MinCell_I = 10.0;
        AveCell_I = 0.0;
        VBat_I = 0.0;

        for(i=0;i<bmss.count();i++){
            if(MaxCell_I < bmss[i]->getMax()) MaxCell_I = bmss[i]->getMax();
            if(MinCell_I > bmss[i]->getMin()) MinCell_I = bmss[i]->getMin();
            AveCell_I += bmss[i]->getVAve();
            VBat_I += bmss[i]->getVTotalEff();
        }
        MaxCell = MaxCell_I;
        MinCell = MinCell_I;
        AveCell = AveCell_I/((float)bmss.count());
        VBat = VBat_I;
        getEstadoBat();

    }
 //   getEstadoBat();
}

quint32 raya_count = 0;

void BATERIA::eoc_preProcess(){
    QString no_serie;

    float Vmax,Vmin;
    float teo_curr_integ;
    int i;
    QSettings setting(QString("/home/root/tvb_20.ini"),QSettings::IniFormat);
    bool ok;
    quint32 curr_integ;
    float eoc_integ;
    float eoc_bmss;
    qint32 i_val;
    float peso_dinamico;

    //aun no comience con estos calculos
    if(!integ_eoc_en){
        raya_count++;
        printf("_");
        if(!(raya_count%30)){
            printf("\n");
        }
        return;
    }else{
        if(raya_count != 0){
            raya_count = 0;
            printf("\n");
        }
    }

    Vmax = 0.0;
    Vmin = 5.5;
    eoc_bmss = 0.0;
    for(i=0;i<bmss.count();i++){
        if(Vmax < bmss[i]->getMax()) Vmax = bmss[i]->getMax();
        if(Vmin > bmss[i]->getMin()) Vmin = bmss[i]->getMin();
        eoc_bmss += bmss[i]->getEOC();
    }
    eoc_bmss /= (float)bmss.count();

    teo_curr_integ = (float)max_curr_integ * (eoc_bmss/100.0);

    if(INTEG_CTRL == 0x80000001){
        if(INTEG_INIT == 0){//iniciando acumulador, primera pasada
            if(setting.value(ruta_curr_integ)!=QVariant()){ // busca el ultimo setting
                curr_integ = setting.value(ruta_curr_integ).toUInt(&ok);
                if(ok){ //si el registro esta ok
                    INTEG_INIT = curr_integ;
                    //printf("Integrador Init %d valor %d\n",bms_idx,curr_integ);
                    emit append2Log("BAT",ruta_curr_integ.toLatin1()+QByteArray(" Integrador Init valor ")+QByteArray::number(curr_integ));
                }else{//sino inicia con el valor teorico
                    INTEG_INIT = (quint32)teo_curr_integ;
                    //printf("Valor guardado no es entero. Integrador %d usa valor teorico %d\n",bms_idx,(quint32)teo_curr_integ);
                    emit append2Log("BAT",ruta_curr_integ.toLatin1()+QByteArray(" Valor guardado no es entero. Integrador usa valor teorico ")+QByteArray::number((quint32)teo_curr_integ));
                }
            }else{//sino  existia el registro inicia con el valor teorico
                INTEG_INIT = (quint32)teo_curr_integ;
                //printf("Integrador %d usa valor teorico %d\n",bms_idx,(quint32)teo_curr_integ);
                emit append2Log("BAT",ruta_curr_integ.toLatin1()+QByteArray(" Integrador usa valor teorico ")+QByteArray::number((quint32)teo_curr_integ));
            }
            INTEG_I1VA = 0x00000000;
            INTEG_I2VA = 0x00000000;
            return;
        }else{//se esta inicializanco con un valor el acumulador de corriente
            if(INTEG_INIT != INTEG_ACCU){//si aun no se propaga la inicializacion en el hardware
                INTEG_I1VA = 0x00000000;
                INTEG_I2VA = 0x00000000;
            }else{//inicializacion propagada
                INTEG_CTRL = 0x00000001;//comienza a integrar corriente;
            }
            return;
        }
    }else{//si esta operando el integrador de manera normal, actualice las corrientes en los integradores

        //CONDICION ELIMINADA 20210408

        if((INTEG_ACCU < (max_curr_integ - secure_bat_delta))&&(Ibat < (-0.05))){//CORRECCION 20210408
            i_val = (qint32)(Ibat * 1000.0 * ROUND_TRIP_BAT); //corriente principal
            INTEG_I1VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
            i_val = (qint32)(0.05 * 1000.0 * ROUND_TRIP_BAT); //estimacion corriente sistema, electronica a 48V
            INTEG_I2VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
        }else if((INTEG_ACCU > secure_bat_delta)&&(Ibat > (0.05))){//CORRECCION 20210408
            i_val = (qint32)(Ibat * 1000.0); //corriente principal
            INTEG_I1VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
            i_val = (qint32)(0.05 * 1000.0); //estimacion corriente sistema, electronica a 48V
            INTEG_I2VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
        }else{ //no integra
            INTEG_I1VA = 0x00000000;
            INTEG_I2VA = 0x00000000;
        }

/*        if((INTEG_ACCU < (max_curr_integ - secure_bat_delta))&&(INTEG_ACCU > secure_bat_delta)){//impide overflow en los integradores
            i_val = (qint32)(Ibat * 1000.0 * CORRECION_INTEGRADOR); //corriente principal
            INTEG_I1VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
            i_val = (qint32)(0.05 * 1000.0 * CORRECION_INTEGRADOR); //estimacion corriente sistema, electronica a 48V
            INTEG_I2VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
        }else if((INTEG_ACCU > (max_curr_integ - secure_bat_delta))&&((Ibat + 0.05) > 0.0)){
            i_val = (qint32)(Ibat * 1000.0 * CORRECION_INTEGRADOR); //corriente principal
            INTEG_I1VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
            i_val = (qint32)(0.05 * 1000.0 * CORRECION_INTEGRADOR); //estimacion corriente sistema, electronica a 48V
            INTEG_I2VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
        }else if((INTEG_ACCU < secure_bat_delta)&&((Ibat + 0.05) < 0.0)){
            i_val = (qint32)(Ibat * 1000.0 * CORRECION_INTEGRADOR); //corriente principal
            INTEG_I1VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
            i_val = (qint32)(0.05 * 1000.0 * CORRECION_INTEGRADOR); //estimacion corriente sistema, electronica a 48V
            INTEG_I2VA = (quint32)(-i_val); //los signos de la corriente estan invertidos respecto a la integracion
        }else{ //no integra
            INTEG_I1VA = 0x00000000;
            INTEG_I2VA = 0x00000000;
        }*/
        integVal = INTEG_ACCU;
    }
    ///se movio arriba para que no actualice este valor con zeros
    /// antes de que comience a operar el integrador
//    integVal = INTEG_ACCU;

    eoc_integ = (float)INTEG_ACCU;
    eoc_integ /= (float)max_curr_integ;
    eoc_integ *= 100.0;

    //////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////
    ///////////REVISAR CTES; CAMBIO DE RAW A FLOAT//////////////
    ///////////DIFERENCIAR CALCULOS PARA QUIMICAS /////////////

    if(quimica == "L"){
        if((Vmax < (VCELL_FIN_CARGA_LIFE - DELTA_VCELL_V2I_LIFE))&&(Vmin > (MIN_VCEL_DISCHR_LIFE + DELTA_VCELL_V2I_LIFE))){ //rango de operacion media
            peso_dinamico = PESO_INTEG_CURR_LIFE;
        }else if(Vmax > (VCELL_FIN_CARGA_LIFE - DELTA_VCELL_V2I_LIFE)){
            peso_dinamico = (float)(VCELL_FIN_CARGA_LIFE - Vmax);
            peso_dinamico /= (float)(DELTA_VCELL_V2I_LIFE);
            peso_dinamico *= PESO_INTEG_CURR_LIFE;
        }else{//Vmin < (MIN_VCEL_DISCHR + DELTA_VCELL_V2I)
            peso_dinamico = (float)(Vmin - MIN_VCEL_DISCHR_LIFE);
            peso_dinamico /= (float)(DELTA_VCELL_V2I_LIFE);
            peso_dinamico *= PESO_INTEG_CURR_LIFE;
        }
        if(peso_dinamico > PESO_INTEG_CURR_LIFE) peso_dinamico = PESO_INTEG_CURR_LIFE;
        if(peso_dinamico < 0.0) peso_dinamico = 0.0;
    }else if(quimica == "N"){
        if((Vmax < (VCELL_FIN_CARGA_NMC - DELTA_VCELL_V2I_NMC))&&(Vmin > (MIN_VCEL_DISCHR_NMC + DELTA_VCELL_V2I_NMC))){ //rango de operacion media
            peso_dinamico = PESO_INTEG_CURR_NMC;
        }else if(Vmax > (VCELL_FIN_CARGA_NMC - DELTA_VCELL_V2I_NMC)){
            peso_dinamico = (float)(VCELL_FIN_CARGA_NMC - Vmax);
            peso_dinamico /= (float)(DELTA_VCELL_V2I_NMC);
            peso_dinamico *= PESO_INTEG_CURR_NMC;
        }else{//Vmin < (MIN_VCEL_DISCHR + DELTA_VCELL_V2I)
            peso_dinamico = (float)(Vmin - MIN_VCEL_DISCHR_NMC);
            peso_dinamico /= (float)(DELTA_VCELL_V2I_NMC);
            peso_dinamico *= PESO_INTEG_CURR_NMC;
        }
        if(peso_dinamico > PESO_INTEG_CURR_NMC) peso_dinamico = PESO_INTEG_CURR_NMC;
        if(peso_dinamico < 0.0) peso_dinamico = 0.0;
    }

    estado_caraga_bat = eoc_integ*peso_dinamico + eoc_bmss*(1.0 - peso_dinamico);
    if(estado_caraga_bat > 100.0) estado_caraga_bat = 100.0;
    if(estado_caraga_bat < 0.0) estado_caraga_bat = 0.0;

}

void BATERIA::setCurrInteg(quint32 valor){
    integVal = valor;
    INTEG_I1VA = 0x00000000;
    INTEG_I2VA = 0x00000000;
    INTEG_INIT = valor;
    INTEG_CTRL = 0x80000001;
}

void BATERIA::setCurrIntegToMax(){
    integVal = real_max_curr_integ;
    INTEG_I1VA = 0x00000000;
    INTEG_I2VA = 0x00000000;
    INTEG_INIT = real_max_curr_integ;
    INTEG_CTRL = 0x80000001;
}

void BATERIA::setCurrIntegToMin(){
    integVal = real_min_curr_integ;
    INTEG_I1VA = 0x00000000;
    INTEG_I2VA = 0x00000000;
    INTEG_INIT = real_min_curr_integ;
    INTEG_CTRL = 0x80000001;
}


void BATERIA::batDescargadoHub(){
    setCurrIntegToMin();
    emit batDescargada();
}

void BATERIA::batCargadaHub(){
    setCurrIntegToMax();
    emit batCargada();
}


void BATERIA::saveCurrInteg(){
    quint32 valor;
    QSettings setting;

    valor = INTEG_ACCU;
    setting.setValue(ruta_curr_integ,valor);
    //printf("guardando Integ %d valor %d\n",b,valor);
    emit append2Log("BAT",ruta_curr_integ.toLatin1()+QByteArray(" guardando Integ valor ")+QByteArray::number(valor));
}

void BATERIA::cell_balance(){
    int b,c,i,ii,max,cellCountLocal;
    bool ret_val;

    BMS * b_temp;
    QList<BMS *> ord_bms;
    QList<int> ord_cell;


#ifdef TEST_PIN_CUETE_BALANCE
    int cell_idx,bms_idx;
    int total_cell;
    int curr_cell_idx;

    for(b=0;b<bmss.count();b++){
        bmss[b]->setDisChrStat(0);
    }

    total_cell = bmss.count() * 10;//caso islas y llancacura 2022-02-22
    curr_cell_idx = restCount % total_cell;
    bms_idx = curr_cell_idx / 10;
    cell_idx = curr_cell_idx % 10;

    bmss[bms_idx]->setDisChrStat(1 << cell_idx);

#else

    ord_bms.clear();
    ord_cell.clear();
    ret_val = false;
    cellCountLocal=0;
    for(b=0;b<bmss.count();b++){
        for(c=0;c<bmss[b]->getCellCount();c++){
            if(bmss[b]->getExistCell(c)){
                ord_bms.append(bmss[b]);
                ord_cell.append(c);
                cellCountLocal++;
            }
        }
        if(!bmss[b]->getBalanceManual()){
            bmss[b]->setDisChrStat(0);
        }else{
            bmss[b]->setDisChrStat(bmss[b]->getBalance() & 0x00FF);
        }
    }

    if(MAX_DISCHR_CELL_COUNT <= cellCountLocal){
        max = MAX_DISCHR_CELL_COUNT;
    }else{
        max = cellCountLocal;
    }

    for(i=0;i<cellCountLocal;i++){
        for(ii=i+1;ii<cellCountLocal;ii++){
            //busca la mayores celdas
            if(ord_bms[ii]->getVoltCell(ord_cell[ii]) > ord_bms[i]->getVoltCell(ord_cell[i])){
                b_temp = ord_bms[i];
                c = ord_cell[i];
                ord_bms[i] = ord_bms[ii];
                ord_cell[i] = ord_cell[ii];
                ord_bms[ii] = b_temp;
                ord_cell[ii] = c;
            }
        }
    }

    for(i=0;i<max;i++){
        if(!ord_bms[i]->getBalanceManual()){
            if(quimica == "L"){

                if(ord_bms[i]->getVoltCell(ord_cell[i]) > (globalAve + MAX_CELL_VDIFF_LIFE)){
                    ord_bms[i]->setDisChrStat(ord_bms[i]->getDisChrStat() | (1 << ord_cell[i]));
                    ret_val = true;
                }
                if((globalAve < AveCell)&&(globalMinimo < (globalAve - MAX_CELL_VDIFF_LIFE))){
                    ord_bms[i]->setDisChrStat(ord_bms[i]->getDisChrStat() | (1 << ord_cell[i]));
                    ret_val = true;
                }
            }else if(quimica == "N"){
                if(ord_bms[i]->getVoltCell(ord_cell[i]) > (globalAve + MAX_CELL_VDIFF_NMC)){
                    ord_bms[i]->setDisChrStat(ord_bms[i]->getDisChrStat() | (1 << ord_cell[i]));
                    ret_val = true;
                }
                if((globalAve < AveCell)&&(globalMinimo < (globalAve - MAX_CELL_VDIFF_NMC))){
                    ord_bms[i]->setDisChrStat(ord_bms[i]->getDisChrStat() | (1 << ord_cell[i]));
                    ret_val = true;
                }
            }

        }
    }

#endif
    //return ret_val;
}

void BATERIA::cell_balance_stop(void){
    int b;
    for(b=0;b<bmss.count();b++){
        bmss[b]->setDisChrStat(0);
    }
}

QByteArray BATERIA::printStatus(){
    QByteArray linea,puntoComa;
    int i;

    puntoComa = QByteArray(";");

    linea.clear();

    linea = QByteArray::number(integVal) + puntoComa;
    linea += QByteArray::number(Ibat,'f',2) + puntoComa;
    linea += QByteArray::number(VBat,'f',2) + puntoComa;
    linea += QByteArray::number(estado_caraga_bat,'f',2) + puntoComa;
    linea += QByteArray::number(MaxCell,'f',3) + puntoComa;
    linea += QByteArray::number(MinCell,'f',3) + puntoComa;
    linea += QByteArray::number(AveCell,'f',3) + puntoComa;
    linea += QByteArray::number(estado);

    return linea;
}


void BATERIA::logBat(int bat_idx,QByteArray modo){
    QByteArray linea,puntoComa;
    int i;
    linea = printStatus();

    if(modo=="debug"){
        puntoComa = QByteArray("DBG_BAT")+QByteArray::number(bat_idx+1);
    }else{
        puntoComa = QByteArray("BAT")+QByteArray::number(bat_idx+1);
    }

    emit append2Log(puntoComa,linea);
    for(i=0;i<bmss.count();i++){
        bmss[i]->logBms(i,modo);
    }
    linea.clear();
    puntoComa = QByteArray(";");
    linea = QByteArray::number(AveCell,'f',4) + puntoComa;
    linea += QByteArray::number(globalAve,'f',4) + puntoComa;
    linea += QByteArray::number(MinCell,'f',4) + puntoComa;
    linea += QByteArray::number(globalMinimo,'f',4) + puntoComa;
    linea += QByteArray::number(contadorUpdateAve);
    if(modo=="debug"){
        puntoComa = QByteArray("ALT_DBG_BAT")+QByteArray::number(bat_idx+1);
    }else{
        puntoComa = QByteArray("ALT_BAT")+QByteArray::number(bat_idx+1);
    }
    emit append2Log(puntoComa,linea);
}

t_cell_states BATERIA::getEstadoBat(){
    int i;
    t_cell_states estado_loc;
    bool b_normal;
    bool b_descargada;
    bool b_cargada;
    bool b_faultOver;
    bool b_faultUnder;

    b_normal = false;
    b_descargada = false;
    b_cargada = false;
    b_faultOver = false;
    b_faultUnder = false;


    for(i=0;i<bmss.count();i++){
        estado_loc = bmss[i]->getEstadoCeldas();
        switch(estado_loc){
        case cc_normal:
            b_normal = true;
            break;
        case cc_descargada:
            b_descargada = true;
            break;
        case cc_cargada:
            b_cargada = true;
            break;
        case cc_faultOver:
            b_faultOver = true;
            break;
        case cc_faultUnder:
            b_faultUnder = true;
            break;
        default:
            b_faultOver = true;
            break;
        }
    }
    if(b_faultOver){
        estado = cc_faultOver;
        return cc_faultOver;
    }
    if(b_faultUnder){
        estado = cc_faultUnder;
        return cc_faultUnder;
    }
    if(b_cargada){
        estado = cc_cargada;
        return cc_cargada;
    }
    if(b_descargada){
        estado = cc_descargada;
        return cc_descargada;
    }
    estado = cc_normal;
    return cc_normal;
}

void BATERIA::setIbat(float val){
    int b;
    Ibat = val;
    for(b=0;b<bmss.count();b++){
        bmss[b]->setIBat(val);
    }
}

void BATERIA::setSerialSwEn(bool val){
    int b;
    for(b=0;b<bmss.count();b++){
        bmss[b]->setSerialSwEn(val);
    }
}


void BATERIA::setSerialSwPecarga(int bms_resistencia){
    int b;

    if(bms_resistencia>=bmss.count()){
        return;
    }

    if(bms_resistencia < 1){
        return;
    }

    for(b=0;b<bmss.count();b++){
        if((bms_resistencia-1) == b){
            bmss[b]->setSerialSwEn(false);
        }else{
            bmss[b]->setSerialSwEn(true);
        }

    }
}


quint32 dummy_mem2;

bms_ctrl::bms_ctrl(QObject *parent, QByteArray modo_pr, quint32 pr_base_addr_spi, quint32 pr_base_addr_integ, QList<QByteArray> config) : QObject(parent)
{
    int i,ii;
    float f_val;
    QByteArray ba_conf_temp1;
    QByteArray ba_conf_temp2;
    QList<QByteArray> parametros;
    int i_conf_temp1;
    bool ok;
    BATERIA * newBateria;
    BMS * newBms;
    QString ruta;

    modo = modo_pr;

    base_addr_integ = pr_base_addr_integ;
    memoria_integ = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point_integ = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria_integ, base_addr_integ);

    base_addr_spi = pr_base_addr_spi;
    memoria_spi = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point_spi = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria_spi, base_addr_spi);


    ISOSPI_CONF = ISOSPI_CONF_BYTES(4) | CURRENT_SPI_BAUD | ISOSPI_CONF_SCS0 | ISOSPI_CONF_CAPTURE(CURRENT_CAPTURE_POINT);
    ISOSPI_CTRL = ISOSPI_CTRL_CE;

    CRC15_POLY = 0x4599;
    isoSPI_init_PEC15_Table();

    //CONFIG BATERIAS: B:L_4_6.0 = Bateria de celdas de Life de 4 pilas de 6.0 Ah
    //CONFIG BATERIAS: B:N_16_2.5 = Bateria de celdas de NMC de 16 pilas de 2.5 Ah

    //CONFIG BMS: 0:11111111 = 8 celdas, de la 0 a la 7 en la bateria 0
    //CONFIG BMS: 1:110101100101 = 8 celdas, en las posiciones 0-1,3,5-6,9,11 en la bateria 1

    for(i=0;i<config.count();i++){
        ba_conf_temp1 = config[i];
        parametros = ba_conf_temp1.split(':');
        if(parametros.count() != 2){
            printf("ERROR SINTAXIS BAT INFO %d, faltan parametros\n",i);
            exit(0);
        }
        ba_conf_temp2 = parametros[0];
        if(ba_conf_temp2=="B"){//crea una nva bateria
            ruta = RUTA_SETTING_BMS + QString::number(baterias.count()) + QString("/GLOBAL_CURR_INTEG");
            newBateria = new BATERIA(this,(mem_point_integ+5*baterias.count()),parametros[1],ruta);
            connect(newBateria,SIGNAL(append2Log(QByteArray,QByteArray)),this,SLOT(logHub(QByteArray,QByteArray)));
            baterias.append(newBateria);
        }else{
            i_conf_temp1 = ba_conf_temp2.toInt(&ok);
            if(!ok){
                printf("ERROR SINTAXIS BAT INFO %d, el idx de bateria no es un numero entero\n",i);
                exit(0);
            }
            if(i_conf_temp1 >= baterias.count()){
                printf("ERROR SINTAXIS BAT INFO %d, bms entra a bateria inexistente\n",i);
                exit(0);
            }
            newBms = new BMS(this,parametros[1],baterias[i_conf_temp1],bmss.count());
            connect(newBms,SIGNAL(append2Log(QByteArray,QByteArray)),this,SLOT(logHub(QByteArray,QByteArray)));
            bmss.append(newBms);
            baterias[i_conf_temp1]->appendBms(newBms);
        }
    }

    integ_eoc_en = false;

    last_send_code = BMS_AWAKE_CODE;
    cell_bmsChainWake();

    timer = new QTimer(this);
    timer->setSingleShot(false);
    timer->setInterval(1); //100ms
    connect(timer,SIGNAL(timeout()),this,SLOT(on_timeout()));
    timer->start();

}

void BATERIA::on_timeoutRest(void){
    restCount++;

    if(contadorUpdateAve > 5){
        globalAve = AveCell;
        globalMinimo = MinCell;
    }else{
        contadorUpdateAve++;
    }

}

void BATERIA::newGlobalAve(float promedio,float minimo){
    globalAve = promedio;
    globalMinimo = minimo;
    contadorUpdateAve = 0;
}

void bms_ctrl::setCurrInteg(int bat_idx,quint32 valor){
    if(bat_idx >= baterias.count()) return;
    baterias[bat_idx]->setCurrInteg(valor);
}


void bms_ctrl::logHub(QByteArray Head, QByteArray linea){
    emit append2Log(Head,linea);
}

void bms_ctrl::logAll(){
    int i;
    for(i=0;i<baterias.count();i++){
        baterias[i]->logBat(i,modo);
    }
}

float bms_ctrl::getEstadoCarga(int bat_idx){
    if(bat_idx >= baterias.count()) return 0.0;
    return baterias[bat_idx]->getEstadoCarga();
}

t_cell_states bms_ctrl::getEstadoBat(int bat_idx){
    if(bat_idx >= baterias.count()) return cc_faultOver;
    return baterias[bat_idx]->getEstadoBat();
}

void bms_ctrl::newCorrientes(float Ibat1){
    if(baterias.count() > 0){
        baterias[0]->setIbat(Ibat1);
    }
}

void bms_ctrl::enableIntegOEC(){
    int i;
    for(i=0;i<baterias.count();i++){
        baterias[i]->enableIntegOEC();
    }
    integ_eoc_en = true;
}

void bms_ctrl::setSerialSwEn(bool val){
    int i;
    for(i=0;i<baterias.count();i++){
        baterias[i]->setSerialSwEn(val);
    }
}

#define CICLOS_X_UPDATE     (100)

quint32 display_counter = 0;

void bms_ctrl::on_timeout(void){
    int i,cell,menu_idx;
    quint32 Vave;
    QByteArray linea;

    float temp_f,eoc_V;

    MENU_GENERAL_BAT * menu;


/*
    ISOSPI_CTRL = ISOSPI_CTRL_CE;
    while (ISOSPI_STAT); //espera el reseteo del moulo SPI
    cell_isoSpiTest();
    return;
*/
    if(ISOSPI_CTRL & (ISOSPI_CTRL_CE | ISOSPI_CTRL_RUN)){
        if(ISOSPI_STAT & ISOSPI_STAT_DONE){
            switch (last_send_code) {
            case BMS_AWAKE_CODE:
            default:
                ISOSPI_CTRL = ISOSPI_CTRL_CE;
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsConf();
                break;
            case BMS_CONF_CODE:
                ISOSPI_CTRL = ISOSPI_CTRL_CE;
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsConvert();
                break;
            case BMS_CONVERT_CODE:
                ISOSPI_CTRL = ISOSPI_CTRL_CE;
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsReadV_1_3();
                break;
            case BMS_READ_V1_3_CODE:
                cell_bmsGetV_1_3();
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsReadV_4_6();
                break;
            case BMS_READ_V4_6_CODE:
                cell_bmsGetV_4_6();
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsReadV_7_9();
                break;
            case BMS_READ_V7_9_CODE:
                cell_bmsGetV_7_9();
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                //cell_bmsConvertAux();
                cell_bmsReadV_10_12();
                break;
            case BMS_READ_V10_12_CODE:
                cell_bmsGetV_10_12();
                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsConvertAux();
                break;
            case BMS_CONVERT_AUX_CODE:
                ISOSPI_CTRL = ISOSPI_CTRL_CE;

                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsReadV_AuxB();
                break;
            case BMS_READ_AUX_B_CODE:
                cell_bmsGetV_AuxB();

                for(i=0;i<bmss.count();i++){
                    bmss[i]->updateValores();

                    /*
                    if(!integ_eoc_en) {
                        linea.clear();
                        linea = QByteArray("Vave = ")+ QByteArray::number(bmss[i]->getVAve(),'f',3);
                        linea += QByteArray(" eoc_V = ")+ QByteArray::number(eoc_V,'f',2);
                        emit append2Log(QByteArray("BMS_")+QByteArray::number(i),linea);
                    }
*/
                }
                for(i=0;i<baterias.count();i++){
                    baterias[i]->updateValores();
                    /*
                    if(!integ_eoc_en){
                        linea = QByteArray(" estado_caraga_bat = ")+ QByteArray::number(baterias[i]->getEstadoCarga(),'f',2);
                        emit append2Log(QByteArray("BAT_")+QByteArray::number(i),linea);
                    }
                    */
                }

                display_counter++;

                if(!(display_counter%CICLOS_X_UPDATE)){
                    for(i = 0; i < bmss.count();i++){
                        bmss[i]->updateMenus();
                        bmss[i]->nextTermistor();
                    }
                    for(i = 0; i < baterias.count();i++){
                        baterias[i]->updateMenus();
                    }
                }

                while (ISOSPI_STAT); //espera el reseteo del moulo SPI
                cell_bmsConf();
                break;
            }
        }
    }else{
        ISOSPI_CTRL = ISOSPI_CTRL_CE;
        while (ISOSPI_STAT); //espera el reseteo del moulo SPI
        cell_bmsChainWake();
    }
}


void bms_ctrl::sendData(quint8 * datos, int count){
    int wd_idx, wd_count,b_count;
    quint32 wd_temp;

    ISOSPI_CONF = ISOSPI_CONF_BYTES(count) | CURRENT_SPI_BAUD | ISOSPI_CONF_SCS0 | ISOSPI_CONF_CAPTURE(CURRENT_CAPTURE_POINT);
    ISOSPI_CTRL = ISOSPI_CTRL_CE;
//    printf("send: ");
    wd_count = count/4;
    b_count = count%4;
    for(wd_idx = 0; wd_idx < wd_count;wd_idx++){
        wd_temp = ((quint32)datos[wd_idx*4]) << 24;
        wd_temp |= ((quint32)datos[wd_idx*4+1]) << 16;
        wd_temp |= ((quint32)datos[wd_idx*4+2]) << 8;
        wd_temp |= ((quint32)datos[wd_idx*4+3]);
        ISOSPI_DATA_DW(wd_idx) = wd_temp;
//        printf("0x%08X ",wd_temp);
    }
    switch(b_count){
    case 1:
        wd_temp = ((quint32)datos[wd_count*4]) << 24;
        ISOSPI_DATA_DW(wd_idx) = wd_temp;
//        printf("0x%08X ",wd_temp);
        break;
    case 2:
        wd_temp = ((quint32)datos[wd_count*4]) << 24;
        wd_temp |= ((quint32)datos[wd_count*4+1]) << 16;
        ISOSPI_DATA_DW(wd_idx) = wd_temp;
//        printf("0x%08X ",wd_temp);
        break;
    case 3:
        wd_temp = ((quint32)datos[wd_count*4]) << 24;
        wd_temp |= ((quint32)datos[wd_count*4+1]) << 16;
        wd_temp |= ((quint32)datos[wd_count*4+2]) << 8;
        ISOSPI_DATA_DW(wd_idx) = wd_temp;
//        printf("0x%08X ",wd_temp);
        break;
    }
    ISOSPI_CTRL = ISOSPI_CTRL_CE | ISOSPI_CTRL_RUN;
//    printf("\n");
}

void bms_ctrl::getData(quint8 * datos, int count){
    int wd_idx, wd_count,b_count;
    quint32 wd_temp;

    ISOSPI_CTRL = ISOSPI_CTRL_CE;
    wd_count = count/4;
    b_count = count%4;
    for(wd_idx = 0; wd_idx < wd_count;wd_idx++){
        wd_temp = ISOSPI_DATA_DW(wd_idx);
        //printf("0x%08X ",wd_temp);
        datos[wd_idx*4] = (quint8)((wd_temp >> 24)&(0x000000FF));
        datos[wd_idx*4+1] = (quint8)((wd_temp >> 16)&(0x000000FF));
        datos[wd_idx*4+2] = (quint8)((wd_temp >> 8)&(0x000000FF));
        datos[wd_idx*4+3] = (quint8)((wd_temp >> 0)&(0x000000FF));
    }
    wd_temp = ISOSPI_DATA_DW(wd_idx);
    switch(b_count){
    case 1:
        datos[wd_count*4] = (quint8)((wd_temp >> 24)&(0x000000FF));
        break;
    case 2:
        datos[wd_count*4] = (quint8)((wd_temp >> 24)&(0x000000FF));
        datos[wd_count*4+1] = (quint8)((wd_temp >> 16)&(0x000000FF));
        break;
    case 3:
        datos[wd_count*4] = (quint8)((wd_temp >> 24)&(0x000000FF));
        datos[wd_count*4+1] = (quint8)((wd_temp >> 16)&(0x000000FF));
        datos[wd_count*4+2] = (quint8)((wd_temp >> 8)&(0x000000FF));
        break;
    }
}



void bms_ctrl::isoSPI_init_PEC15_Table(void){
    qint16 remainder;
    for (int i = 0; i < 256; i++){
        remainder = i << 7;
        for (int bit = 8; bit > 0; --bit) {
            if (remainder & 0x4000){
                remainder = ((remainder << 1));
                remainder = (remainder ^ CRC15_POLY);
            } else {
                remainder = ((remainder << 1));
            }
        }
        pec15Table[i] = remainder&0xFFFF;
    }
}

//quint16 bms_ctrl::isoSPI_pec15 (char *data , int len){
quint16 bms_ctrl::isoSPI_pec15 (quint8 * data , int len){
    qint16 remainder,address;
    remainder = 16;//PEC seed
    for (int i = 0; i < len; i++){
        address = ((remainder >> 7) ^ data[i]) & 0xff;//calculate PEC table address
        remainder = (remainder << 8 ) ^ pec15Table[address];
    }
    return (remainder*2);//The CRC15 has a 0 in the LSB so the final value must be multiplied by 2
}


void bms_ctrl::cell_make_conf_data(quint8 * data, BMS * bms){
    quint16 PEC,temp;

    bms->getConfData(data);

    PEC = isoSPI_pec15(data,6);
    data[6] = (quint8)(PEC >> 8);
    data[7] = (quint8)(PEC & 0x00FF);
}

void bms_ctrl::cell_isoSpiTest(void){
    data_out[0] = 0xAA;
    data_out[1] = 0xAA;
    sendData(data_out,2);
}

void bms_ctrl::cell_bmsConf(void){
    int i;
    data_out[0] = 0x00; //comando
    data_out[1] = 0x01;
    data_out[2] = 0x3D; //PEC
    data_out[3] = 0x6E;
    for(i=0;i<bmss.count();i++){
        //cell_make_conf_data(data_out+(4+i*8),(bmss.count()-i-1));//del ultimo BMS al primero
        cell_make_conf_data(data_out+(4+i*8),(bmss.at(bmss.count()-i-1)));//del ultimo BMS al primero
    }

    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_CONF_CODE;
}



void bms_ctrl::cell_bmsConvert(void){
    int i;
    data_out[0] = 0x03; //comando
    data_out[1] = 0x70;
    data_out[2] = 0xAF; //PEC
    data_out[3] = 0x42;
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }

    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_CONVERT_CODE;
}



void bms_ctrl::cell_getVolt(quint8 * data, BMS * bms, quint16 grupo){
    quint16 PEC;
    quint16 PEC_R;
    int i;
    quint16 V1,V2,V3;
    quint32 temp;

    PEC = isoSPI_pec15(data,6);
    PEC_R = (quint16) data[7];
    PEC_R |= (((quint16) data[6]) << 8);
    if(PEC != PEC_R){
        bms->decScore();
        return;
    }

    bms->incScore();

    V1 = (quint16) data[0];
    V1 |= (((quint16) data[1]) << 8);
    V2 = (quint16) data[2];
    V2 |= (((quint16) data[3]) << 8);
    V3 = (quint16) data[4];
    V3 |= (((quint16) data[5]) << 8);
    bms->setRawVolt(0+grupo*3,V1);
    bms->setRawVolt(1+grupo*3,V2);
    bms->setRawVolt(2+grupo*3,V3);
}

void bms_ctrl::cell_bmsReadV_1_3(void){
    int i;
    data_out[0] = 0x00; //comando
    data_out[1] = 0x04;
    data_out[2] = 0x07; //PEC
    data_out[3] = 0xC2;
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }

    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_READ_V1_3_CODE;
}

void bms_ctrl::cell_bmsGetV_1_3(void){
    int i;
    getData(data_in, 4+bmss.count()*8);
    for(i=0;i<bmss.count();i++){ //del primer BMS al ultimo
        cell_getVolt(data_in+(4+i*8),bmss.at(i),0);
    }

}

void bms_ctrl::cell_bmsReadV_4_6(void){
    int i;
    data_out[0] = 0x00; //comando
    data_out[1] = 0x06;
    data_out[2] = 0x9A; //PEC
    data_out[3] = 0x94;
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }
    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_READ_V4_6_CODE;
}

void bms_ctrl::cell_bmsGetV_4_6(void){
    int i;
    getData(data_in, 4+bmss.count()*8);
    for(i=0;i<bmss.count();i++){ //del primer BMS al ultimo
        cell_getVolt(data_in+(4+i*8),bmss.at(i),1);
    }

}

void bms_ctrl::cell_bmsReadV_7_9(void){
    int i;
    data_out[0] = 0x00; //comando
    data_out[1] = 0x08;
    data_out[2] = 0x5E; //PEC
    data_out[3] = 0x52;
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }
    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_READ_V7_9_CODE;
}

void bms_ctrl::cell_bmsGetV_7_9(void){
    int i;
    getData(data_in, 4+bmss.count()*8);
    for(i=0;i<bmss.count();i++){ //del primer BMS al ultimo
        cell_getVolt(data_in+(4+i*8),bmss.at(i),2);
    }
}

void bms_ctrl::cell_bmsReadV_10_12(void){
    int i;
    data_out[0] = 0x00; //comando
    data_out[1] = 0x0A;
    data_out[2] = 0xC3; //PEC
    data_out[3] = 0x04;
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }

    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_READ_V10_12_CODE;
}

void bms_ctrl::cell_bmsGetV_10_12(void){
    int i;
    getData(data_in, 4+bmss.count()*8);
    for(i=0;i<bmss.count();i++){ //del primer BMS al ultimo
        cell_getVolt(data_in+(4+i*8),bmss.at(i),3);
    }

}

void bms_ctrl::cell_bmsConvertAux(void){
    int i;
    uint16_t PEC;
    data_out[0] = 0x05; //comando
    data_out[1] = 0x60; //MD[1]=1 , MD[0] =0, CHG[2-0] = 0
    PEC = isoSPI_pec15(data_out,2);
    data_out[2] =  (uint8_t)(PEC >> 8);
    data_out[3] = (uint8_t)(PEC & 0x00FF);
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }

    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_CONVERT_AUX_CODE;
}

void bms_ctrl::cell_getVoltAuxB(quint8 * data, BMS * bms){
    quint16 PEC;
    quint16 PEC_R;

    quint16 V1,V3;

    PEC = isoSPI_pec15(data,6);
    PEC_R = (quint16) data[7];
    PEC_R |= (((quint16) data[6]) << 8);
    if(PEC != PEC_R){
        bms->decScore();
        return;
    }

    bms->incScore();

    V1 = (quint16) data[0];
    V1 |= (((quint16) data[1]) << 8);
    V3 = (quint16) data[4];
    V3 |= (((quint16) data[5]) << 8);
    bms->setRawTemp(V1);

    bms->setRawRef(V3);
}

void bms_ctrl::cell_bmsReadV_AuxB(void){
    int i;
    uint16_t PEC;
    data_out[0] = 0x00; //comando
    data_out[1] = 0x0E;
    PEC = isoSPI_pec15(data_out,2);
    data_out[2] =  (uint8_t)(PEC >> 8);
    data_out[3] = (uint8_t)(PEC & 0x00FF);
    for(i=4;i<(4+bmss.count()*8);i++){ //todos los restantes datos
        data_out[i] = 0;
    }

    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_READ_AUX_B_CODE;
}

void bms_ctrl::cell_bmsGetV_AuxB(void){
    int i;
    getData(data_in, 4+bmss.count()*8);
    for(i=0;i<bmss.count();i++){ //del primer BMS al ultimo
        cell_getVoltAuxB(data_in+(4+i*8),bmss.at(i));
    }
}

void bms_ctrl::cell_bmsChainWake(void){
    int i;
    for(i=0;i<(4+bmss.count()*8);i++){ //Dummy zeros
        data_out[i] = 0;
    }

    //sendData(data_out,1);//ORIGINAL EN SAM
    sendData(data_out,4+bmss.count()*8);
    last_send_code = BMS_AWAKE_CODE;
}



bool bms_ctrl::cell_checkBadChain(void){
    int b;
    for(b=0;b<bmss.count();b++){
        if(bmss[b]->getScore() < 0){
            return true;
        }
    }
    return false;
}



MENU_GENERAL_BAT * bms_ctrl::setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, QByteArray modo, int bat_idx){

    if(bat_idx >= baterias.count()) return NULL;
    return baterias[bat_idx]->setLcd(pr_lcd_enc,taita,modo,bat_idx);
}



qint8 BMS::tablaTempMayor1(int RtdivR0cuad_x10){
if(RtdivR0cuad_x10 > 250) return -13;
if(RtdivR0cuad_x10 < 10) return 25;
//;Delta;;0,005;;;Kelvin;273,15;;
//;Delta2;;0,1;;;T test;25;0,04;
//;;;;;;R test;10000;;
//;;;;;;Bk;3428
//;;;;;;;;;
//;(Rt/R0)² x 10;;;Temp;;;;;
switch(RtdivR0cuad_x10){
case 250: return -12;
case 249: return -12;
case 248: return -12;
case 247: return -11;
case 246: return -11;
case 245: return -11;
case 244: return -11;
case 243: return -11;
case 242: return -11;
case 241: return -11;
case 240: return -11;
case 239: return -11;
case 238: return -11;
case 237: return -11;
case 236: return -11;
case 235: return -11;
case 234: return -11;
case 233: return -11;
case 232: return -11;
case 231: return -11;
case 230: return -11;
case 229: return -11;
case 228: return -11;
case 227: return -11;
case 226: return -11;
case 225: return -11;
case 224: return -11;
case 223: return -10;
case 222: return -10;
case 221: return -10;
case 220: return -10;
case 219: return -10;
case 218: return -10;
case 217: return -10;
case 216: return -10;
case 215: return -10;
case 214: return -10;
case 213: return -10;
case 212: return -10;
case 211: return -10;
case 210: return -10;
case 209: return -10;
case 208: return -10;
case 207: return -10;
case 206: return -10;
case 205: return -10;
case 204: return -10;
case 203: return -10;
case 202: return -9;
case 201: return -9;
case 200: return -9;
case 199: return -9;
case 198: return -9;
case 197: return -9;
case 196: return -9;
case 195: return -9;
case 194: return -9;
case 193: return -9;
case 192: return -9;
case 191: return -9;
case 190: return -9;
case 189: return -9;
case 188: return -9;
case 187: return -9;
case 186: return -9;
case 185: return -9;
case 184: return -9;
case 183: return -8;
case 182: return -8;
case 181: return -8;
case 180: return -8;
case 179: return -8;
case 178: return -8;
case 177: return -8;
case 176: return -8;
case 175: return -8;
case 174: return -8;
case 173: return -8;
case 172: return -8;
case 171: return -8;
case 170: return -8;
case 169: return -8;
case 168: return -8;
case 167: return -8;
case 166: return -7;
case 165: return -7;
case 164: return -7;
case 163: return -7;
case 162: return -7;
case 161: return -7;
case 160: return -7;
case 159: return -7;
case 158: return -7;
case 157: return -7;
case 156: return -7;
case 155: return -7;
case 154: return -7;
case 153: return -7;
case 152: return -7;
case 151: return -6;
case 150: return -6;
case 149: return -6;
case 148: return -6;
case 147: return -6;
case 146: return -6;
case 145: return -6;
case 144: return -6;
case 143: return -6;
case 142: return -6;
case 141: return -6;
case 140: return -6;
case 139: return -6;
case 138: return -6;
case 137: return -5;
case 136: return -5;
case 135: return -5;
case 134: return -5;
case 133: return -5;
case 132: return -5;
case 131: return -5;
case 130: return -5;
case 129: return -5;
case 128: return -5;
case 127: return -5;
case 126: return -5;
case 125: return -5;
case 124: return -4;
case 123: return -4;
case 122: return -4;
case 121: return -4;
case 120: return -4;
case 119: return -4;
case 118: return -4;
case 117: return -4;
case 116: return -4;
case 115: return -4;
case 114: return -4;
case 113: return -3;
case 112: return -3;
case 111: return -3;
case 110: return -3;
case 109: return -3;
case 108: return -3;
case 107: return -3;
case 106: return -3;
case 105: return -3;
case 104: return -3;
case 103: return -2;
case 102: return -2;
case 101: return -2;
case 100: return -2;
case 99: return -2;
case 98: return -2;
case 97: return -2;
case 96: return -2;
case 95: return -2;
case 94: return -1;
case 93: return -1;
case 92: return -1;
case 91: return -1;
case 90: return -1;
case 89: return -1;
case 88: return -1;
case 87: return -1;
case 86: return -1;
case 85: return 0;
case 84: return 0;
case 83: return 0;
case 82: return 0;
case 81: return 0;
case 80: return 0;
case 79: return 0;
case 78: return 1;
case 77: return 1;
case 76: return 1;
case 75: return 1;
case 74: return 1;
case 73: return 1;
case 72: return 1;
case 71: return 2;
case 70: return 2;
case 69: return 2;
case 68: return 2;
case 67: return 2;
case 66: return 2;
case 65: return 3;
case 64: return 3;
case 63: return 3;
case 62: return 3;
case 61: return 3;
case 60: return 3;
case 59: return 4;
case 58: return 4;
case 57: return 4;
case 56: return 4;
case 55: return 4;
case 54: return 5;
case 53: return 5;
case 52: return 5;
case 51: return 5;
case 50: return 5;
case 49: return 6;
case 48: return 6;
case 47: return 6;
case 46: return 6;
case 45: return 7;
case 44: return 7;
case 43: return 7;
case 42: return 7;
case 41: return 8;
case 40: return 8;
case 39: return 8;
case 38: return 9;
case 37: return 9;
case 36: return 9;
case 35: return 10;
case 34: return 10;
case 33: return 10;
case 32: return 11;
case 31: return 11;
case 30: return 11;
case 29: return 12;
case 28: return 12;
case 27: return 13;
case 26: return 13;
case 25: return 14;
case 24: return 14;
case 23: return 15;
case 22: return 15;
case 21: return 16;
case 20: return 16;
case 19: return 17;
case 18: return 18;
case 17: return 18;
case 16: return 19;
case 15: return 20;
case 14: return 21;
case 13: return 22;
case 12: return 23;
case 11: return 24;
case 10: return 25;
}
return -100;
}

qint8 BMS::tablaTempMenor1(int RtdivR0x200){
if(RtdivR0x200 > 200) return 25;
if(RtdivR0x200 < 20) return 110;
//;Delta;;0,005;;;Kelvin;273,15;;
//;Delta2;;0,1;;;T test;25;0,04;
//;;;;;;R test;10000;;
//;;;;;;Bk;3428;
//;;;;;;;;;
//;(Rt/R0) x200;;;Temp;;;;;
switch(RtdivR0x200){
case 200: return 25;
case 199: return 25;
case 198: return 25;
case 197: return 25;
case 196: return 26;
case 195: return 26;
case 194: return 26;
case 193: return 26;
case 192: return 26;
case 191: return 26;
case 190: return 26;
case 189: return 26;
case 188: return 27;
case 187: return 27;
case 186: return 27;
case 185: return 27;
case 184: return 27;
case 183: return 27;
case 182: return 27;
case 181: return 28;
case 180: return 28;
case 179: return 28;
case 178: return 28;
case 177: return 28;
case 176: return 28;
case 175: return 29;
case 174: return 29;
case 173: return 29;
case 172: return 29;
case 171: return 29;
case 170: return 29;
case 169: return 29;
case 168: return 30;
case 167: return 30;
case 166: return 30;
case 165: return 30;
case 164: return 30;
case 163: return 30;
case 162: return 31;
case 161: return 31;
case 160: return 31;
case 159: return 31;
case 158: return 31;
case 157: return 31;
case 156: return 32;
case 155: return 32;
case 154: return 32;
case 153: return 32;
case 152: return 32;
case 151: return 32;
case 150: return 33;
case 149: return 33;
case 148: return 33;
case 147: return 33;
case 146: return 33;
case 145: return 34;
case 144: return 34;
case 143: return 34;
case 142: return 34;
case 141: return 34;
case 140: return 35;
case 139: return 35;
case 138: return 35;
case 137: return 35;
case 136: return 35;
case 135: return 36;
case 134: return 36;
case 133: return 36;
case 132: return 36;
case 131: return 36;
case 130: return 37;
case 129: return 37;
case 128: return 37;
case 127: return 37;
case 126: return 37;
case 125: return 38;
case 124: return 38;
case 123: return 38;
case 122: return 38;
case 121: return 39;
case 120: return 39;
case 119: return 39;
case 118: return 39;
case 117: return 40;
case 116: return 40;
case 115: return 40;
case 114: return 40;
case 113: return 41;
case 112: return 41;
case 111: return 41;
case 110: return 41;
case 109: return 42;
case 108: return 42;
case 107: return 42;
case 106: return 42;
case 105: return 43;
case 104: return 43;
case 103: return 43;
case 102: return 44;
case 101: return 44;
case 100: return 44;
case 99: return 44;
case 98: return 45;
case 97: return 45;
case 96: return 45;
case 95: return 46;
case 94: return 46;
case 93: return 46;
case 92: return 47;
case 91: return 47;
case 90: return 47;
case 89: return 48;
case 88: return 48;
case 87: return 48;
case 86: return 49;
case 85: return 49;
case 84: return 49;
case 83: return 50;
case 82: return 50;
case 81: return 50;
case 80: return 51;
case 79: return 51;
case 78: return 52;
case 77: return 52;
case 76: return 52;
case 75: return 53;
case 74: return 53;
case 73: return 54;
case 72: return 54;
case 71: return 55;
case 70: return 55;
case 69: return 55;
case 68: return 56;
case 67: return 56;
case 66: return 57;
case 65: return 57;
case 64: return 58;
case 63: return 58;
case 62: return 59;
case 61: return 59;
case 60: return 60;
case 59: return 60;
case 58: return 61;
case 57: return 62;
case 56: return 62;
case 55: return 63;
case 54: return 63;
case 53: return 64;
case 52: return 65;
case 51: return 65;
case 50: return 66;
case 49: return 67;
case 48: return 67;
case 47: return 68;
case 46: return 69;
case 45: return 69;
case 44: return 70;
case 43: return 71;
case 42: return 72;
case 41: return 73;
case 40: return 74;
case 39: return 74;
case 38: return 75;
case 37: return 76;
case 36: return 77;
case 35: return 78;
case 34: return 79;
case 33: return 80;
case 32: return 82;
case 31: return 83;
case 30: return 84;
case 29: return 85;
case 28: return 87;
case 27: return 88;
case 26: return 89;
case 25: return 91;
case 24: return 92;
case 23: return 94;
case 22: return 96;
case 21: return 98;
case 20: return 100;
}
return 100;
}



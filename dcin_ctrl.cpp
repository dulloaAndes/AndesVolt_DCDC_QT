#include "dcin_ctrl.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define DESATURACION_AUTO_RESET

MENU_GENERAL_MPPT::MENU_GENERAL_MPPT(QObject * parent, BOOST * mppt_pr) : LCD_MENU(parent){
    mppt = mppt_pr;
}

void MENU_GENERAL_MPPT::render(){
    QByteArray linea;
    if(!active) return;
    linea.clear();

    appendField(&linea," VBUS=",mppt->getVBUS(),1,20,"[V]");
    appendField(&linea," IBUS=",mppt->getIBUS(),2,40,"[A]");
    appendField(&linea," VBAT=",mppt->getVBAT(),1,60,"[V]");
    appendField(&linea," IBAT=",mppt->getIBAT(),2,80,"[A]");

    lcd_enc->printLCD(linea,2);
}


MENU_VALORES1_MPPT::MENU_VALORES1_MPPT(QObject *parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){}

void MENU_VALORES1_MPPT::render(){
    QByteArray linea;
    if(!active) return;
    linea.clear();

    appendField(&linea," VBUS=",mppt->getVBUS(),1,20,"[V]");
    appendField(&linea," IBUS=",mppt->getIBUS(),2,40,"[A]");
    appendField(&linea," VBAT=",mppt->getVBAT(),1,60,"[V]");
    appendField(&linea," IBAT=",mppt->getIBAT(),2,80,"[A]");

    lcd_enc->printLCD(linea,2);
}


MENU_VALORES2_MPPT::MENU_VALORES2_MPPT(QObject *parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){}

void MENU_VALORES2_MPPT::render(){
    QByteArray linea;
    if(!active) return;
    linea.clear();

    appendField(&linea,"ILEG=",mppt->getILEG(),3,40,"[A]");
    appendField(&linea," TEMP=",mppt->getTemp(),0,80,QByteArray("\xDF")+QByteArray("C  "));

    lcd_enc->printLCD(linea,2);
}

MENU_ALARMAS_MPPT::MENU_ALARMAS_MPPT(QObject *parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){}

void MENU_ALARMAS_MPPT::render(){
    QByteArray linea;
    if(!active) return;
    linea.clear();

    appendField(&linea,"ALARMAS :","",40);
    if(mppt->getStat() & DC_STAT_FAIL_INT){
        if(mppt->getStat() & DC_STAT_FAIL1_INT){
            appendField(&linea,"FAIL1","",53);
        }else{
            appendField(&linea,"","",53);
        }
        if(mppt->getStat() & DC_STAT_FAIL2_INT){
            appendField(&linea,"FAIL2","",66);
        }else{
            appendField(&linea,"","",66);
        }
        if(mppt->getStat() & DC_STAT_STOP_INT){
            appendField(&linea,"STOP","",80);
        }else{
            appendField(&linea,"","",80);
        }
    }else{
        appendField(&linea,"NINGUNA","",80);
    }

    lcd_enc->printLCD(linea,2);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////


MENU_SETTIPO_MPPT::MENU_SETTIPO_MPPT(QObject * parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){
    setCanCaptureEvents(true);
    mppt->stopReset();
    tipo = 0;
}
void MENU_SETTIPO_MPPT::render(){
    QByteArray linea;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    if(mppt->getConvModo()){
        appendField(&linea,"CurrModo=","BUCK",40);
    }else{
        appendField(&linea,"CurrModo=","BOOST",40);
    }


    switch (tipo) {
    case 0:
        cursor0 = appendField(&linea,"SetModo=","BUCK",80);
        break;
    case 1:
        cursor0 = appendField(&linea,"SetModo=","BOOST",80);
        break;
    default:
        cursor0 = appendField(&linea,"SetModo=","SALIR",80);
        break;
    }


    if(captureEvents){
            lcd_enc->printLCDcursorAt(linea,2,cursor0);
    }else{
        lcd_enc->printLCD(linea,2);
    }

}
void MENU_SETTIPO_MPPT::onNewEnc(int delta){
    if(captureEvents){
        tipo += delta;
        while(tipo > 2) tipo = 0;
        while(tipo < 0) tipo = 2;
        render();
    }
}
void MENU_SETTIPO_MPPT::onNewSW(){
    if(captureEvents){
        switch(tipo){
        case 0:
            mppt->setConvModo(true); //true = BUCK
            break;
        case 1:
            mppt->setConvModo(false); //false = BOOST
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


/////////////////////////////////////////////////////////////////////////////////////////////////////////

MENU_SETCHMODE_MPPT::MENU_SETCHMODE_MPPT(QObject * parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){
    setCanCaptureEvents(true);
    mppt->stopReset();
    Chr_Mode = 0;
}
void MENU_SETCHMODE_MPPT::render(){
    QByteArray linea;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    if(mppt->isEnabled()){
        if(mppt->getModoByPass()){
            appendField(&linea,"CurrState=","BYPASS",40);
        }else{
            appendField(&linea,"CurrState=","ACTIVO",40);
        }

    }else{
        appendField(&linea,"CurrState=","DESACTIVADO",40);
    }


    switch (Chr_Mode) {
    case 0:
        cursor0 = appendField(&linea,"SettState=","DESACTIVADO",80);
        break;
    case 1:
        cursor0 = appendField(&linea,"SettState=","ACTIVO",80);
        break;
    case 2:
        cursor0 = appendField(&linea,"SettState=","BYPASS",80);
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

void MENU_SETCHMODE_MPPT::onNewEnc(int delta){
    if(captureEvents){
        Chr_Mode += delta;
        while(Chr_Mode > 3) Chr_Mode = 0;
        while(Chr_Mode < 0) Chr_Mode = 3;
        render();
    }
}

void MENU_SETCHMODE_MPPT::onNewSW(){
    if(captureEvents){
        switch(Chr_Mode){
        case 0:
            mppt->stopReset();
            break;
        case 1:
            mppt->start();
            break;
        case 2:
            mppt->start2ByPass();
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

MENU_SETACT_MPPT::MENU_SETACT_MPPT(QObject * parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){
    setCanCaptureEvents(true);
    Actuacion_L = 0.0;
}
void MENU_SETACT_MPPT::render(){
    QByteArray linea,relleno;

    linea = QByteArray("Vu=") + QByteArray::number(mppt->getVBUS(),'f',1);
    relleno.fill(' ',10-linea.count());
    linea += relleno;
    linea += QByteArray("Iu=") + QByteArray::number(mppt->getIBUS(),'f',2);
    relleno.fill(' ',20-linea.count());
    linea += relleno;
    linea += QByteArray("Ia=") + QByteArray::number(mppt->getIBAT(),'f',2);
    relleno.fill(' ',30-linea.count());
    linea += relleno;
    linea += QByteArray("Va=") + QByteArray::number(mppt->getVBAT(),'f',1);
    relleno.fill(' ',40-linea.count());
    linea += relleno;

    lcd_enc->printfProgreso(linea,Actuacion_L * 100.0);
}
void MENU_SETACT_MPPT::onNewEnc(int delta){
    float delta_f;

    if(captureEvents){
        delta_f = (float)delta;
        delta_f /= 1000.0;
        Actuacion_L += delta_f;
        if(Actuacion_L < 0.0) Actuacion_L = 0.0;
        if(Actuacion_L > 0.4) Actuacion_L = 0.4;

        if(mppt->isEnabled()){
            //printf("actuando MPPT con %.03f, con raw anterior = 0x%04X\n",Actuacion_L,mppt->getRawPwmVal());
            mppt->runUpToPwmVal(Actuacion_L);
        }else{
            printf("NOP!, mpptn desactivado\n");
        }
        render();
    }
}
void MENU_SETACT_MPPT::onNewSW(){
    if(captureEvents){
        captureEvents = false;
    } else {
        captureEvents = true;
    }
}



MENU_SETSAFE_MPPT::MENU_SETSAFE_MPPT(QObject * parent,BOOST * mppt_pr) : MENU_GENERAL_MPPT(parent,mppt_pr){
    setCanCaptureEvents(true);
    statSafe = true;
}
void MENU_SETSAFE_MPPT::render(){
    QByteArray linea;
    quint32 cursor0;

    if(!active) return;

    linea.clear();

    if (mppt->getSafeMode()) {
        appendField(&linea,"SwSafeModeCurr=","TRUE",25);
    }else{
        appendField(&linea,"SwSafeModeCurr=","FALSE",25);
    }

    appendField(&linea,"Iu=",mppt->getIBUS(),2,40,"[A]");

    if (statSafe) {
        cursor0 = appendField(&linea,"SwSafeModeSett=","TRUE",65);
    }else{
        cursor0 = appendField(&linea,"SwSafeModeSett=","FALSE",65);
    }

    appendField(&linea,"ILeg=",mppt->getILEG(),2,40,"[A]");

    if(captureEvents){
            lcd_enc->printLCDcursorAt(linea,2,cursor0);
    }else{
        lcd_enc->printLCD(linea,2);
    }

}
void MENU_SETSAFE_MPPT::onNewEnc(int delta){
    if(captureEvents){
        if(statSafe){
            statSafe = false;
        }else{
            statSafe = true;
        }
        mppt->setSafeMode(statSafe);
        render();
    }
}
void MENU_SETSAFE_MPPT::onNewSW(){
    if(captureEvents){
        captureEvents = false;
        render();

    } else {
        captureEvents = true;
        statSafe = mppt->getSafeMode();
        render();
    }
}

BOOST::BOOST(QObject *parent,quint32 pr_base_addr,QByteArray modo_pr) : QObject(parent)
{
    base_addr = pr_base_addr;
    memoria = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria, base_addr);

    modo = modo_pr;

    I_LEG = 0.0;
    I_BAT = 0.0;
    I_BUS = 0.0;
    V_BAT = 0.0;
    V_BUS = 0.0;

    I_LEGP_Set = 0.0;
    Actuacion = 0.0;
    convEn = false;
    modoSafe = true;
    Boost_Temp = 25.0;
    modoBuck_nBoost = true; //seteado a modo Buck

    modoByPass = false;

    menu_list = new QList<MENU_GENERAL_MPPT *>;
    menu_list->clear();

    isHot = false;
    desat_fault_L = false;
    desat_fault_H = false;
}



MENU_GENERAL_MPPT * BOOST::setLcd(LCD_ENC * pr_lcd_enc, LCD_MENU * taita,int idx){
    int i;

    menu_general_mppt = new MENU_GENERAL_MPPT(this,this);
    menu_general_mppt->setNombre(QString("LEG")+QString::number(idx+1));
    menu_general_mppt->setActive(false);
    menu_general_mppt->setLCD_ENC(pr_lcd_enc);
    menu_general_mppt->setTaita(taita);
    menu_list->append(menu_general_mppt);

    menu_valores1_mppt = new MENU_VALORES1_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_valores1_mppt,"VALORES_1");

    menu_valores2_mppt = new MENU_VALORES2_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_valores2_mppt,"VALORES_2");

    menu_alarmas_mppt = new MENU_ALARMAS_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_alarmas_mppt,"ALARMAS");

    if(modo != "debug") return menu_general_mppt;

    menu_settipo_mppt = new MENU_SETTIPO_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_settipo_mppt,"MODO CONVERTIDOR");

    menu_setchmode_mppt = new MENU_SETCHMODE_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setchmode_mppt,"ESTADO OPT");

    menu_setact_mppt = new MENU_SETACT_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setact_mppt,"ACTUACION");

    menu_setsafe_mppt = new MENU_SETSAFE_MPPT(this,this);
    appendMenu(pr_lcd_enc,taita,menu_setsafe_mppt,"MODO_SEGURO");

    return menu_general_mppt;

}

void BOOST::appendMenu(LCD_ENC * pr_lcd_enc, LCD_MENU * taita, MENU_GENERAL_MPPT * menu, QString nombre){
    menu->setNombre(nombre);
    menu->setActive(false);
    menu->setLCD_ENC(pr_lcd_enc);
    menu->setTaita(taita);
    menu_list->append(menu);
    menu_general_mppt->addToMenu(menu);
}


void BOOST::stopReset(){
    quint32 temp;
    DC_PWM_VAL = 0;
    temp = DC_CONF_SCLR;
    temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
    temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);
    DC_CONF = temp;

    temp = DC_OPT_MODO(DC_OPT_MODO_L1_ONLY);
    temp |= DC_OPT_PWM_VAL_LATCH_MODE;
    temp |= DC_OPT_MODO_FREQ(DC_OPT_MODO_FREQ_12K2_13B);

    //Configuraciones por logica negada en señales de disparo
    temp |= DC_OPT_L1_LOW_TRG_FAIL;
    temp |= DC_OPT_L1_UP_TRG_FAIL;
    temp |= DC_OPT_L1_LOW_TRG_NEG;
    temp |= DC_OPT_L1_UP_TRG_NEG;


    //En control por FPGA asume que la pierna no necesita inversion de logica de transistores
//    temp |= DC_OPT_SWAP_L1;
    //En la habilitacion se deja operar por hardware de fpga
//    temp |= DC_OPT_MODO_ACTUACION;
    //como los transistores no estan intercambiados, la corriente por la pierna se da en logica 0, ed.
    //cuando opera el transistor de abajo.
    temp |= DC_OPT_ICAPTURE_NEG;
    //La falla por desaturacion vienen con logica activa en 1, ed. en op normal esta en 0.
    temp |= DC_OPT_DESATURACION_L_POL;
    temp |= DC_OPT_DESATURACION_H_POL;

    temp |= DC_OPT_STOP_POL;


    DC_OPT = temp;

    temp = DC_DT_L1D_PS(DC_DT_2000n);
    temp |= DC_DT_L1U_PS(DC_DT_2000n);
    DC_DT = temp;


    convEn = false;
    modoByPass = false;

    emit resetFaults();
    DC_EN =  DC_EN_L1_EN_POL | DC_EN_L1_EN_VAL;

    desat_fault_L = false;
    desat_fault_H = false;

}

quint32 BOOST::getRawPwmVal(){
    return DC_PWM_VAL;
}

void BOOST::start(){
    quint32 temp;
    DC_PWM_VAL = 0;
    temp = DC_CONF_SCLR;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;
    temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
    temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);

    DC_CONF = temp;

    temp = DC_OPT_MODO(DC_OPT_MODO_L1_ONLY);
    temp |= DC_OPT_PWM_VAL_LATCH_MODE;
    temp |= DC_OPT_MODO_FREQ(DC_OPT_MODO_FREQ_12K2_13B);

    //Configuraciones por logica negada en señales de disparo
    temp |= DC_OPT_L1_LOW_TRG_FAIL;
    temp |= DC_OPT_L1_UP_TRG_FAIL;
    temp |= DC_OPT_L1_LOW_TRG_NEG;
    temp |= DC_OPT_L1_UP_TRG_NEG;

    //La falla por desaturacion vienen con logica activa en 1, ed. en op normal esta en 0.
    temp |= DC_OPT_DESATURACION_L_POL;
    temp |= DC_OPT_DESATURACION_H_POL;

#ifdef DESATURACION_AUTO_RESET
    temp |= DC_OPT_DESATURACION_L_AUTO_RESET;
    temp |= DC_OPT_DESATURACION_H_AUTO_RESET;
#endif

    temp |= DC_OPT_ICAPTURE_NEG;

    temp |= DC_OPT_STOP_POL;

    //si esta en modo boost, invierta las señales de disparo de los transistores
    if(!modoBuck_nBoost) temp |= DC_OPT_SWAP_L1;

    temp |= DC_OPT_L1_EN_2F1;
    temp |= DC_OPT_L1_EN_2F2;
    DC_OPT = temp;

    temp = DC_DT_L1D_PS(DC_DT_2000n);
    temp |= DC_DT_L1U_PS(DC_DT_2000n);
    DC_DT = temp;

    temp = DC_EN_L1_EN_VAL | DC_EN_L1_EN_POL;
    DC_EN = temp;

    convEn = true;
    I_LEGP_Set = 0.0;
    Actuacion = 0.0;
    modoSafe = false;
    last_fault = 0;
    fault = 0;
    updateMenuCount = 0;

   // emit setFaults();

}

void BOOST::start2Control(){
    quint32 temp;

    ////////////////////////////////////////////////////////////////////
    ////////// RESETEA Y PREPARA EL CONVERTIDOR  ///////////////////////
    ////////////////////////////////////////////////////////////////////

    DC_PWM_VAL = 0;
    temp = DC_CONF_SCLR;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;
    temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
    temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);

    DC_CONF = temp;


    ////////////////////////////////////////////////////////////////////
    ////////////////// SETEA MODOS DE OPERACION  ///////////////////////
    ////////////////////////////////////////////////////////////////////

    temp = DC_OPT_MODO(DC_OPT_MODO_L1_ONLY);
    temp |= DC_OPT_PWM_VAL_LATCH_MODE;
    temp |= DC_OPT_MODO_FREQ(DC_OPT_MODO_FREQ_12K2_13B);

    //Configuraciones por logica negada en señales de disparo
    temp |= DC_OPT_L1_LOW_TRG_FAIL;
    temp |= DC_OPT_L1_UP_TRG_FAIL;
    temp |= DC_OPT_L1_LOW_TRG_NEG;
    temp |= DC_OPT_L1_UP_TRG_NEG;

    //si esta en modo boost, invierta las señales de disparo de los transistores
    if(!modoBuck_nBoost) temp |= DC_OPT_SWAP_L1;

    temp |= DC_OPT_MODO_ACTUACION; //pasa a control por hardware desde la IP de Control
    //como los transistores no estan intercambiados, la corriente por la pierna se da en logica 0, ed.
    //cuando opera el transistor de abajo.
    temp |= DC_OPT_ICAPTURE_NEG;
    //La falla por desaturacion vienen con logica activa en 1, ed. en op normal esta en 0.
    temp |= DC_OPT_DESATURACION_L_POL;
    temp |= DC_OPT_DESATURACION_H_POL;   

    temp |= DC_OPT_STOP_POL;

    temp |= DC_OPT_L1_EN_2F1;
    temp |= DC_OPT_L1_EN_2F2;
    DC_OPT = temp;

    temp = DC_DT_L1D_PS(DC_DT_2000n);
    temp |= DC_DT_L1U_PS(DC_DT_2000n);
    DC_DT = temp;

    temp = DC_EN_L1_EN_VAL | DC_EN_L1_EN_POL;
    DC_EN = temp;

    ////////////////////////////////////////////////////////////////////
    //////////////////// ARRANCA EL CONVERTIDOR  ///////////////////////
    ////////////////////////////////////////////////////////////////////

    temp = DC_CONF_CE;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;
    temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
    temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);

    DC_CONF = temp;



    convEn = true;

    I_LEGP_Set = 0.0;
    Actuacion = 0.0;
    modoSafe = false;


    last_fault = 0;
    fault = 0;

    updateMenuCount = 0;

    emit setFaults();
}

void BOOST::start2ByPass(){
    quint32 temp;
    DC_PWM_VAL = 0;
    temp = DC_CONF_SCLR;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;
    temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
    temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);

    DC_CONF = temp;

    temp = DC_OPT_MODO(DC_OPT_MODO_L1_ONLY);
    temp |= DC_OPT_PWM_VAL_LATCH_MODE;
    temp |= DC_OPT_MODO_FREQ(DC_OPT_MODO_FREQ_12K2_13B);

    //Configuraciones por logica negada en señales de disparo
    temp |= DC_OPT_L1_LOW_TRG_FAIL;
    temp |= DC_OPT_L1_UP_TRG_FAIL;
    temp |= DC_OPT_L1_LOW_TRG_NEG;
    temp |= DC_OPT_L1_UP_TRG_NEG;

    //La falla por desaturacion vienen con logica activa en 1, ed. en op normal esta en 0.
    temp |= DC_OPT_DESATURACION_L_POL;
    temp |= DC_OPT_DESATURACION_H_POL;

#ifdef DESATURACION_AUTO_RESET
    temp |= DC_OPT_DESATURACION_L_AUTO_RESET;
    temp |= DC_OPT_DESATURACION_H_AUTO_RESET;
#endif

    temp |= DC_OPT_ICAPTURE_NEG;

    temp |= DC_OPT_STOP_POL;

    temp |= DC_OPT_L1_EN_2F1;
    temp |= DC_OPT_L1_EN_2F2;
    DC_OPT = temp;

    temp = DC_DT_L1D_PS(DC_DT_2000n);
    temp |= DC_DT_L1U_PS(DC_DT_2000n);
    DC_DT = temp;

    temp = DC_EN_L1_EN_VAL | DC_EN_L1_EN_POL;
    DC_EN = temp;

    convEn = true;
    I_LEGP_Set = 0.0;
    Actuacion = 0.0;
    modoSafe = false;
    last_fault = 0;
    fault = 0;
    updateMenuCount = 0;

    //arranca el switch superior fijo a conectado.
    temp = DC_CONF_CE;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;
    temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
    temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_ON);

    DC_CONF = temp;

    modoByPass = true;

 //   emit setFaults();

}



void BOOST::runUpToPwmVal(float pwmVal_p, bool modoSeguro){
    quint32 temp;
    float f_temp;
    float pwmVal;

    if(!convEn){
        printf("NOP!, mppt desactivado\n");
        return;
    }

//    if(bat1En || bat2En){
        pwmVal = pwmVal_p;
//    }else{
//        printf("NOP!, baterias desactivadas\n");
//        pwmVal = 0.0;
//    }

    f_temp = 32767.0*pwmVal;
    if(f_temp > 32767.0) f_temp = 32767.0;
    if(f_temp < 0.0) f_temp = 0.0;
    temp = (quint32)f_temp;
    if(temp > 0x00007FFF) temp = 0x00007FFF;
    if(temp > 0x80000000) temp = 0;

    DC_PWM_VAL = temp;

    temp = DC_CONF_CE;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;

    if(!modoBuck_nBoost){ //si esta en modo boost
        temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
        if(!modoSeguro){
            temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);
        }else{
            temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);
        }
    }else{//si esta en modo buck
        temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);
        if(!modoSeguro){
            temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
        }else{
            temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
        }
    }

    DC_CONF = temp;

}


void BOOST::runUpToPwmVal(float pwmVal_p){
    quint32 temp;
    float f_temp;
    float pwmVal;

    if(!convEn){
        printf("NOP!, mppt desactivado\n");
        return;
    }

//    if(bat1En || bat2En){
        pwmVal = pwmVal_p;
//    }else{
//        printf("NOP!, baterias desactivadas\n");
//        pwmVal = 0.0;
//    }

    f_temp = 32767.0*pwmVal;
    if(f_temp > 32767.0) f_temp = 32767.0;
    if(f_temp < 0.0) f_temp = 0.0;
    temp = (quint32)f_temp;
    if(temp > 0x00007FFF) temp = 0x00007FFF;
    if(temp > 0x80000000) temp = 0;

    DC_PWM_VAL = temp;

    temp = DC_CONF_CE;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;

    if(!modoBuck_nBoost){ //si esta en modo boost
        temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
        if(!modoSafe){
            temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);
        }else{
            temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);
        }
    }else{//si esta en modo buck
        temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);
        if(!modoSafe){
            temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
        }else{
            temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
        }
    }

    DC_CONF = temp;
}

void BOOST::runUpToPwmVal(){
    quint32 temp;
    float f_temp;
    float pwmVal;

    if(!convEn) return;

//    if(bat1En || bat2En){
        pwmVal = Actuacion;
//    }else{
//        pwmVal = 0.0;
//    }

    f_temp = 32767.0*pwmVal;
    if(f_temp > 32767.0) f_temp = 32767.0;
    if(f_temp < 0.0) f_temp = 0.0;
    temp = (quint32)f_temp;
    if(temp > 0x00007FFF) temp = 0x00007FFF;
    if(temp > 0x80000000) temp = 0;

    DC_PWM_VAL = temp;

    temp = DC_CONF_CE;
    temp |= DC_CONF_L1_LOW_TRG_EN;
    temp |= DC_CONF_L1_UP_TRG_EN;

    if(!modoBuck_nBoost){ //si esta en modo boost
        temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
        if(!modoSafe){
            temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);
        }else{
            temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_OFF);
        }
    }else{//si esta en modo buck
        temp |= DC_CONF_MODO_PIN_L1U(DC_CONF_MODO_PIN_TRG);
        if(!modoSafe){
            temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_TRG);
        }else{
            temp |= DC_CONF_MODO_PIN_L1D(DC_CONF_MODO_PIN_OFF);
        }
    }

    DC_CONF = temp;

}

void BOOST::runToILeg(float I_LEG_set){
    if(Boost_Temp > MAX_TEMP_BOOST){
        isHot = true;
    }
    if(Boost_Temp < NOTHOT_TEMP_BOOST){
        isHot = false;
    }

    if(!isHot){
        I_LEGP_Set = I_LEG_set;
    }else{//esta caliente al convertidor
        I_LEGP_Set = I_LEG_set/2.0;
    }

}

#define MAX_ACT_SET                 (0.5)// 44% 54V a 30V Pan//(0.36)//36% 54V en BAT y 35V en PAN
#define ACT_STEP_CTRL               (0.001) // va de 0.1% en 0.1%
#define MAX_I_LEG_2_SAFE            (1.0) // limite de corriente entre SAFE y usando ambos transistores
#define MPPT_MENU_MODULO            (25) //actualiza menus cada 0.5 seg app;

void BOOST::controlEvent(t_analog_val * v_analog, int ch){
    int i;
    MENU_GENERAL_MPPT * menu;

    V_BUS = v_analog->V_BUS;
    V_BAT = v_analog->V_BAT;
    I_BUS = v_analog->I_BUS;
    I_BAT = v_analog->I_BAT;

    switch(ch){
    case 0:
        I_LEG = v_analog->I_LEG1;
        Boost_Temp = v_analog->TEMP_LEG1;
        break;
    case 1:
        I_LEG = v_analog->I_LEG2;
        Boost_Temp = v_analog->TEMP_LEG2;
        break;
    default:
        printf("CONVERTIDOR %d INEXISTENTE\n EXIT!\n",ch);
        exit(0);
    }


    updateMenuCount++;
    if(!(updateMenuCount%MPPT_MENU_MODULO)){
        for(i=0;i<menu_list->count();i++){
            menu = menu_list->at(i);
            menu->on_update();
        }
    }

    if(modo == "debug"){
        if(DC_STAT & DC_STAT_FAIL_INT){
            printf("DRAMA! = 0x%08X\n",DC_STAT);
            stopReset();
        }
        return;
    }else if(modo == "normal"){
        fault = DC_STAT & DC_STAT_FAIL_ALL;
        if(fault & DC_STAT_FAIL_INT){
            if(fault != last_fault){
                last_fault = fault;
                emit faultIssued(DC_STAT);
            }
        }else{
            last_fault = fault;
        }

        if(fault & DC_STAT_DESAT_L_INT){
            if(!desat_fault_L){
                desat_fault_L = true;
                emit desatTransistor(1);
            }
        }
        if(fault & DC_STAT_DESAT_H_INT){
            if(!desat_fault_H){
                desat_fault_H = true;
                emit desatTransistor(2);
            }
        }


        //RUTINA DE CONTROL SINCRONICA CON FIN DE CONVERSION ADC
        if(convEn){
///Codigo previo a control por FPGA
/*
            if(V_FTE > 20.0){
                if(I_LEGP_Set < I_CHR){
                    Actuacion -= ACT_STEP_CTRL;
                }else{
                    Actuacion += ACT_STEP_CTRL;
                }
            }else{
                Actuacion = 0.0;
            }

            if(Actuacion < 0.0) Actuacion = 0.0;
            if(Actuacion > MAX_ACT_SET) Actuacion = MAX_ACT_SET;

            if(I_LEG > MAX_I_LEG_2_SAFE){
                modoSafe = false;
            }else{
                modoSafe = true;
            }
            runUpToPwmVal(Actuacion,modoSafe);
*/
        }
    }else{//modo fte
        fault = DC_STAT & DC_STAT_FAIL_ALL;
        if(fault & DC_STAT_FAIL_INT){
            if(fault != last_fault){
                last_fault = fault;
                emit faultIssued(DC_STAT);
            }
        }else{
            last_fault = fault;
        }

        if(fault & DC_STAT_DESAT_L_INT){
            if(!desat_fault_L){
                desat_fault_L = true;
                emit desatTransistor(1);
            }
        }
        if(fault & DC_STAT_DESAT_H_INT){
            if(!desat_fault_H){
                desat_fault_H = true;
                emit desatTransistor(2);
            }
        }

        if(convEn){
///Codigo previo a control por FPGA
/*
            if(V_FTE > 20.0){
                if(I_LEGP_Set < I_CHR){
                    Actuacion -= ACT_STEP_CTRL;
                }else{
                    Actuacion += ACT_STEP_CTRL;
                }
            }else{
                Actuacion = 0.0;
            }
            if(Actuacion < 0.0) Actuacion = 0.0;
            if(Actuacion > MAX_ACT_SET) Actuacion = MAX_ACT_SET;

            if(I_LEG > MAX_I_LEG_2_SAFE){
                modoSafe = false;
            }else{
                modoSafe = true;
            }
            runUpToPwmVal(Actuacion,modoSafe);
*/
        }
    }
}


QByteArray BOOST::printStatus(){

    QByteArray linea,puntoComa;

    puntoComa = QByteArray(";");

    linea.clear();

    if(convEn) linea += QByteArray("ON;");
    else linea += QByteArray("OFF;");

    linea += QByteArray::number(V_BUS,'f',2) + puntoComa;
    linea += QByteArray::number(I_BUS,'f',2) + puntoComa;
    linea += QByteArray::number(V_BAT,'f',2) + puntoComa;
    linea += QByteArray::number(I_LEG,'f',2) + puntoComa;
    linea += QByteArray::number(I_BAT,'f',2) + puntoComa;
    linea += QByteArray::number(I_LEGP_Set,'f',2) + puntoComa;
    linea += QByteArray::number(Actuacion,'f',3) + puntoComa;
    linea += QByteArray::number(Boost_Temp,'f',0) + puntoComa;

    if(modoSafe) linea += QByteArray("Safe;");
    else linea += QByteArray("nonSafe;");
    if(isHot) linea += QByteArray("HOT");
    else linea += QByteArray("notHOT");

    return linea;
}

void BOOST::logBoost(int mppt_idx){

    QByteArray linea,puntoComa;

    linea = printStatus();

    if(modo=="debug"){
        puntoComa = QByteArray("DBG_MPPT")+QByteArray::number(mppt_idx+1);
    }else{
        puntoComa = QByteArray("MPPT")+QByteArray::number(mppt_idx+1);
    }
    emit append2Log(puntoComa,linea);
}


dcIn_ctrl::dcIn_ctrl(QObject *parent, quint32 pr_base_addr_fault, QByteArray modo_pr) : QObject(parent)
{

    base_addr_fault = pr_base_addr_fault;
    memoria_fault = open("/dev/mem",O_RDWR|O_SYNC);
    mem_point_fault = (quint32 *)mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, memoria_fault, base_addr_fault);

    analog_val = NULL;
    modo = modo_pr;

    faults_shadow = 0;
    faults_shadow23 = 0;
    FAULT_1_0 = 0;
    FAULT_3_2 = 0;

    boost1 = new BOOST(this,0x43c40000,modo);
    boost2 = new BOOST(this,0x43c60000,modo);

    connect(boost1,SIGNAL(resetFaults()),this,SLOT(resetFault1()));
    connect(boost1,SIGNAL(resetFaults()),this,SLOT(resetFault2()));
    connect(boost2,SIGNAL(resetFaults()),this,SLOT(resetFault1()));
    connect(boost2,SIGNAL(resetFaults()),this,SLOT(resetFault2()));

#ifndef DCDC_SETFAULTS_EXT
    connect(boost1,SIGNAL(setFaults()),this,SLOT(setFault1()));
    connect(boost1,SIGNAL(setFaults()),this,SLOT(setFault2()));
    connect(boost2,SIGNAL(setFaults()),this,SLOT(setFault1()));
    connect(boost2,SIGNAL(setFaults()),this,SLOT(setFault2()));
#endif

    connect(boost1,SIGNAL(append2Log(QByteArray,QByteArray)),this,SLOT(logHub(QByteArray,QByteArray)));
    connect(boost2,SIGNAL(append2Log(QByteArray,QByteArray)),this,SLOT(logHub(QByteArray,QByteArray)));

    boost1->stopReset();
    boost2->stopReset();
}


void dcIn_ctrl::setAnalogInfo(t_analog_val * analog_val_p){
    analog_val = analog_val_p;
}

void dcIn_ctrl::newAdc(){
    if(analog_val == NULL) return;
    boost1->controlEvent(analog_val,0);
    boost2->controlEvent(analog_val,1);
}

void dcIn_ctrl::logHub(QByteArray Head, QByteArray linea){
    emit append2Log(Head,linea);
}

void dcIn_ctrl::logAll(){
    boost1->logBoost(0);
    boost2->logBoost(1);
}

void dcIn_ctrl::setFault1(){
//    resetFault1();

    quint32 temp;
    temp = FAULT_I_BUS;
    temp |= FAULT_I_BAT;
    faults_shadow &= 0xFFFF0000;
    faults_shadow |= FAULT_DOWN(temp);
    FAULT_1_0 = faults_shadow;
}

void dcIn_ctrl::setFault2(){
//    resetFault2();

    quint32 temp;
    temp = FAULT_I_LEG1;
    temp |= FAULT_I_LEG2;
    faults_shadow &= 0x0000FFFF;
    faults_shadow |= FAULT_UP(temp);
    FAULT_1_0 = faults_shadow;

}

void dcIn_ctrl::resetFault1(){
    faults_shadow &= 0xFFFF0000;
    FAULT_1_0 = faults_shadow;
}

void dcIn_ctrl::resetFault2(){
    faults_shadow &= 0x0000FFFF;
    FAULT_1_0 = faults_shadow;
}


void dcIn_ctrl::onPoweOff(){
    //Prepara el rebooteo del micro del inversor
    boost1->stopReset();
    boost2->stopReset();
}



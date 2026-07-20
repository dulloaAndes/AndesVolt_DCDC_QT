#include "lcd_menu.h"
#include <QByteArray>
#include <stdio.h>

LCD_MENU::LCD_MENU(QObject *parent) : QObject(parent)
{
    nombre = QString("No Name");
    menu =  new QList<LCD_MENU *>;
    menu->clear();
    taita = NULL;
    lcd_enc = NULL;
    active = false;
    last_menuPos = 0;
    captureEvents = false;
    canCaptureEvents = false;
}

void LCD_MENU::on_update(){
    if (active) render();

}

void LCD_MENU::render(){
    QByteArray txt,relleno;
    int diff;
    txt = QByteArray("NO RENDER");
    diff = txt.count();
    diff = 80 - diff;
    relleno.fill(' ',diff);
    txt += relleno;
    lcd_enc->printLCD(txt,2);
}


void LCD_MENU::onNewEnc(int delta){

}

void LCD_MENU::onNewSW(){
    captureEvents = false;
}


quint32 LCD_MENU::appendField(QByteArray * linea, QByteArray nombre,QByteArray valor, quint32 fill){
    QByteArray relleno;
    quint32 cursorPos;
    linea->append(nombre);
    cursorPos = linea->count();
    linea->append(valor);
    relleno.fill(' ',fill-linea->count());
    linea->append(relleno);
    cursorPos--;
    return cursorPos;
    /*temp = cursorPos / 40;
    cursorPos %= 40;
    if(temp) return (cursorPos + 64);
    return cursorPos;*/
}

quint32 LCD_MENU::appendField(QByteArray * linea, QByteArray nombre, int valor, quint32 fill,QByteArray unidad){
    QByteArray relleno;
    quint32 cursorPos;
    linea->append(nombre);
    cursorPos = linea->count();
    linea->append(QByteArray::number(valor));
    linea->append(unidad);
    relleno.fill(' ',fill-linea->count());
    linea->append(relleno);
    cursorPos--;
    return cursorPos;
/*    temp = cursorPos / 40;
    cursorPos %= 40;
    if(temp) return (cursorPos + 64);
    return cursorPos;*/
}

quint32 LCD_MENU::appendField(QByteArray * linea, QByteArray nombre, float valor, quint32 dig, quint32 fill, QByteArray unidad){
    QByteArray relleno;
    quint32 cursorPos;
    linea->append(nombre);
    cursorPos = linea->count();
    linea->append(QByteArray::number(valor,'f',dig));
    linea->append(unidad);
    relleno.fill(' ',fill-linea->count());
    linea->append(relleno);
    cursorPos--;
    return cursorPos;
/*    temp = cursorPos / 40;
    cursorPos %= 40;
    if(temp) return (cursorPos + 64);
    return cursorPos;*/
}





LCD_MAIN_MENU::LCD_MAIN_MENU(QObject * parent) : LCD_MENU(parent)
{
    mainTxt = QString("NO TEXT");
    estadoTxt = QString("NO STATE");
    menuPos = 0;
    menuActivo = this->getMenu();
    wActivo = NULL;
    setTaita(this);
}


QByteArray LCD_MAIN_MENU::makeMenu(){
    QByteArray texto,relleno;
    LCD_MENU *actual;
    int i,diff;
    int pos0 = -1;
    int last_pos = 0;
    for(i=0;i<menuActivo->count();i++){
        last_pos = texto.count();
        if(i==menuPos){
            pos0 = texto.count();
            texto += QByteArray("->");
            actual = (*menuActivo)[i];
            texto += actual->getNombre().toLatin1();
            texto += QByteArray("<-|");
        }else{
            actual = (*menuActivo)[i];
            texto += actual->getNombre().toLatin1();
            texto += QByteArray("|");
        }
    }
    if(menuActivo == this->getMenu()){
        if(pos0 == -1){
            pos0 = last_pos;
        }
    }else{
        if(pos0 == -1){
            pos0 = texto.count();
            texto += QByteArray("->BACK");
        }else{
            texto += QByteArray("|BACK");
        }
    }
    diff = pos0 - MAIN_MENU_CENTER;
    if(diff >= 0){
        texto.remove(0,diff);
    }else{
        relleno.fill(' ',-diff);
        texto.prepend(relleno);
    }
    diff = 40 - texto.count();
    if(diff < 0){
        texto.remove(40,-diff);
    }else{
        relleno.fill(' ',diff);
        texto += relleno;
    }
    return texto;
}

void LCD_MAIN_MENU::render(){
    QByteArray texto,relleno;
    int diff;
    texto = mainTxt.toLatin1();
    diff = texto.count();
    diff = MAIN_TXT_2_ESTADO-diff;
    relleno.fill(' ',diff);
    texto += relleno;
    texto += estadoTxt.toLatin1();
    diff = texto.count();
    diff = 40-diff;
    relleno.fill(' ',diff);
    texto += relleno;
    if(menuActivo->count()){
        texto += makeMenu();
    }else{
        relleno.fill(' ',40);
        texto += relleno;
    }
    lcd_enc->printLCD(texto,1);
}

void LCD_MAIN_MENU::onNewEnc(int delta){
    if(wActivo->getCanCaptureEvents() && wActivo->getCaptureEvents()){
        wActivo->onNewEnc(delta);
        return;
    }
    menuPos += delta;
    if(menuPos < 0){
        menuPos = menuActivo->count()+1+menuPos;
        if(menuPos < 0) menuPos = menuActivo->count();
    }
    if(menuPos > menuActivo->count()){
        menuPos = menuPos - menuActivo->count() - 1;
        if(menuPos > menuActivo->count()) menuPos = 0;
    }
    if(menuPos < menuActivo->count()){
        wActivo->setActive(false);
        wActivo = (*menuActivo)[menuPos];
        wActivo->setActive(true);
        wActivo->on_update();
    }

    render();
}

void LCD_MAIN_MENU::onNewSW(){
    if(menuPos < menuActivo->count()){
        if(wActivo->getCanCaptureEvents()){
            wActivo->onNewSW();
            return;
        }
        if(wActivo->getMenu()->count() > 0){
            menuActivo = wActivo->getMenu();
            wActivo->setActive(false);
            wActivo = (*menuActivo)[0];
            wActivo->getTaita()->saveLastMenuPos(menuPos);
            menuPos = 0;
            wActivo->setActive(true);
            wActivo->on_update();
        }
    }else{
        menuActivo = wActivo->getTaita()->getMenu();
        wActivo->setActive(false);
        menuPos = wActivo->getTaita()->getLastMenuPos();
        if(menuPos>=menuActivo->count()) menuPos = 0;
        wActivo = (*menuActivo)[menuPos];
        wActivo->setActive(true);
        wActivo->on_update();
    }
    render();
}







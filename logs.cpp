#include <QList>
#include "logs.h"
#include <stdio.h>
#include <math.h>

LOGS::LOGS(QObject *parent, QByteArray dir_name_p, QByteArray modo_p, int bat_count_pr) : ArchivoTexto(parent,dir_name_p,"tvl","Log")
{
    bat_count = bat_count_pr;
    modo = modo_p;

    ultimoDatoIntegrador.clear();


}


void LOGS::doWithLast(){
    QFile archi;
    QStringList fileRecords;
    QList<QByteArray> campos;
    QString fileData;
    QByteArray campo;
    bool ok;
    quint32 valor_integ;
    int b;


    if(fname_last == QString()){
        return;
    }


    archi.setFileName(fname_last);
    if(!archi.open(QIODevice::ReadOnly)){
        printf("No se pudo abrir el archivo %s\n",fname_last.toLatin1().data());
        return;
    }
    fileData = QString(archi.readAll());
    archi.close();

    for(b=0;b<bat_count;b++){
        fileRecords = fileData.split(QByteArray("BAT")+QByteArray::number(b+1)+QByteArray(";"));
        if(fileRecords.count() < 1){
            ultimoDatoIntegrador.append(0);
            printf("No se encontraron registros de BAT%d en %s\n",b+1,fname_last.toLatin1().data());
            continue;
        }
        campos = fileRecords.last().toLatin1().split(';');
        if(campos.count() < 1){
            ultimoDatoIntegrador.append(0);
            printf("Ultimo registro de BAT%d en %s no tiene data\n",b+1,fname_last.toLatin1().data());
            continue;
        }

        campo = campos[0];
        valor_integ = campo.toUInt(&ok);
        if(!ok){
            ultimoDatoIntegrador.append(0);
            printf("Ultimo registro de BAT%d en %s no tiene datos de integrador en formato UInt, valor=%s\n",b+1,fname_last.toLatin1().data(),campo.data());
            continue;
        }
        ultimoDatoIntegrador.append(valor_integ);
        printf("Ultimo registro de BAT%d en %s = %d\n",b+1,fname_last.toLatin1().data(),valor_integ);
    }
}





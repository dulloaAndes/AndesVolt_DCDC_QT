#ifndef LOGS_H
#define LOGS_H

#include <QObject>
#include <QList>
#include "archivotexto.h"
#include "bms_ctrl.h"
#include "controlmaquina.h"
#include "analog.h"

class LOGS : public ArchivoTexto
{
    Q_OBJECT
public:
    explicit LOGS(QObject *parent = 0,QByteArray dir_name_p = QByteArray(),QByteArray modo_p=QByteArray("normal"),int bat_count_pr=0);




    QList<quint32> getLastIntegVal(){return ultimoDatoIntegrador;}

    virtual void doWithLast();

protected:
    int bat_count;
private:



    QByteArray modo;

    QList<quint32> ultimoDatoIntegrador;

signals:

public slots:



};

#endif // LOGS_H

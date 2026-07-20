#ifndef ARCHIVOTEXTO_H
#define ARCHIVOTEXTO_H

#include <QObject>
#include <QByteArray>
#include <QString>
#include <QList>
#include <QDateTime>
#include <QFile>
#include <QDir>
#include <QFileInfo>


#define MAX_LOG_DISK_SIZE       (1024*1024*1024) // 1GB de logs
//#define MAX_LOG_DISK_SIZE       (1024*256) // 256KB de logs
#define MAX_LOG_FILE_SIZE       (1024*100) //archivos de 100KB

class ArchivoTexto : public QObject
{
    Q_OBJECT
public:
    explicit ArchivoTexto(QObject *parent = 0,QByteArray dir_name_p = QByteArray(),QByteArray extension_p = QByteArray(),QByteArray naturaleza_p = QByteArray());

protected:
    QByteArray dir_name;
    QDir directorio;
    QStringList filtro;
    QFileInfoList lista_archivos;

    quint32 base_log_size;
    quint32 file_log_size;
    quint32 curren_log_idx;

    QString current_file_name;
    QString extension;
    QByteArray naturaleza;

    void setNewFile(quint32 idx);
    void removeOldFile();

    QString fname_last;

signals:

public slots:
    void append2File(QByteArray tag, QByteArray data);

};

#endif // ARCHIVOTEXTO_H

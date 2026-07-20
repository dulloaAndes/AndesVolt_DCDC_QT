#include "archivotexto.h"

ArchivoTexto::ArchivoTexto(QObject *parent, QByteArray dir_name_p, QByteArray extension_p, QByteArray naturaleza_p) : QObject(parent)
{
    QString nombre;
    bool ok;
    int i;

    extension = QString(extension_p);
    naturaleza = naturaleza_p;
    dir_name = dir_name_p;
    directorio = QDir(QString(dir_name));
    if(!directorio.mkpath(QString(dir_name))){
        printf("No se pudo crear Directorio para %s\n",naturaleza.data());
        return;
    }
    filtro << (QString("*.")+extension);
    lista_archivos = directorio.entryInfoList(filtro,QDir::Files,QDir::Name);


    base_log_size = 0;
    file_log_size = 0;
    curren_log_idx = 0;

    fname_last = QString();

    for(i=0;i<lista_archivos.count();i++){
        base_log_size += lista_archivos[i].size();
    }

    ok = false;

    for(i=lista_archivos.count()-1;i >= 0;i--){
        nombre = lista_archivos[i].baseName();
        curren_log_idx = nombre.toULong(&ok,16);
        if(!ok){
            base_log_size -= lista_archivos[i].size();
            QFile::remove(lista_archivos[i].filePath());
            lista_archivos.removeAt(i);
        }else{
            fname_last = lista_archivos[i].filePath();
            curren_log_idx++;
            break;
        }
    }

    if(!ok){
        curren_log_idx = 0;
    }

    setNewFile(curren_log_idx);

}

void ArchivoTexto::setNewFile(quint32 idx){
    QString nombre,zeros;
    current_file_name = directorio.absolutePath();
    if(current_file_name.at(current_file_name.count()-1) != '/'){
        current_file_name += QString("/");
    }
    nombre = QString::number(idx,16).toUpper();
    zeros.clear();
    zeros.fill('0',8-nombre.count());
    current_file_name += zeros+nombre+(QString(".")+extension);
    base_log_size += file_log_size;
    file_log_size = 0;
    printf("Total %s Size = %d  Current %s File = %s\n",naturaleza.data(),base_log_size,naturaleza.data(),current_file_name.toLatin1().data());
}


void ArchivoTexto::removeOldFile(){
    lista_archivos = directorio.entryInfoList(filtro,QDir::Files,QDir::Name);
    if(lista_archivos.count() > 1){
        base_log_size -= lista_archivos[0].size();
        QFile::remove(lista_archivos[0].filePath());
        lista_archivos.removeAt(0);
    }
}


void ArchivoTexto::append2File(QByteArray tag,QByteArray data){
    QFile archi;
    QDateTime momento;
    QByteArray toFile;

    if(!directorio.exists()){
        printf("no se pueden guardar %s\n",naturaleza.data());
        return;
    }
    archi.setFileName(current_file_name);
    if(!archi.open(QIODevice::Append)){
        printf("No se pudo abrir el archivo %s %s\n",naturaleza.data(),current_file_name.toLatin1().data());
        return;
    }
    momento = QDateTime::currentDateTime();
    toFile = momento.toString(Qt::ISODate).toLatin1() + QByteArray(";");
    toFile += tag + QByteArray(";");
    toFile += data + QByteArray("\n");
    archi.write(toFile);
    archi.flush();
    file_log_size += toFile.count();
    archi.close();
    if(file_log_size > MAX_LOG_FILE_SIZE){
        curren_log_idx++;
        setNewFile(curren_log_idx);
    }
    if(base_log_size > MAX_LOG_DISK_SIZE){
        removeOldFile();
    }
}

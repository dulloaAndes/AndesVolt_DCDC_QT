#include <stdio.h>
#include <QCoreApplication>
#include <QList>
#include <QByteArray>

#include "principal.h"

//CONFIG BATERIAS:
//CONFIG BATERIAS:

//CONFIG BMS:
//CONFIG BMS:

void print_help(){
    printf("USO:\n\n");
    printf("./AndesVolt_CarroLuz01 [MODO] [RUTA LOGS] [BAT_CONFIG...] [BMS_CONFIG...]\n\n");
    printf("[MODO]          = normal, debug\n");
    printf("[RUTA LOGS]     = Ruta absoluta a directorio existente en el sistema\n");
    printf("                  con permiso de escritura.\n");
    printf("[BAT_CONFIG...] = \n");
    printf("     B:L_4_6.0 = Bateria de celdas de Life de 4 pilas de 6.0 Ah\n");
    printf("     B:N_16_2.5 = Bateria de celdas de NMC de 16 pilas de 2.5 Ah\n");
    printf("[BMS_CONFIG...] = \n");
    printf("     0:11111111 = 8 celdas, de la 0 a la 7 en la bateria 0\n");
    printf("     1:110101100101 = 8 celdas, en las posiciones 0-1,3,5-6,9,11 en la bateria 1\n");
    printf("Ejemplos:\n\n");
    printf("./AndesVolt_CarroLuz01 normal /ruta/logs B:L_16_6.0 B:L_16_6.0 0:11111111 0:11111110 1:11111111 1:11111110\n");
    printf("./AndesVolt_CarroLuz01 debug /ruta/logs B:N_32_2.5 B:N_32_2.5 B:N_32_2.5 0:11111111 1:11111111 2:11111111\n\n");
}

int main(int argc, char *argv[])
{
    QList<QByteArray> batConfig;
    QByteArray temp;
    int i;

    QCoreApplication a(argc, argv);

    if(argc < 5){
        print_help();
        exit(0);
    }

    batConfig.clear();
    for(i=3;i<argc;i++){
        temp = QByteArray(argv[i]);
        batConfig.append(temp);
    }

    Principal * p = new Principal(0,QByteArray(argv[1]),QByteArray(argv[2]),batConfig);

    return a.exec();
}


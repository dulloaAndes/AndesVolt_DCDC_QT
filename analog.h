#ifndef ANALOG_H
#define ANALOG_H

#include <QObject>
#include <QTimer>

#define ADC_MASK(b)    (0x00000001 << b)
/*
#define CH_1A           (0)
#define CH_1B           (1)
#define CH_2A           (2)
#define CH_2B           (3)
#define CH_3A           (4)
#define CH_3B           (5)
#define CH_4A           (6)
#define CH_4B           (7)
*/


#define CH_0A           (0)
#define CH_0B           (1)
#define CH_1A           (2)
#define CH_1B           (3)//
#define CH_2A           (4)
#define CH_2B           (5)//
#define CH_3A           (6)//
#define CH_3B           (7)//
#define CH_4A           (8)//
#define CH_4B           (9)
#define CH_5A           (10)
#define CH_5B           (11)//
#define CH_6A           (12)
#define CH_6B           (13)
#define CH_7A           (14)
#define CH_7B           (15)




#define CH_I_LEG1       CH_1A
#define CH_I_LEG2       CH_1B
#define CH_I_BAT        CH_2A
#define CH_I_BUS        CH_2B
#define CH_T_LEG2       CH_3A
#define CH_T_LEG1       CH_3B
#define CH_T_BRD        CH_4A
#define CH_T_12REF      CH_4B
/*
#define ADC_RAW_VAL(c)   (*(mem_point+c))
#define ADC_CTRL         (*(mem_point+17))
#define ADC_CONF        (*(mem_point+15))
#define ADC_FAULT_STATE  (*(mem_point+16))
#define ADC_FAULT_VAL    (*(mem_point+14))

#define ADC_CTRL_ECE        ADC_MASK(4)
#define ADC_CTRL_DCE        ADC_MASK(0)
#define ADC_CTRL_ESCLR      ADC_MASK(24)
#define ADC_CTRL_DSCLR      ADC_MASK(28)


#define ADC_CONF_CE             ADC_MASK(0)
#define ADC_CONF_SCLR           ADC_MASK(1)
#define ADC_CONF_SCLR_INI       ADC_MASK(2)
#define ADC_CONF_HW_RNGSE_0     ADC_MASK(4)
#define ADC_CONF_HW_RNGSE_1     ADC_MASK(5)
*/


#define ADC_RAW_VAL(c)   (*(mem_point+c))
#define ADC_AVE_SET(c)   (*(mem_point+c+16))
#define ADC_INST_SET(c)  (*(mem_point+c+32))

#define ADC_CTRL         (*(mem_point+60))

//#define ADC_PINES        (*(mem_point+61)) //Algo paso con el cambio de Vivado y se fue a una version antigua del IP ADC
#define ADC_CONF        (*(mem_point+61))

#define ADC_FAULT_STATE  (*(mem_point+62))
#define ADC_FAULT_VAL    (*(mem_point+63))

#define ADC_CTRL_ECE        ADC_MASK(4)
#define ADC_CTRL_DCE        ADC_MASK(0)
#define ADC_CTRL_ESCLR      ADC_MASK(24)
#define ADC_CTRL_DSCLR      ADC_MASK(28)


#define ADC_CONF_CE             ADC_MASK(0)
#define ADC_CONF_SCLR           ADC_MASK(1)
#define ADC_CONF_SCLR_INI       ADC_MASK(2)
#define ADC_CONF_HW_RNGSE_0     ADC_MASK(4)
#define ADC_CONF_HW_RNGSE_1     ADC_MASK(5)

#define ADC_HW_MODE             (ADC_CONF_HW_RNGSE_1 | ADC_CONF_HW_RNGSE_0) //+/- 10V

#define ADC_MAX_RAW             (32767.0)
#define ADC_REF_RANGE           (10.0)
#define ADC_I_GAIN              (0.025*12.0) //Amperes -> Volts en ADC // = 0.3, sensibilidad del LEM x Ganancia AO.
#define ADC_I_DIV               (1.0/ADC_I_GAIN)

#define SDCH_V_BAT          (0)
#define SDCH_V_BUS          (1)
#define SD_RAW_VAL(c)       (*(mem_point_sd+c))
#define SD_AVE_LIMITS(c)    (*(mem_point_sd+c+2))
#define SD_INST_LIMITS(c)   (*(mem_point_sd+c+4))

#define SD_CTRL             (*(mem_point_sd+6))
#define SD_CTRL_CE          (0x00000001)
#define SD_CTRL_SCLR        (0x00000010)
#define SD_FAULT            (*(mem_point_sd+7))

#define SD_V_GAIN           (358.426/(358.426+8*82000.0)) //Volt Real -> Volts en ADC // 5.46e-4 = divisor de voltaje
#define SD_MAX_RAW          (32767.0)
#define SD_REF_RANGE        (0.32)


#define SCH_V_BAT       (0)
#define SCH_V_BUS       (1)
#define SCH_I_BAT       (2)
#define SCH_I_BUS       (3)
#define SCH_I_LEG1      (4)
#define SCH_I_LEG2      (5)

#define SC_VAL(c)           (*(mem_point_sc_fp+c))
#define SC_FAIL(c)          (*(mem_point_sc_fp+c+6))
#define SC_OFFSET(c)        (*(mem_point_sc_fp+c+12))
#define SC_ESCALA(c)        (*(mem_point_sc_fp+c+18))

#define SC_ESC_I            ((ADC_REF_RANGE)/(ADC_MAX_RAW*ADC_I_GAIN))
#define SC_ESC_V            ((SD_REF_RANGE)/(SD_MAX_RAW*SD_V_GAIN))



typedef enum {ais_none=0,ais_1nReset=1,ais_1conf=2,ais_2conf=3,ais_3conf=4,ais_conv=5} t_adc_init_state;



typedef struct{    
    float I_LEG1;
    float I_LEG1_offset;
    float I_LEG2;
    float I_LEG2_offset;
    float I_BAT;
    float I_BAT_offset;
    float I_BUS;
    float I_BUS_offset;
    float V_BAT;
    float V_BUS;
    float TEMP_LEG1;
    float TEMP_LEG2;
    float TEMP_CTR_BRD;
    float TEMP_EX_REF;
} t_analog_val;


class Analog : public QObject
{
    Q_OBJECT
public:
    explicit Analog(QObject *parent = 0,quint32 pr_base_addr = 0,quint32 pr_base_addr_sd = 0,quint32 pr_base_addr_sc = 0);

    volatile quint32 * mem_point;
    quint32 memoria;
    quint32 base_addr;

    volatile quint32 * mem_point_sc;
    volatile float * mem_point_sc_fp;
    quint32 memoria_sc;
    quint32 base_addr_sc;

    volatile quint32 * mem_point_sd;
    quint32 memoria_sd;
    quint32 base_addr_sd;

    QTimer *timer;
    t_analog_val analog_val;

    void setAdcAveLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset);
    void setAdcInstLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset);
    void setSdAveLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset);
    void setSdInstLimits(int ch, float minVal_F, float maxVal_F, float gain, float offset);

    void setConf(int ch, float offset, float escala);

    quint32 getRawVal(int ch);
    qint16 getRawIntVal(int ch);

    float getVal(int sch);
    float getFailVal(int sch);

    bool isAdcOk(){return adc_corriendo;}

    t_analog_val * getAnalogInfo() {return &analog_val;}


private:
    t_adc_init_state init_state;
    bool adc_corriendo;
    qint8 tablaTempMayor1(int RtdivR0cuad_x10);
    qint8 tablaTempMenor1(int RtdivR0x200);
    float calcTemp(int ch);
    bool calib_conv;
    QByteArray logLine();
//    void ADC_AVE_SET(quint32 registro,quint32 valor);
//    void ADC_INST_SET(quint32 registro,quint32 valor);
signals:
    void adc_ok();
    void newAdc();
    void newCorrientes(float Ibat);
    void append2Log(QByteArray, QByteArray);
public slots:
    void on_timeout();

    ///////////CONECTAR CON LOS MODULOS CORRESPONDIENTES
    ///

    //2021-07-26: modificacion de calibracion automatica a manual
    void setCalib(bool calib);
    void saveCalib();
    void loadCalib();
/*
    void setCalibBat1(bool calib);
    void setCalibBat2(bool calib);
    void setCconverter1(bool calib);
    void setCconverter2(bool calib);
*/

    void logFail();
};

#endif // ANALOG_H

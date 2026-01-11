#pragma once

#include <QThread>
#include <QTimer>
#include <QtPlugin>
#include "QZmqPush.h"
#include "OSModuleCalc_global.h"

class OSDataSet;

class OSMODULECALC_EXPORT OSModuleCalc : public QThread
{
    Q_OBJECT

    Q_PROPERTY(int timeperiod READ timePeriod WRITE setTimePeriod)

public:
    OSModuleCalc();

    //获得当前Module运行周期，单位ms
    int timePeriod();

    //设置当前Module运行周期，单位ms
    void setTimePeriod(int);

    //设置数据缓存区句柄
    void setDataSetHandle(OSDataSet*);

    //设置zmq消息中间件句柄
    void setContext(QZmqContext*);

private slots:
    void timeout();

protected:
    //计算实现函数
    virtual void calcInstance() = 0;

    //从数据集中通过关键字获得数值
    double getData(const QString& strKey);

#pragma pack(push,1)
    typedef struct
    {
        unsigned char u8Resi[2];                //预留
        unsigned char u4IDSubSys:4;             //分系统编号
        unsigned char u4VechileId:4;            //车型代码
        unsigned char u8IDParts;                //功能单体代码
        unsigned char u4LevelWarning:4;         //告警等级
        unsigned char u4PositionMaintance:4;    //维修位置
        unsigned char u8ModeError;              //故障模式
        unsigned char u8IDDescription;          //详情代码
        unsigned char u4CodeType:4;             //代码类型
        unsigned char u4IDSource:4;             //信息源编码
    }STRU_ERROR_INFO;

    typedef struct
    {
        unsigned char u8Resi[2];                //预留
        unsigned char u4IDSubSys:4;             //分系统编号
        unsigned char u4VechileId:4;            //车型代码
        unsigned char u8IDParts;                //功能单体代码
        unsigned char u4MaintanenceReason:4;    //保养依据
        unsigned char u4PositionMaintance:4;    //维修位置
        unsigned char u4Resi2:4;                //
        unsigned char u4LevelWarning:4;         //告警等级
        unsigned char u8IDDescription;          //详情代码
        unsigned char u4CodeType:4;             //代码类型
        unsigned char u4Resi3:4;                //
    }STRU_MAINTANENCE_INFO;
#pragma pack(pop)

    //生成故障信息，通过结构体赋值
    void createErrorInfo(STRU_ERROR_INFO&);

    //生成故障信息，直接赋值64位值
    void createErrorInfo(uint64_t u64Code);

    //清除故障信息，通过64位值处理
    void clearErrorInfo(uint64_t u64Code);

    //生成保养信息
    void createMaintenanceInfo(STRU_MAINTANENCE_INFO&);

    //生成保养信息，直接赋值64位值
    void createMaintenanceInfo(uint64_t u64Code);

    //清除保养信息
    void clearMaintenanceInfo(uint64_t u64Code);

    typedef struct
    {
        unsigned char u8IDSubSys;           //分系统编号
        unsigned char u8IDParts;            //部件编号
        unsigned char u8PositionMaintance;  //维修位置
        unsigned char u8LevelWarning;       //告警等级
        unsigned char u8ModeError;          //故障模式
        unsigned char u8IDDescription;      //详情代码
        unsigned char u8IDSource;           //信息源编码
        unsigned char u8Res;                //预留
    }STRU_SUSPECTED_ERROR_INFO;  

    void createSuspectedErrorInfo(STRU_SUSPECTED_ERROR_INFO&);      

    void createSuspectedErrorInfo(uint64_t u64Code);

    void clearSuspectedErrorInfo(uint64_t u64Code);

private:
    void run();

    bool init();

protected:
    QTimer* m_pTimer = NULL;

    OSDataSet* m_pDataSet = NULL;

    QZmqContext* m_pContext = NULL;

    QZmqPush* m_pCreateError = NULL;

    QZmqPush* m_pClearError = NULL;
    
    QZmqPush* m_pCreateMaintenance = NULL;

    QZmqPush* m_pClearMaintenance = NULL;

    QZmqPush* m_pCreateSuspectedError = NULL;

    QZmqPush* m_pClearSuspectedError = NULL;

    int m_timePeriod = 100;
};

#define OSModuleCalc_iid "ORIENSPACE.OSModuleCalc"

QT_BEGIN_NAMESPACE
Q_DECLARE_INTERFACE(OSModuleCalc, OSModuleCalc_iid)
QT_END_NAMESPACE

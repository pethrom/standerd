#pragma once

#include <QMap>
#include <QObject>
#include <QReadWriteLock>

class OSDataSet : public QObject
{
    Q_OBJECT

public:
    OSDataSet();

    int registItem(QString strKey);

    int setValue(QString strKey, double value);

    double getValue(QString strKey);

private:
    QReadWriteLock m_lock;

    QMap<QString, double> m_data;
};
#pragma once

#include "QZmqOperationBase.h"
#include <QVector>
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqOperationList : public QObject
{
	Q_OBJECT

public:
	QZmqOperationList();

	void regist(QZmqOperationBase*);

	void recv();

signals:

	void outputData(QByteArray, int);

private:
	QVector<QZmqOperationBase*> m_listpConnector;

	zmq_pollitem_t* m_pastPollItem = NULL;
};
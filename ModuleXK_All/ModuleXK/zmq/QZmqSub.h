#pragma once

#include <QObject>
#include <QString>
#include "QZmqOperationBase.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqSub : public QZmqOperationBase
{
	Q_OBJECT

public:
	QZmqSub(QZmqContext* p);
	~QZmqSub();

	void setFilter(char*, int);

private:

};

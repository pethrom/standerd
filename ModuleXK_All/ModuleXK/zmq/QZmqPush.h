#pragma once

#include <QObject>
#include "QZmqOperationBase.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqPush : public QZmqOperationBase
{
	Q_OBJECT

public:
	QZmqPush(QZmqContext*);
	~QZmqPush();

private:
};
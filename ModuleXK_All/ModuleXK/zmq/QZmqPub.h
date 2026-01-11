#pragma once

#include <QObject>
#include "QZmqOperationBase.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqPub : public QZmqOperationBase
{
	Q_OBJECT

public:
	QZmqPub(QZmqContext* p);

private:

};
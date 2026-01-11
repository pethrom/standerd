#pragma once

#include <QObject>
#include "QZmqOperationBase.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqXPub : public QZmqOperationBase
{
	Q_OBJECT

public:
	QZmqXPub(QZmqContext* p);

private:

};
#pragma once

#include <QObject>
#include "QZmqOperationBase.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqPull : public QZmqOperationBase
{
	Q_OBJECT

public:
	QZmqPull(QZmqContext*);
	~QZmqPull();

private:
};
#pragma once

#include <QObject>
#include <QString>
#include "QZmqOperationBase.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqXSub : public QZmqOperationBase
{
	Q_OBJECT

public:
	QZmqXSub(QZmqContext* p);
	~QZmqXSub();

	void setFilter(char*, int);

private:

};

#pragma once

#include <QObject>
#include "zmq.hpp"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqContext : public QObject
{
	Q_OBJECT

public:
	QZmqContext(int s32IOThread = 1);

	~QZmqContext();

	void* getHandle();

private:
	zmq::context_t* m_pContext = NULL;
};

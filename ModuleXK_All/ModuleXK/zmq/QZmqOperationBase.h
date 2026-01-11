#pragma once

#include "QZmqContext.h"
#include "oszmq_global.h"

class OSZMQ_EXPORT QZmqOperationBase : public QObject
{
	Q_OBJECT

public:
	QZmqOperationBase(QZmqContext* p);
	~QZmqOperationBase();

	int bind(QString);
	int connect(QString);

	int recv(void* pData, int s32Length);
	int recv(zmq::message_t*);

	void send(void* pData, int s32Length);

	void* getHandle();

protected:
	typedef enum
	{
		EN_ZMQ_DEFAULT = 255,
		EN_ZMQ_PAIR = 0,
		EN_ZMQ_PUB = 1,
		EN_ZMQ_SUB = 2,
		EN_ZMQ_REQ = 3,
		EN_ZMQ_REP = 4,
		EN_ZMQ_DEALER = 5,
		EN_ZMQ_ROUTER = 6,
		EN_ZMQ_PULL = 7,
		EN_ZMQ_PUSH = 8,
		EN_ZMQ_XPUB = 9,
		EN_ZMQ_XSUB = 10,
		EN_ZMQ_STREAM = 11
	}ZMQ_SOCKET_TYPE;

	void setType(ZMQ_SOCKET_TYPE);

	QZmqContext* m_pContext = NULL;
	zmq::socket_t* m_pSocket = NULL;

	ZMQ_SOCKET_TYPE m_enType = EN_ZMQ_DEFAULT;

	QString m_strAddr;
};

#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(OSZMQ_LIB)
#  define OSZMQ_EXPORT Q_DECL_EXPORT
# else
#  define OSZMQ_EXPORT
# endif
#else
# define OSZMQ_EXPORT
#endif

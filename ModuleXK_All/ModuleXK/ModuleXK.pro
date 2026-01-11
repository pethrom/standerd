QT += gui

TEMPLATE = lib
CONFIG += plugin

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ModuleXK.cpp

HEADERS += \
    ModuleXK.h \
    ../OSModuleCalc/OSDataSet.h \
    ../OSModuleCalc/OSModuleCalc.h \
    ../OSModuleCalc/OSModuleCalc_global.h \
    zmq/OSZmq.h \
    zmq/QZmqContext.h \
    zmq/QZmqOperationBase.h \
    zmq/QZmqOperationList.h \
    zmq/QZmqPub.h \
    zmq/QZmqPull.h \
    zmq/QZmqPush.h \
    zmq/QZmqSub.h \
    zmq/QZmqXPub.h \
    zmq/QZmqXSub.h \
    zmq/oszmq_global.h \
    zmq/zmq.h \
    zmq/zmq.hpp \
    zmq/zmq_addon.hpp \
    zmq/zmq_utils.h

INCLUDEPATH += ./zmq/

LIBS += -L$$PWD/../dependlibs -lOSModuleCalc
LIBS += -L$$PWD/../dependlibs -lQZmq
LIBS += -L$$PWD/../dependlibs -lzmq
LIBS += -L$$PWD/../dependlibs -lz

QMAKE_POST_LINK += $$quote(cp libModuleXK.so $$PWD/../dependlibs)
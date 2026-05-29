QT += core gui widgets

CONFIG += c++17 cmdline

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Grafika/cgbullet.cpp \
    Logika/cbullet.cpp \
    Logika\cbomb.cpp \
        Logika\cgame.cpp \
    Grafika\cgbomb.cpp \
    Grafika\cggroundtarget.cpp \
    Grafika\cgobject.cpp \
    Grafika\cgplayer.cpp \
    Logika\cgroundtarget.cpp \
	Logika\cplayer.cpp \
        Logika\cmap.cpp \
        Logika\cobject.cpp \
        main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    Grafika/cgbullet.h \
    Logika/cbullet.h \
    Logika\cbomb.h \
    Logika\cgame.h \
    Grafika\cgbomb.h \
    Grafika\cggroundtarget.h \
    Grafika\cgobject.h \
    Grafika\cgplayer.h \
    Logika\cgroundtarget.h \
    Logika\cobject.h \
    Logika\cplayer.h \
    Logika\cmap.h

RESOURCES += \
    Grafika/images.qrc
#-------------------------------------------------
#
# Project created by QtCreator 2025-05-05T19:18:34
#
#-------------------------------------------------

QT       += core gui multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Security_Monitoring_System
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
        main.cpp \
    control/modelcontrol.cpp \
    db/singledbconnect.cpp \
    Thread/decodevideo.cpp \
    Thread/encodevideo.cpp \
    Thread/transformvideo.cpp \
    model/basemodel.cpp \
    data/tbl_user.cpp \
    data/tbl_setting.cpp \
    data/tbl_photo.cpp \
    data/tbl_log.cpp \
    data/tbl_record.cpp \
    model/tbl_usermodel.cpp \
    model/tbl_logmodel.cpp \
    model/tbl_photomodel.cpp \
    model/tbl_recordmodel.cpp \
    model/tbl_settingmodel.cpp \
    view/loginwidget.cpp \
    view/reginwidget.cpp \
    view/myCode.cpp \
    view/myItem.cpp \
    view/mywidget.cpp \
    view/mainwidget.cpp \
    view/settingwidget.cpp \
    view/monitorwidget.cpp \
    view/logcheckwin.cpp \
    view/videoreplaywin.cpp \
    view/videowidget.cpp \
    view/calendarwidget.cpp \
    data/videomsg.cpp \
    model/videomsgmodel.cpp \
    data/logmsg.cpp \
    model/logmsgmodel.cpp \
    data/firstframeinfo.cpp

HEADERS += \
    control/modelcontrol.h \
    db/singledbconnect.h \
    db/sqlite3.h \
    Thread/decodevideo.h \
    Thread/encodevideo.h \
    Thread/transformvideo.h \
    model/basemodel.h \
    data/tbl_user.h \
    data/tbl_setting.h \
    data/tbl_photo.h \
    data/tbl_log.h \
    data/tbl_record.h \
    model/tbl_usermodel.h \
    model/tbl_logmodel.h \
    model/tbl_photomodel.h \
    model/tbl_recordmodel.h \
    model/tbl_settingmodel.h \
    view/loginwidget.h \
    view/reginwidget.h \
    view/myCode.h \
    view/myitem.h \
    view/mywidget.h \
    view/mainwidget.h \
    view/settingwidget.h \
    view/monitorwidget.h \
    view/logcheckwin.h \
    view/videoreplaywin.h \
    view/videowidget.h \
    view/calendarwidget.h \
    data/videomsg.h \
    model/videomsgmodel.h \
    data/logmsg.h \
    model/logmsgmodel.h \
    data/firstframeinfo.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc


INCLUDEPATH+=$$PWD/ffmpeglib/include

LIBS+=$$PWD/lib/sqlite3.lib   #外部依赖库
LIBS+=$$PWD/ffmpeglib/lib/avcodec.lib \
      $$PWD/ffmpeglib/lib/avdevice.lib \
      $$PWD/ffmpeglib/lib/avfilter.lib \
      $$PWD/ffmpeglib/lib/avformat.lib \
      $$PWD/ffmpeglib/lib/avutil.lib \
      $$PWD/ffmpeglib/lib/postproc.lib \
      $$PWD/ffmpeglib/lib/swresample.lib \
      $$PWD/ffmpeglib/lib/swscale.lib

DESTDIR=bin                   #目标生成exe路径

DISTFILES +=





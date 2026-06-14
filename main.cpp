#include <QApplication>
#include "control/modelcontrol.h"
#include "data/tbl_setting.h"
#include <QDebug>
#include "view/mywidget.h"
#include "view/loginwidget.h"
#include "view/monitorwidget.h"
#include "view/logcheckwin.h"
#include "view/videoreplaywin.h"
#include "view/calendarwidget.h"
#include "view/videowidget.h"

extern "C"
{
#include "libavcodec/avcodec.h"
#include "libavdevice/avdevice.h"
#include "libavfilter/avfilter.h"
#include "libavformat/avformat.h"
#include "libavutil/avutil.h"
#include "libpostproc/postprocess.h"
#include "libswresample/swresample.h"
#include "libswscale/swscale.h"
}


//①开倍速去切会有问题

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qsrand(QTime::currentTime().msec());
    //开机动画--设置界面--主界面
    myWidget w;
    w.show();
    return a.exec();
}



//    TransformVideo *video=new TransformVideo();
//    video->setFilePath("E:\\OMO241218\\OMO241218\\stage2\\Security Monitoring System\\Security_Monitoring_System\\video\\20250514_201440.H264");
//    video->setFileName("E:\\OMO241218\\OMO241218\\stage2\\Security Monitoring System\\Security_Monitoring_System\\video\\test.mp4");
//    video->openH246File();
//    video->transformToMp4();

/*  数据库测试
    BaseModel *test=ModelControl::getInstance()->createModel("tbl_setting");
    Tbl_setting *t=test->getSettingInfo();
    qDebug()<<t->getPhotoPath()<<t->getVideoPath();
*/


/*  摄像头测试
    QList<QCameraInfo> camera=QCameraInfo::availableCameras();
    qDebug()<<QString("总共拥有%1个摄像头").arg(camera.size());
    for(int i=0;i<camera.size();i++)
    {
        qDebug()<<QString("第%1个摄像头名称:%2").arg(i+1).arg(camera[i].description());
    }
    QString str="video="+camera[0].description();       //这个video=Ysd-Anzija才是ffmpeg用的
    qDebug()<<str;
*/



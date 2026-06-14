#ifndef ENCODEVIDEO_H
#define ENCODEVIDEO_H
#include <QQueue>
#include <QDebug>
#include <QThread>
#include "Thread/transformvideo.h"
#include "model/basemodel.h"
#include "control/modelcontrol.h"
#include <QDateTime>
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

class EncodeVideo:public QThread
{
    Q_OBJECT
public:
    EncodeVideo();

     /**初始化准备工作
     * @brief initEncode
     */
    void initEncode(int width,int height,QString videoPath);

     /**写尾帧
     * @brief writeTrailer
     */
    void writeTrailer();
    void threadPause();
    void threadResume();
    void threadEnd();
    void freeformatContext();
private:
    AVFormatContext *formatContext;         //文件上下文环境对象
    AVCodecContext *codecContext;           //编码器上下文
    AVPacket *packet;                       //码流(压缩)数据  AVFrame是原数据，AVPacket是压缩数据！！
    int pktIndex;                           //编码码流数据序号
    QQueue<AVFrame*> YUVQueue;              //YUV格式的原画数据队列
    //bool flag;                            //判断是否编码要结束了

    bool isStop;
    bool isRun;

    int number;                             //帧数

    ModelControl *con;
    BaseModel *photoModel;
    BaseModel *userModel;
    BaseModel *settingModel;
    BaseModel *recordModel;
    QString videoPath;                     //

    int width;
    int height;
    // QThread interface
protected:
    void run();


public slots:
    void receiveYUV(AVFrame *yuv);
    //void closeFile();

signals:
    void firstFrame();
    void videoEnd();
};

#endif // ENCODEVIDEO_H

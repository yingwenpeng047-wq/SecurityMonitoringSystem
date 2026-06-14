#ifndef DECODEVIDEO_H
#define DECODEVIDEO_H

#include <QImage>
#include <QDebug>
#include <QThread>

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


class DecodeVideo:public QThread
{
    Q_OBJECT
public:
    DecodeVideo();

    /**解码准备工作
    *@brief initDecode  index--0视频文件 视频文件名称    index--1摄像头 摄像头名称
    */
    void initDecode(QString filePath,int index);

    /**像素数据，准备工作
    *@brief initRGB
    */
    void initRGB();

    /**释放解码器，释放文件
    *@brief close
    */
    void close();


    /**YUV数据，准备工作
    *@brief initYUV
    */
    void initYUV();

    bool getFlag() const;
    void setFlag(bool value);

    int getWidth() const;

    int getHeight() const;

    void threadPause();

    void threadResume();

    void threadStop();

    bool getIsRun() const;
    void setIsRun(bool value);

    int getIndex() const;
    void setIndex(int value);

    double getRate() const;
    void setRate(double value);

    QString getFilePath() const;
    void setFilePath(const QString &value);

    bool getIsStop() const;
    void setIsStop(bool value);

    AVFormatContext *getFormatContext() const;
    void setFormatContext(AVFormatContext *value);

    void freeformatContext();

    bool needUpdate;

    bool getNeedUpdate() const;
    void setNeedUpdate(bool value);

private:
    int video_input;                    //视频流序号     一个视频里面有很多流，视频流，音频流等等，记录视频流的ID
    int size;                           //
    QImage frame;                       //保存一帧解出来的数据--一帧画面
    AVFormatContext * formatContext;    //视频文件上下文环境对象       类似于FILE * fp ----fstream
    AVCodecContext * codecContext;      //解码器上下文环境对象
    AVCodec * decoder;                  //解码器
    AVPacket * packet;                  //一帧码流(压缩)数据
    AVFrame * picture;                  //解码出来的一帧像素数据--ffmpeg中解出来的，qt里面不能用，要换成上面第一行的QImage
    AVFrame * pictureRGB;               //RGB像素数据
    int imgByteRGB;                     //
    uint8_t *buffRGB;                   //
    SwsContext * SwsContextRGB;         //RGB解码规则

    AVFrame * pictureYUV;
    int imgByteYUV;
    uint8_t *bufferYUV;
    SwsContext * SwsContextYUV;
    bool isStop;
    bool isRun;

    double rate;                           //倍速

    int width;
    int height;

    int index;
    QString filePath;                     //获取到当前的avi/mp4/h264文件名称
    // QThread interface
protected:
    /**解码视频核心逻辑
    *@brief run
    */
    void run();
signals:
    void sendImage(QImage image,int index);           //RGB
    void sendYUV(AVFrame * yuv);            //YUV格式给到编码器
    //void sendClose();                       //解码结束信号，通知编码也结束
    void end();
};

#endif // DECODEVIDEO_H

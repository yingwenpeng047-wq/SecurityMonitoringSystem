#ifndef TRANSFORMVIDEO_H
#define TRANSFORMVIDEO_H

#include <QDebug>
#include <QString>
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

class TransformVideo:public QThread
{
    Q_OBJECT
public:
    TransformVideo();
    ~TransformVideo();
    void openH246File();
    void transformToMp4();

    QString getFilePath() const;
    void setFilePath(const QString &value);

    QString getFileName() const;
    void setFileName(const QString &value);
    void threadPause();
    void threadResume();
private:
    AVFormatContext * inFormatContext;      //源输入的H264文件
    AVFormatContext * outFormatContext;     //输出文件
    AVOutputFormat * outputFormat;          //输出格式对象
    AVPacket * pkt;                         //码流数据(压缩帧数据)
    int videoIndex;                         //视频流下标
    QString filePath;
    QString fileName;

    bool isStop;
    bool isRun;
    // QThread interface
protected:
    void run();

signals:
  void tranformEnd();
};

#endif // TRANSFORMVIDEO_H

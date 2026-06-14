#ifndef VIDEOMSG_H
#define VIDEOMSG_H

#include <QString>
#include <QMetaType>

//视频表和图片表连表查询得到的信息
class VideoMsg
{
public:
    VideoMsg();

    int getVideoid() const;
    void setVideoid(int value);

    QString getVideoPath() const;
    void setVideoPath(const QString &value);

    QString getPhotoPath() const;
    void setPhotoPath(const QString &value);

    int getNum() const;
    void setNum(int value);

private:
    int videoid;                //视频id
    QString videoPath;          //视频路径
    int num;                    //总帧数
    QString photoPath;          //图片路径
};


//在全局范围内注册自定义类型
Q_DECLARE_METATYPE(VideoMsg)
Q_DECLARE_METATYPE(VideoMsg*)


#endif // VIDEOMSG_H

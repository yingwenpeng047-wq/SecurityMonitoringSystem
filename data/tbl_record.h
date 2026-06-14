#ifndef TBL_RECORD_H
#define TBL_RECORD_H

#include <QString>

//录制的视频记录
class Tbl_record
{
public:
    Tbl_record();

    int getVideoid() const;
    void setVideoid(int value);

    int getPhotoid() const;
    void setPhotoid(int value);

    int getUserid() const;
    void setUserid(int value);

    QString getVideoPath() const;
    void setVideoPath(const QString &value);

    int getNumber() const;
    void setNumber(int value);

private:
    int videoid;                //视频编号
    int photoid;                //照片id
    int userid;                 //用户id
    QString videoPath;          //视频路径
    int number;                 //帧数
};

#endif // TBL_RECORD_H

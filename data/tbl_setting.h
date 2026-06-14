#ifndef TBL_SETTING_H
#define TBL_SETTING_H

#include <QString>

class Tbl_setting
{
public:
    Tbl_setting();

    QString getVideoPath() const;
    void setVideoPath(const QString &value);

    QString getPhotoPath() const;
    void setPhotoPath(const QString &value);

    QString getVideoTime() const;
    void setVideoTime(const QString &value);

    QString getCameraSetting() const;
    void setCameraSetting(const QString &value);

private:
    QString videoPath;              //保存的视频路径
    QString photoPath;              //保存图片路径
    QString videoTime;              //录制的时间
    QString cameraSetting;          //摄像头名字
};

#endif // TBL_SETTING_H

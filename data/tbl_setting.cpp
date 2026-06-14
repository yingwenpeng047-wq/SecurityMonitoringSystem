#include "tbl_setting.h"

Tbl_setting::Tbl_setting()
{

}

QString Tbl_setting::getVideoPath() const
{
    return videoPath;
}

void Tbl_setting::setVideoPath(const QString &value)
{
    videoPath = value;
}

QString Tbl_setting::getPhotoPath() const
{
    return photoPath;
}

void Tbl_setting::setPhotoPath(const QString &value)
{
    photoPath = value;
}

QString Tbl_setting::getVideoTime() const
{
    return videoTime;
}

void Tbl_setting::setVideoTime(const QString &value)
{
    videoTime = value;
}

QString Tbl_setting::getCameraSetting() const
{
    return cameraSetting;
}

void Tbl_setting::setCameraSetting(const QString &value)
{
    cameraSetting = value;
}

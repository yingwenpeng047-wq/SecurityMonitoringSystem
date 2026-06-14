#include "firstframeinfo.h"

FirstFrameInfo::FirstFrameInfo()
{

}

int FirstFrameInfo::getUserid() const
{
    return userid;
}

void FirstFrameInfo::setUserid(int value)
{
    userid = value;
}

QString FirstFrameInfo::getPhotoPath() const
{
    return photoPath;
}

void FirstFrameInfo::setPhotoPath(const QString &value)
{
    photoPath = value;
}

QImage FirstFrameInfo::getImage() const
{
    return image;
}

void FirstFrameInfo::setImage(const QImage &value)
{
    image = value;
}

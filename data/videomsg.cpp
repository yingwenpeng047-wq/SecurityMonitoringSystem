#include "videomsg.h"

VideoMsg::VideoMsg()
{

}

int VideoMsg::getVideoid() const
{
    return videoid;
}

void VideoMsg::setVideoid(int value)
{
    videoid = value;
}

QString VideoMsg::getVideoPath() const
{
    return videoPath;
}

void VideoMsg::setVideoPath(const QString &value)
{
    videoPath = value;
}


QString VideoMsg::getPhotoPath() const
{
    return photoPath;
}

void VideoMsg::setPhotoPath(const QString &value)
{
    photoPath = value;
}

int VideoMsg::getNum() const
{
    return num;
}

void VideoMsg::setNum(int value)
{
    num = value;
}



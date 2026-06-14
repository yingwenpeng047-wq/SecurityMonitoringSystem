#include "tbl_record.h"

Tbl_record::Tbl_record()
{

}

int Tbl_record::getVideoid() const
{
    return videoid;
}

void Tbl_record::setVideoid(int value)
{
    videoid = value;
}

int Tbl_record::getPhotoid() const
{
    return photoid;
}

void Tbl_record::setPhotoid(int value)
{
    photoid = value;
}

int Tbl_record::getUserid() const
{
    return userid;
}

void Tbl_record::setUserid(int value)
{
    userid = value;
}

QString Tbl_record::getVideoPath() const
{
    return videoPath;
}

void Tbl_record::setVideoPath(const QString &value)
{
    videoPath = value;
}

int Tbl_record::getNumber() const
{
    return number;
}

void Tbl_record::setNumber(int value)
{
    number = value;
}

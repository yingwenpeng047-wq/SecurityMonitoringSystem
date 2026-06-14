#include "tbl_photo.h"

Tbl_photo::Tbl_photo()
{

}

int Tbl_photo::getPhotoid() const
{
    return photoid;
}

void Tbl_photo::setPhotoid(int value)
{
    photoid = value;
}

int Tbl_photo::getUserid() const
{
    return userid;
}

void Tbl_photo::setUserid(int value)
{
    userid = value;
}

QString Tbl_photo::getPhotoname() const
{
    return photoname;
}

void Tbl_photo::setPhotoname(const QString &value)
{
    photoname = value;
}

QString Tbl_photo::getPhotosize() const
{
    return photosize;
}

void Tbl_photo::setPhotosize(const QString &value)
{
    photosize = value;
}

QString Tbl_photo::getPhotoDimension() const
{
    return photoDimension;
}

void Tbl_photo::setPhotoDimension(const QString &value)
{
    photoDimension = value;
}

QString Tbl_photo::getPhotoPath() const
{
    return photoPath;
}

void Tbl_photo::setPhotoPath(const QString &value)
{
    photoPath = value;
}

int Tbl_photo::getPhototype() const
{
    return phototype;
}

void Tbl_photo::setPhototype(int value)
{
    phototype = value;
}

#include "tbl_log.h"

Tbl_log::Tbl_log()
{

}

int Tbl_log::getLogid() const
{
    return logid;
}

void Tbl_log::setLogid(int value)
{
    logid = value;
}

QString Tbl_log::getTime() const
{
    return time;
}

void Tbl_log::setTime(const QString &value)
{
    time = value;
}

int Tbl_log::getUserid() const
{
    return userid;
}

void Tbl_log::setUserid(int value)
{
    userid = value;
}

QString Tbl_log::getContent() const
{
    return content;
}

void Tbl_log::setContent(const QString &value)
{
    content = value;
}

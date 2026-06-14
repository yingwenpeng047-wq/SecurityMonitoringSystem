#include "logmsg.h"

Logmsg::Logmsg()
{

}

int Logmsg::getLogid() const
{
    return logid;
}

void Logmsg::setLogid(int value)
{
    logid = value;
}

QString Logmsg::getTime() const
{
    return time;
}

void Logmsg::setTime(const QString &value)
{
    time = value;
}

QString Logmsg::getUserName() const
{
    return userName;
}

void Logmsg::setUserName(const QString &value)
{
    userName = value;
}

QString Logmsg::getContent() const
{
    return content;
}

void Logmsg::setContent(const QString &value)
{
    content = value;
}

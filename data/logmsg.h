#ifndef LOGMSG_H
#define LOGMSG_H

#include <QString>


class Logmsg
{
public:
    Logmsg();

    int getLogid() const;
    void setLogid(int value);

    QString getTime() const;
    void setTime(const QString &value);

    QString getUserName() const;
    void setUserName(const QString &value);

    QString getContent() const;
    void setContent(const QString &value);

private:
    int logid;
    QString time;
    QString userName;
    QString content;
};

#endif // LOGMSG_H

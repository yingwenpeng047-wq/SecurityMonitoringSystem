#ifndef TBL_LOG_H
#define TBL_LOG_H

#include <QString>

class Tbl_log
{
public:
    Tbl_log();


    int getLogid() const;
    void setLogid(int value);

    QString getTime() const;
    void setTime(const QString &value);

    int getUserid() const;
    void setUserid(int value);

    QString getContent() const;
    void setContent(const QString &value);

private:
    int logid;              //日志ID
    QString time;           //时间
    int userid;             //用户id
    QString content;        //设备情况--设备正常
};

#endif // TBL_LOG_H

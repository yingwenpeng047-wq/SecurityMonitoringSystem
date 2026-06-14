#ifndef TBL_USER_H
#define TBL_USER_H

#include <QString>

class Tbl_user
{
public:
    Tbl_user();

    int getUserid() const;
    void setUserid(int value);

    QString getUserAccount() const;
    void setUserAccount(const QString &value);

    QString getUserName() const;
    void setUserName(const QString &value);

    QString getPwd() const;
    void setPwd(const QString &value);

    int getStauts() const;
    void setStauts(int value);

    QString getRegTime() const;
    void setRegTime(const QString &value);

private:
    int userid;
    QString userAccount;        //账户/昵称
    QString userName;           //用户名
    QString pwd;                //密码
    int stauts;                 //状态 0--不正常 1--正常
    QString regTime;            //注册时间
};

#endif // TBL_USER_H

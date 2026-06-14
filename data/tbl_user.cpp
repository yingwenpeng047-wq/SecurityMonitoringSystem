#include "tbl_user.h"

Tbl_user::Tbl_user()
{

}

int Tbl_user::getUserid() const
{
    return userid;
}

void Tbl_user::setUserid(int value)
{
    userid = value;
}

QString Tbl_user::getUserAccount() const
{
    return userAccount;
}

void Tbl_user::setUserAccount(const QString &value)
{
    userAccount = value;
}

QString Tbl_user::getUserName() const
{
    return userName;
}

void Tbl_user::setUserName(const QString &value)
{
    userName = value;
}

QString Tbl_user::getPwd() const
{
    return pwd;
}

void Tbl_user::setPwd(const QString &value)
{
    pwd = value;
}

int Tbl_user::getStauts() const
{
    return stauts;
}

void Tbl_user::setStauts(int value)
{
    stauts = value;
}

QString Tbl_user::getRegTime() const
{
    return regTime;
}

void Tbl_user::setRegTime(const QString &value)
{
    regTime = value;
}

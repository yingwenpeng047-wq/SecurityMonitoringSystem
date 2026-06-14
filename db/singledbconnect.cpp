#include "singledbconnect.h"

singleDBConnect * singleDBConnect::dbConnect=nullptr;



singleDBConnect *singleDBConnect::getInstance()
{
    if(singleDBConnect::dbConnect==nullptr)
    {
        singleDBConnect::dbConnect=new singleDBConnect();
    }
    return singleDBConnect::dbConnect;
}

singleDBConnect::singleDBConnect()
{
    this->psqlite=nullptr;
    this->openDataBase("../database/Security Monitoring System.db");
}

int singleDBConnect::openDataBase(char *path)
{
    int res=0;
    if(this->psqlite==nullptr)
    {
        res=sqlite3_open(path,&this->psqlite);        //路径是相对.exe文件的，要是路径正确----db文件存在就打开；db文件不存在,他会给你创一个
        if(res==SQLITE_OK)                                              //打开成功
        {
            qDebug()<<"open db success";
        }
        else
        {
            qDebug()<<"打开数据库文件错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"打开数据库文件错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
    return res;
}

void singleDBConnect::closeDataBase()
{
    int res=0;
    if(this->psqlite!=nullptr)
    {
        res=sqlite3_close(this->psqlite);
        if(res==SQLITE_OK)
        {
            qDebug()<<"close db success";
        }
        else {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}

sqlite3 *singleDBConnect::getSqlite3() const
{
    return this->psqlite;
}

singleDBConnect::~singleDBConnect()
{
    this->closeDataBase();
    this->psqlite=nullptr;
}


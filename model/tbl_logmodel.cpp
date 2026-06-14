#include "tbl_logmodel.h"

Tbl_logModel::Tbl_logModel():BaseModel ()
{

}

void Tbl_logModel::addlog(QString time, int userid)
{
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="insert into tbl_log(time,userid)values(?,?)";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_text(pstmt,1,time.toStdString().c_str(),time.size(),nullptr);
        sqlite3_bind_int(pstmt,2,userid);
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_DONE)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"newLog insert successful";
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}

Tbl_log *Tbl_logModel::getLastLog()
{
    int res=0;
    sqlite3_stmt *pstmt;
    Tbl_log *resLog=nullptr;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT * FROM tbl_log ORDER BY logid DESC LIMIT 1";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"lastLog find successful";
            resLog=new Tbl_log();
            resLog->setLogid(sqlite3_column_int(pstmt,0));
            resLog->setTime((QString)(const char*)sqlite3_column_text(pstmt,1)); //sqlite3_column_text返回值是const unsigned char*，强转成const char*
            resLog->setUserid(sqlite3_column_int(pstmt,2));
            resLog->setContent((QString)(const char*)sqlite3_column_text(pstmt,3));
            return resLog;
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
            return nullptr;
        }
    }
    return nullptr;
}



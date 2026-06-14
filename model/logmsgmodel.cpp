#include "logmsgmodel.h"

Logmsgmodel::Logmsgmodel():BaseModel ()
{

}

QList<Logmsg *> Logmsgmodel::getLogMsg()
{
    QList<Logmsg*>reslogMsgList;
    Logmsg *reslogMsg=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT r.logid,r.time,p.useraccount,r.content FROM tbl_log r JOIN tbl_user p ON r.userid = p.userid;";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        while(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            reslogMsg=new Logmsg();
            reslogMsg->setLogid(sqlite3_column_int(pstmt,0));
            reslogMsg->setTime((const char*)sqlite3_column_text(pstmt,1));
            reslogMsg->setUserName((const char*)sqlite3_column_text(pstmt,2));
            reslogMsg->setContent((const char*)sqlite3_column_text(pstmt,3));
            reslogMsgList.append(reslogMsg);
        }
   }
   else
   {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
   }
    return  reslogMsgList;
}

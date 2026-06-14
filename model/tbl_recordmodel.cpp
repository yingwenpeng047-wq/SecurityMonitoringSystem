#include "tbl_recordmodel.h"

Tbl_recordModel::Tbl_recordModel():BaseModel()
{

}


void Tbl_recordModel::addVideoRecord(int photoId, int userId, QString videoPath,int number)
{
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="insert into tbl_record(photoid,userid,number,videopath)values(?,?,?,?)";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_int(pstmt,1,photoId);
        sqlite3_bind_int(pstmt,2,userId);
        sqlite3_bind_int(pstmt,3,number);
        sqlite3_bind_text(pstmt,4,videoPath.toStdString().c_str(),videoPath.size(),nullptr);
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_DONE)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"record insert successful";
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}

QList<Tbl_record *> Tbl_recordModel::getRecordInfo(int currentPage)
{
    QList<Tbl_record*>resRecordList;
    Tbl_record *resRecord=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT * from tbl_record order by videoid limit 3 offset ?";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_int(pstmt,1,3*currentPage);
        //绑定条件
        while(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            resRecord=new Tbl_record();
            resRecord->setVideoid(sqlite3_column_int(pstmt,0));
            resRecord->setPhotoid(sqlite3_column_int(pstmt,1));
            resRecord->setUserid(sqlite3_column_int(pstmt,2));
            resRecord->setNumber(sqlite3_column_int(pstmt,3));
            resRecord->setVideoPath((const char*)sqlite3_column_text(pstmt,4));
            resRecordList.append(resRecord);
        }
   }
   else
   {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
   }
    return  resRecordList;       //不管有没有数据都返回他，只不过没数据的话到时候判断.size即可
}


//模糊查询
QList<Tbl_record *> Tbl_recordModel::getRecordInfoByTime(QString time)
{
    QList<Tbl_record*>resRecordList;
    Tbl_record *resRecord=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char sqlstr[150]="select * from tbl_record where videopath like ?";
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);
    if(res==SQLITE_OK)                                              //打开成功
    {
       QString likeTime= "%"+time+"%";
       qDebug()<<"sqlite3_prepare success";
       //绑定条件
       sqlite3_bind_text(pstmt,1,likeTime.toStdString().c_str(),likeTime.size(),nullptr);
       while(sqlite3_step(pstmt)==SQLITE_ROW)                        //表示准备好一行的数据
       {
            resRecord=new Tbl_record();
            resRecord->setVideoid(sqlite3_column_int(pstmt,0));
            resRecord->setPhotoid(sqlite3_column_int(pstmt,1));
            resRecord->setUserid(sqlite3_column_int(pstmt,2));
            resRecord->setNumber(sqlite3_column_int(pstmt,3));
            resRecord->setVideoPath((const char*)sqlite3_column_text(pstmt,4));
            resRecordList.append(resRecord);
       }
    }
    else
    {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);   //错误信息
    }
    return resRecordList;
}

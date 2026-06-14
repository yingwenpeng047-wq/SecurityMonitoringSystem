#include "videomsgmodel.h"

VideoMsgModel::VideoMsgModel():BaseModel ()
{

}


QList<VideoMsg *> VideoMsgModel::getVideoMsgInfo()
{
    QList<VideoMsg*>resvideoMsgList;
    VideoMsg *resvideoMsg=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT r.videoid,r.videopath,r.number,p.photopath FROM tbl_record r JOIN tbl_photo p ON r.photoid = p.photoid;";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        while(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            resvideoMsg=new VideoMsg();
            resvideoMsg->setVideoid(sqlite3_column_int(pstmt,0));
            resvideoMsg->setVideoPath((const char*)sqlite3_column_text(pstmt,1));
            resvideoMsg->setNum(sqlite3_column_int(pstmt,2));
            resvideoMsg->setPhotoPath((const char*)sqlite3_column_text(pstmt,3));
            resvideoMsgList.append(resvideoMsg);
        }
   }
   else
   {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
   }
    return  resvideoMsgList;       //不管有没有数据都返回他，只不过没数据的话到时候判断.size即可
}

QList<VideoMsg *> VideoMsgModel::getVideoMsgInfoByTime(QString time)
{
    QList<VideoMsg*>resvideoMsgList;
    VideoMsg *resvideoMsg=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char sqlstr[150]="SELECT r.videoid,r.videopath,r.number,p.photopath FROM tbl_record r JOIN tbl_photo p ON r.photoid = p.photoid where videopath like ?;";
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);
    if(res==SQLITE_OK)                                              //打开成功
    {
       QString likeTime= "%"+time+"%";
       qDebug()<<"sqlite3_prepare success";
       //绑定条件
       sqlite3_bind_text(pstmt,1,likeTime.toStdString().c_str(),likeTime.size(),nullptr);
       while(sqlite3_step(pstmt)==SQLITE_ROW)                        //表示准备好一行的数据
       {
            resvideoMsg=new VideoMsg();
            resvideoMsg->setVideoid(sqlite3_column_int(pstmt,0));
            resvideoMsg->setVideoPath((const char*)sqlite3_column_text(pstmt,1));
            resvideoMsg->setNum(sqlite3_column_int(pstmt,2));
            resvideoMsg->setPhotoPath((const char*)sqlite3_column_text(pstmt,3));
            resvideoMsgList.append(resvideoMsg);
       }
    }
    else
    {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);   //错误信息
    }
    return resvideoMsgList;
}

#include "tbl_settingmodel.h"

Tbl_settingModel::Tbl_settingModel():BaseModel ()
{

}



Tbl_setting *Tbl_settingModel::getTbl_settingInfo()
{
    int res=0;
    Tbl_setting *setting;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="select * from tbl_setting where videotime='1分钟' or '3分钟'";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            setting=new Tbl_setting();
            setting->setVideoPath((QString)(const char*)sqlite3_column_text(pstmt,0));
            setting->setPhotoPath((QString)(const char*)sqlite3_column_text(pstmt,1));
            setting->setVideoTime((QString)(const char*)sqlite3_column_text(pstmt,2));
            setting->setCameraSetting((QString)(const char*)sqlite3_column_text(pstmt,3));
            return setting;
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

void Tbl_settingModel::insertSettingInfo(QString videoPath, QString photoPath, QString videoTime, QString cameraInfo)
{
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="insert into tbl_setting(videopath,photopath,videotime,camerasetting)values(?,?,?,?)";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_text(pstmt,1,videoPath.toStdString().c_str(),videoPath.size(),nullptr);
        sqlite3_bind_text(pstmt,2,photoPath.toStdString().c_str(),photoPath.size(),nullptr);
        sqlite3_bind_text(pstmt,3,videoTime.toUtf8().constData(), videoTime.toUtf8().size(),nullptr);
        sqlite3_bind_text(pstmt,4,cameraInfo.toStdString().c_str(),cameraInfo.size(),nullptr);
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_DONE)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"settingInfo insert successful";
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}

void Tbl_settingModel::updateSettingInfo(QString videoPath,QString photoPath,QString videoTime,QString cameraInfo)
{
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="update tbl_setting set videopath=?,photopath=?,videotime=?,camerasetting=?";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_text(pstmt,1,videoPath.toStdString().c_str(),videoPath.size(),nullptr);
        sqlite3_bind_text(pstmt,2,photoPath.toStdString().c_str(),photoPath.size(),nullptr);
        sqlite3_bind_text(pstmt,3,videoTime.toUtf8().constData(), videoTime.toUtf8().size(),nullptr);
        sqlite3_bind_text(pstmt,4,cameraInfo.toStdString().c_str(),cameraInfo.size(),nullptr);
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_DONE)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"settingInfo update successful";
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}


#include "tbl_photomodel.h"

Tbl_photoModel::Tbl_photoModel():BaseModel ()
{

}

void Tbl_photoModel::addPhotoInfo(int userId, QString photoName, QString photoSize, QString photoDimension, QString photoPath, int photoType)
{
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="insert into tbl_photo(userId,photoName,photoSize,photoDimension,photoPath,photoType)values(?,?,?,?,?,?)";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_int(pstmt,1,userId);
        sqlite3_bind_text(pstmt,2,photoName.toStdString().c_str(),photoName.size(),nullptr);
        sqlite3_bind_text(pstmt,3,photoSize.toStdString().c_str(), photoSize.size(),nullptr);
        sqlite3_bind_text(pstmt,4,photoDimension.toStdString().c_str(),photoDimension.size(),nullptr);
        sqlite3_bind_text(pstmt,5,photoPath.toStdString().c_str(),photoPath.size(),nullptr);
        sqlite3_bind_int(pstmt,6,photoType);
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_DONE)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"photo insert successful";
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}

Tbl_photo * Tbl_photoModel::getLastPhoto()
{
    int res=0;
    sqlite3_stmt *pstmt;
    Tbl_photo *resPhoto=nullptr;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT * FROM tbl_photo ORDER BY photoid DESC LIMIT 1";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"lastPhoto find successful";
            resPhoto=new Tbl_photo();
            resPhoto->setPhotoid(sqlite3_column_int(pstmt,0));
            resPhoto->setUserid(sqlite3_column_int(pstmt,1)); //sqlite3_column_text返回值是const unsigned char*，强转成const char*
            resPhoto->setPhotoname((QString)(const char*)sqlite3_column_text(pstmt,2));
            resPhoto->setPhotosize((QString)(const char*)sqlite3_column_text(pstmt,3));
            resPhoto->setPhotoDimension((QString)(const char*)sqlite3_column_text(pstmt,4));
            resPhoto->setPhotoPath((QString)(const char*)sqlite3_column_text(pstmt,5));
            resPhoto->setPhototype(sqlite3_column_int(pstmt,6));
            return resPhoto;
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

QList<Tbl_photo *> Tbl_photoModel::getPhotoInfo()
{
    QList<Tbl_photo*>resPhotoList;
    Tbl_photo *resPhoto=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT * from tbl_photo";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        while(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            resPhoto=new Tbl_photo();
            resPhoto->setPhotoid(sqlite3_column_int(pstmt,0));
            resPhoto->setUserid(sqlite3_column_int(pstmt,1));
            resPhoto->setPhotoname((QString)(const char*)sqlite3_column_text(pstmt,2));
            resPhoto->setPhotosize((QString)(const char*)sqlite3_column_text(pstmt,3));
            resPhoto->setPhotoDimension((QString)(const char*)sqlite3_column_text(pstmt,4));
            resPhoto->setPhotoPath((QString)(const char*)sqlite3_column_text(pstmt,5));
            resPhoto->setPhototype(sqlite3_column_int(pstmt,6));
            resPhotoList.append(resPhoto);
        }
   }
   else
   {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
   }
    return  resPhotoList;       //不管有没有数据都返回他，只不过没数据的话到时候判断.size即可
}

QList<Tbl_photo *> Tbl_photoModel::getPhotoInfoByTime(QString time)
{
    QList<Tbl_photo*>resPhotoList;
    Tbl_photo *resPhoto=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char sqlstr[150]="select * from tbl_photo where photoname like ?";
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);
    if(res==SQLITE_OK)                                              //打开成功
    {
       QString likeTime= "%"+time+"%";
       qDebug()<<"sqlite3_prepare success";
       //绑定条件
       sqlite3_bind_text(pstmt,1,likeTime.toStdString().c_str(),likeTime.size(),nullptr);
       while(sqlite3_step(pstmt)==SQLITE_ROW)                        //表示准备好一行的数据
       {
            resPhoto=new Tbl_photo();
            resPhoto->setPhotoid(sqlite3_column_int(pstmt,0));
            resPhoto->setUserid(sqlite3_column_int(pstmt,1));
            resPhoto->setPhotoname((QString)(const char*)sqlite3_column_text(pstmt,2));
            resPhoto->setPhotosize((QString)(const char*)sqlite3_column_text(pstmt,3));
            resPhoto->setPhotoDimension((QString)(const char*)sqlite3_column_text(pstmt,4));
            resPhoto->setPhotoPath((QString)(const char*)sqlite3_column_text(pstmt,5));
            resPhoto->setPhototype(sqlite3_column_int(pstmt,6));
            resPhotoList.append(resPhoto);
       }
    }
    else
    {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);   //错误信息
    }
    return resPhotoList;
}

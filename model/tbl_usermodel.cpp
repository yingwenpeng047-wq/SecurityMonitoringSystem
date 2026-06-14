#include "tbl_usermodel.h"

Tbl_userModel::Tbl_userModel():BaseModel ()
{

}

Tbl_user *Tbl_userModel::getUserByAccount(QString account)
{
    Tbl_user *resUser=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char sqlstr[150]="select * from tbl_user where useraccount=?";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,nullptr);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
       qDebug()<<"sqlite3_prepare success";
       //绑定条件
       sqlite3_bind_text(pstmt,1,account.toStdString().c_str(),account.size(),nullptr);
       if(sqlite3_step(pstmt)==SQLITE_ROW)                        //表示准备好一行的数据
       {
            resUser=new Tbl_user();
            resUser->setUserid(sqlite3_column_int(pstmt,0));
            resUser->setUserAccount((QString)(const char*)sqlite3_column_text(pstmt,1)); //sqlite3_column_text返回值是const unsigned char*，强转成const char*
            resUser->setUserName((QString)(const char*)sqlite3_column_text(pstmt,2));
            resUser->setPwd((QString)(const char*)sqlite3_column_text(pstmt,3));
            resUser->setStauts(sqlite3_column_int(pstmt,4));
            return resUser;
       }
       return nullptr;
    }
    else
    {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);   //错误信息
    }
    return nullptr;
}

Tbl_user *Tbl_userModel::getUserByUserId(int userid)
{
    Tbl_user *resUser=nullptr;
    int res=0;
    sqlite3_stmt *pstmt;
    char sqlstr[150]="select * from tbl_user where userid=?";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,nullptr);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
       qDebug()<<"sqlite3_prepare success";
       //绑定条件
       sqlite3_bind_int(pstmt,1,userid);
       if(sqlite3_step(pstmt)==SQLITE_ROW)                        //表示准备好一行的数据
       {
            resUser=new Tbl_user();
            resUser->setUserid(sqlite3_column_int(pstmt,0));
            resUser->setUserAccount((QString)(const char*)sqlite3_column_text(pstmt,1)); //sqlite3_column_text返回值是const unsigned char*，强转成const char*
            resUser->setUserName((QString)(const char*)sqlite3_column_text(pstmt,2));
            resUser->setPwd((QString)(const char*)sqlite3_column_text(pstmt,3));
            resUser->setStauts(sqlite3_column_int(pstmt,4));
            return resUser;
       }
       return nullptr;
    }
    else
    {
        qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码
        qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);   //错误信息
    }
    return nullptr;
}

void Tbl_userModel::addUser(QString useraccount, QString userName, QString pwd, int status, QString regtime)
{
    int res=0;
    sqlite3_stmt *pstmt;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="insert into tbl_user(useraccount,username,pwd,status,regtime)values(?,?,?,?,?)";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        sqlite3_bind_text(pstmt,1,useraccount.toStdString().c_str(),useraccount.size(),nullptr);
        sqlite3_bind_text(pstmt,2,userName.toStdString().c_str(),userName.size(),nullptr);
        sqlite3_bind_text(pstmt,3,pwd.toStdString().c_str(),pwd.size(),nullptr);
        sqlite3_bind_int(pstmt,4,status);
        sqlite3_bind_text(pstmt,5,regtime.toStdString().c_str(),regtime.size(),nullptr);
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_DONE)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"newUser insert successful";
        }
        else
        {
            qDebug()<<"错误码"<<sqlite3_errcode(this->psqlite);    //错误码和错误信息都可以去网上查为什么出错了
            qDebug()<<"错误信息"<<sqlite3_errmsg(this->psqlite);
        }
    }
}

Tbl_user *Tbl_userModel::getLastUser()
{
    int res=0;
    sqlite3_stmt *pstmt;
    Tbl_user *resUser=nullptr;
    char *errmsg;               //存放错误信息
    char sqlstr[150]="SELECT * FROM tbl_user ORDER BY userid DESC LIMIT 1";   //?占位符，预编译检查语法是否有错
    res=sqlite3_prepare(this->psqlite,sqlstr,strlen(sqlstr),&pstmt,NULL);//在执行预处理，并没有真的执行查询
    if(res==SQLITE_OK)                                              //打开成功
    {
        qDebug()<<"sqlite3_prepare success";
        //绑定条件
        if(sqlite3_step(pstmt)==SQLITE_ROW)                        //根据sql语句查询到的结果，一行一行的读取出来
        {
            qDebug()<<"lastUser find successful";
            resUser=new Tbl_user();
            resUser->setUserid(sqlite3_column_int(pstmt,0));
            resUser->setUserAccount((QString)(const char*)sqlite3_column_text(pstmt,1)); //sqlite3_column_text返回值是const unsigned char*，强转成const char*
            resUser->setUserName((QString)(const char*)sqlite3_column_text(pstmt,2));
            resUser->setPwd((QString)(const char*)sqlite3_column_text(pstmt,3));
            resUser->setStauts(sqlite3_column_int(pstmt,4));
            return resUser;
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

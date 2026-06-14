#ifndef SINGLEDBCONNECT_H
#define SINGLEDBCONNECT_H
#include "sqlite3.h"
#include <QDebug>

//数据库连接对象
class singleDBConnect
{
public:
    ~singleDBConnect();
    static singleDBConnect * dbConnect;
    static singleDBConnect * getInstance();

    int openDataBase(char *path);
    void closeDataBase();

    sqlite3 * getSqlite3()const;
private:
    singleDBConnect();                      //构造改成私有化，类外无法new对象
    sqlite3 * psqlite;
};

#endif // SINGLEDBCONNECT_H

#ifndef TBL_USERMODEL_H
#define TBL_USERMODEL_H

#include "model/basemodel.h"

class Tbl_userModel:public BaseModel
{
public:
    Tbl_userModel();
    Tbl_user *getUserByAccount(QString account);
    Tbl_user *getUserByUserId(int userid);
    void addUser(QString useraccount,QString userName,QString pwd,int status,QString regtime);
    Tbl_user *getLastUser();
};

#endif // TBL_USERMODEL_H

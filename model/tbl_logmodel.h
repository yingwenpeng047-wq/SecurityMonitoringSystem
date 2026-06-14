#ifndef TBL_LOGMODEL_H
#define TBL_LOGMODEL_H

#include "model/basemodel.h"

class Tbl_logModel:public BaseModel
{
public:
    Tbl_logModel();
    void addlog(QString time,int userid);
    Tbl_log *getLastLog();
};

#endif // TBL_LOGMODEL_H

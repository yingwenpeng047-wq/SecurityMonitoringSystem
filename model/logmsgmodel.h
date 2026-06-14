#ifndef LOGMSGMODEL_H
#define LOGMSGMODEL_H

#include "model/basemodel.h"

class Logmsgmodel:public BaseModel
{
public:
    Logmsgmodel();
    QList<Logmsg*> getLogMsg();
};

#endif // LOGMSGMODEL_H

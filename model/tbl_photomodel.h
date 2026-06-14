#ifndef TBL_PHOTOMODEL_H
#define TBL_PHOTOMODEL_H

#include "model/basemodel.h"

class Tbl_photoModel:public BaseModel
{
public:
    Tbl_photoModel();
    void addPhotoInfo(int userId,QString photoName,QString photoSize,QString photoDimension,QString photoPath,int photoType);
    Tbl_photo * getLastPhoto();
    QList<Tbl_photo*> getPhotoInfo();
    QList<Tbl_photo*> getPhotoInfoByTime(QString time);
};

#endif // TBL_PHOTOMODEL_H

#ifndef TBL_SETTINGMODEL_H
#define TBL_SETTINGMODEL_H

#include "model/basemodel.h"

class Tbl_settingModel:public BaseModel
{
public:
    Tbl_settingModel();
    Tbl_setting *getTbl_settingInfo();
    void insertSettingInfo(QString videoPath,QString photoPath,QString videoTime,QString cameraInfo);
    void updateSettingInfo(QString videoPath,QString photoPath,QString videoTime,QString cameraInfo);
};

#endif // TBL_SETTINGMODEL_H

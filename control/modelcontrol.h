#ifndef MODELCONTROL_H
#define MODELCONTROL_H


#include "model/basemodel.h"
#include "model/tbl_logmodel.h"
#include "model/tbl_photomodel.h"
#include "model/tbl_recordmodel.h"
#include "model/tbl_settingmodel.h"
#include "model/tbl_usermodel.h"
#include "model/videomsgmodel.h"
#include "model/logmsgmodel.h"

//管理控制model类的创建
class ModelControl
{
public:
    static ModelControl * getInstance();
    ~ModelControl();

    BaseModel *createModel(QString tableName);
private:
    ModelControl();
    static ModelControl * control;
    BaseModel * model;
};

#endif // MODELCONTROL_H
//登录完成先看回放界面的视频，然后进行视频的操作，切换视频，然后查询视频

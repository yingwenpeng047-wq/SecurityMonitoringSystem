#include "modelcontrol.h"

//懒汉式单例
//可以在下面这一行直接new对象出来，但是给的是nullptr，可以做，但是要拖
ModelControl * ModelControl::control=nullptr;

ModelControl *ModelControl::getInstance()
{
    if(ModelControl::control==nullptr)
    {
        ModelControl::control=new ModelControl();
    }
    return ModelControl::control;
}

//饿汉式单例
/*
ModelControl * ModelControl::control=new ModelControl();

//只管伸手要，不管你是否是不是nullptr，所以是饿汉式
ModelControl *ModelControl::getInstance()
{
    return ModelControl::control;
}

*/

ModelControl::ModelControl()
{

}


ModelControl::~ModelControl()
{

}

BaseModel *ModelControl::createModel(QString tableName)
{
    if(tableName=="tbl_log")
    {
        this->model=new Tbl_logModel();
    }
    else if(tableName=="tbl_photo")
    {
        this->model=new Tbl_photoModel();
    }
    else if(tableName=="tbl_record")
    {
        this->model=new Tbl_recordModel();
    }
    else if(tableName=="tbl_setting")
    {
        this->model=new Tbl_settingModel();
    }
    else if(tableName=="tbl_user")
    {
        this->model=new Tbl_userModel();
    }
    else if (tableName=="videomsg")
    {
        this->model=new VideoMsgModel();
    }
    else if(tableName=="logmsg")
    {
        this->model=new Logmsgmodel();
    }
    return this->model;
}



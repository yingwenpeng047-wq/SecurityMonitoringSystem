#include "basemodel.h"

BaseModel::BaseModel()
{
    this->db=singleDBConnect::getInstance();
    this->psqlite=this->db->getSqlite3();
}

BaseModel::~BaseModel()
{

}

Tbl_setting *BaseModel::getTbl_settingInfo()
{

}

void BaseModel::insertSettingInfo(QString videoPath, QString photoPath, QString videoTime, QString cameraInfo)
{

}

void BaseModel::updateSettingInfo(QString videoPath, QString photoPath, QString videoTime, QString cameraInfo)
{

}



Tbl_user *BaseModel::getUserByAccount(QString account)
{

}

void BaseModel::addUser(QString useraccount, QString userName, QString pwd, int status, QString regtime)
{

}

Tbl_user *BaseModel::getLastUser()
{

}

Tbl_user *BaseModel::getUserByUserId(int userid)
{

}

void BaseModel::addPhotoInfo(int userId, QString photoName, QString photoSize, QString photoDimension, QString photoPath, int photoType)
{

}

Tbl_photo *BaseModel::getLastPhoto()
{

}

QList<Tbl_photo *> BaseModel::getPhotoInfo()
{

}

QList<Tbl_photo *> BaseModel::getPhotoInfoByTime(QString time)
{

}

void BaseModel::addVideoRecord(int photoId, int userId, QString videoPath,int number)
{

}

QList<Tbl_record *> BaseModel::getRecordInfo(int currentPage)
{

}

QList<Tbl_record *> BaseModel::getRecordInfoByTime(QString time)
{

}

QList<VideoMsg *> BaseModel::getVideoMsgInfo()
{

}

QList<VideoMsg *> BaseModel::getVideoMsgInfoByTime(QString time)
{

}

void BaseModel::addlog(QString time, int userid)
{

}

Tbl_log *BaseModel::getLastLog()
{

}

QList<Logmsg *> BaseModel::getLogMsg()
{

}




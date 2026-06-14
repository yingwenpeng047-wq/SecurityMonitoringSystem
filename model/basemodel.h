#ifndef BASEMODEL_H
#define BASEMODEL_H

#include "db/singledbconnect.h"
#include "data/tbl_log.h"
#include "data/tbl_photo.h"
#include "data/tbl_record.h"
#include "data/tbl_setting.h"
#include "data/tbl_user.h"
#include "data/videomsg.h"
#include "data/logmsg.h"
#include <QList>

class BaseModel
{
public:
    BaseModel();
    virtual ~BaseModel();

    //设置表操作
    virtual Tbl_setting *getTbl_settingInfo();
    virtual void insertSettingInfo(QString videoPath,QString photoPath,QString videoTime,QString cameraInfo);
    virtual void updateSettingInfo(QString videoPath,QString photoPath,QString videoTime,QString cameraInfo);

    //用户表操作
    virtual Tbl_user *getUserByAccount(QString account);
    virtual void addUser(QString useraccount,QString userName,QString pwd,int status,QString regtime);
    virtual Tbl_user *getLastUser();
    virtual Tbl_user *getUserByUserId(int userid);

    //照片表操作
    virtual void addPhotoInfo(int userId,QString photoName,QString photoSize,QString photoDimension,QString photoPath,int photoType);
    virtual Tbl_photo *getLastPhoto();
    virtual QList<Tbl_photo*> getPhotoInfo();
    virtual QList<Tbl_photo*> getPhotoInfoByTime(QString time);

    //录制视频表操作
    virtual void addVideoRecord(int photoId,int userId,QString videoPath,int number);
    virtual QList<Tbl_record*> getRecordInfo(int currentPage);
    virtual QList<Tbl_record*> getRecordInfoByTime(QString time);           //模糊查询

    //连表查询类
    virtual  QList<VideoMsg*> getVideoMsgInfo();
    virtual  QList<VideoMsg*> getVideoMsgInfoByTime(QString time);   //根据时间信息返回信息

    //日志表操作
    virtual void addlog(QString time,int userid);
    virtual Tbl_log *getLastLog();
    //日志用户表操作
    virtual QList<Logmsg*> getLogMsg();
protected:
    singleDBConnect * db;
    sqlite3 * psqlite;
};

#endif // BASEMODEL_H

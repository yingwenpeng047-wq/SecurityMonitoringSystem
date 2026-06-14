#ifndef TBL_RECORDMODEL_H
#define TBL_RECORDMODEL_H

#include "model/basemodel.h"

class Tbl_recordModel:public BaseModel
{
public:
    Tbl_recordModel();
    void addVideoRecord(int photoId,int userId,QString videoPath,int number);
    QList<Tbl_record*> getRecordInfo(int currentPage);      //从第几页开始查询数据库，每页3个数据
    QList<Tbl_record*> getRecordInfoByTime(QString time);   //根据时间信息返回视频信息
};

#endif // TBL_RECORDMODEL_H

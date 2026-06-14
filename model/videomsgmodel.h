#ifndef VIDEOMSGMODEL_H
#define VIDEOMSGMODEL_H

#include "model/basemodel.h"
class VideoMsgModel:public BaseModel
{
public:
    VideoMsgModel();
    QList<VideoMsg*> getVideoMsgInfo();
    QList<VideoMsg*> getVideoMsgInfoByTime(QString time);
};

#endif // VIDEOMSGMODEL_H

#ifndef VIDEOREPLAYWIN_H
#define VIDEOREPLAYWIN_H

#include "videowidget.h"

#include <QWidget>
#include <QListWidget>
#include <QListWidgetItem>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStackedLayout>
#include <QDebug>
#include <QLabel>
#include <QPushButton>
#include "model/tbl_recordmodel.h"
#include "control/modelcontrol.h"
#include "calendarwidget.h"
#include "model/videomsgmodel.h"
#include <QEventLoop>
#include <QCoreApplication>
class VideoReplayWin : public QWidget
{
    Q_OBJECT
public:
    explicit VideoReplayWin(QWidget *parent = nullptr);
    void init_control();
    void init_connect();
    void updateVideoInfo();
    void recover();
    VideoWidget *getVideoWin() const;
    void setVideoWin(VideoWidget *value);
    void windowInfoUpdate();
    void Sleep(int msec);
private:
    VideoWidget *videoWin;                  //视频播放窗口
    CalendarWidget *calenderWidget;         //日历窗口

    QHBoxLayout *totalLayout;               //总体布局--水平
    QVBoxLayout *leftLayout;                //左边界面布局--垂直
    QStackedLayout *rightLayout;            //右边界面布局--堆栈
    QHBoxLayout *stackVideoLayout;          //视频回放界面的布局--水平
    QVBoxLayout *stackWinVideo_rightLayout; //视频回放界面的右边界面的布局---垂直
    QHBoxLayout *stackWinVideo_right_topLayout;//视频回放界面的右边的上面部分布局--水平
    QStackedLayout *stackWinVideo_right_downLayout;//视频回放界面的右边的下面部分布局--堆栈
    QHBoxLayout *stackPhotoLayout;              //照片列表界面的布局--水平
    QStackedLayout *stackPhoto_leftLayout;      //照片列表界面的左边布局--堆栈
    QVBoxLayout *stackPhoto_rightLayout;        //照片列表界面的右边布局--垂直
    QHBoxLayout *stackWinPhoto_left_nine_layout;//九宫格界面布局--水平
    QHBoxLayout *stackWinPhoto_left_one_layout; //单个照片界面布局--水平
    QHBoxLayout *stackWinPhoto_left_check_Layout;//查询之后的九宫格照片布局--水平

    QWidget *leftW;                         //左边的界面
    QWidget *rightW;                        //右边的界面

    QListWidget *leftW_listWidget;          //左边的列表项
    QListWidgetItem *leftW_listWidget_item1;//左边的列表项的item
    QListWidgetItem *leftW_listWidget_item2;//左边的列表项的item


    QWidget *stackWinVideo;                     //右边的堆栈窗口1--视频回放
    QWidget *stackWinPhoto;                     //右边的堆栈窗口2--照片列表

    QWidget *stackWinPhoto_left;                //照片列表界面的左边
    QWidget *stackWinPhoto_left_nine;           //照片列表界面的左边---九宫格
    QWidget *stackWinPhoto_left_one;            //照片列表界面的左边---单个照片
    QWidget *stackWinPhoto_left_check;          //照片列表界面的左边---查询之后的界面
    QWidget *stackWinPhoto_right;               //照片列表界面的右边

    QListWidget *photoList;                     //照片列表
    QListWidgetItem *photoListItem;             //照片列表的项

    QListWidget *photoInfoList;                 //照片信息的列表
    QListWidgetItem *photoInfoListItem_photoname;         //照片信息的名称
    QListWidgetItem *photoInfoListItem_photosize;         //照片信息的大小
    QListWidgetItem *photoInfoListItem_photodimension;    //尺寸
    QWidget *stackWinVideo_right;               //视频回放界面的右边
    QWidget *stackWinVideo_right_top;           //视频回放界面的右边的上面部分
    QWidget *stackWinVideo_right_down;

    int channelIndex;                           //当前是视频回放还是照片列表     0--视频回放 1--照片列表

    QLabel *videoLabel;                         //视频回放窗口的视频播放画面

    QPushButton *checkBtn;                      //视频回放窗口的查询按钮

    QLabel *singlePhoto;                        //双击显示的单个照片

    ModelControl *con;
    BaseModel *recordModel;
    BaseModel *settingModel;
    BaseModel *videoMsgModel;
    BaseModel *photoModel;

    QPushButton *check_photoBtn;                //照片列表的查询按钮
    //-------------------------------------
    QListWidget *videoListWidegt;               //右边中间视频列表--未查询
    QListWidgetItem *videoListWidgetItem;       //右边中间视频列表项
    QList<VideoMsg*>videoMsgList;               //临时容器
    QList<VideoMsg*>videoMsgList_check;         //临时容器
    QListWidget *videoListWidegt_check;         //右边中间视频列表--已查询
    QListWidgetItem *videoListWidget_checkItem; //右边中间视频列表项
    QListWidget *photoListWidget_check;         //照片列表界面--已查询
    QListWidgetItem *photoListWidget_checkItem; //照片列表界面项--已查询

    QList<Tbl_photo*>photo_List;
    int number;                                 //目前看的是第几个视频

    int number_check;                           //目前看的是第几个视频--查询后

    int pagecount;                              //当前是九宫格还是单个照片      0--九宫格 1--单个  2--查询

    int checkOrnot;                             //判断视频列表是否查询了

    int checkOrnot_photo;                       //判断照片列表是否查询了
    QList<Tbl_photo*>photo_List_check;          //查询之后的照片列表
signals:

public slots:
    void pageChange(QListWidgetItem *item);
    void check();
    void startVideo(QListWidgetItem *item);
    void nextVideo();
    void showPhotoInfo(QListWidgetItem *item);
    void photoPageChange(QListWidgetItem *item);
    void calanderCheck(QString datetime);
};

#endif // VIDEOREPLAYWIN_H

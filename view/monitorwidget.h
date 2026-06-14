#ifndef MONITORWIDGET_H
#define MONITORWIDGET_H


#include <QCameraInfo>
#include <QList>
#include <QWidget>
#include <QListWidget>
#include <QGridLayout>                  //网格布局
#include <QHBoxLayout>                  //水平布局
#include <QStackedLayout>               //堆栈布局
#include <QVBoxLayout>                  //垂直布局
#include <QListWidgetItem>
#include <QLabel>
#include <QPushButton>
#include "Thread/decodevideo.h"
#include "Thread/encodevideo.h"
#include <QMessageBox>
#include "control/modelcontrol.h"
#include "model/tbl_photomodel.h"
#include "model/tbl_usermodel.h"
#include <QDateTime>
#include <QFileInfo>
#include <QDir>
#include <QQueue>                       //队列
#include "data/firstframeinfo.h"

class MonitorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MonitorWidget(QWidget *parent = nullptr);
    void init_control();
    void init_connect();
    DecodeVideo *getDecodeThread() const;
    void setDecodeThread(DecodeVideo *value);

    QPushButton *getPhotoBtn() const;
    void setPhotoBtn(QPushButton *value);

    int getOneorFour() const;
    void setOneorFour(int value);

    EncodeVideo *getEncodeThread() const;
    void setEncodeThread(EncodeVideo *value);

    BaseModel *getSettingModel() const;
    void setSettingModel(BaseModel *value);

private:
    QHBoxLayout *totalLayout;               //总体布局--水平布局
    QVBoxLayout *leftLayout;                //左边布局--垂直布局
    QVBoxLayout *rightLayout;               //右边布局--垂直布局
    QStackedLayout *rightTopLayout;         //右上角总体--堆栈布局
    QHBoxLayout *rightDownLayout;           //右下角--水平布局
    QGridLayout *rightTopItemLayout;        //右上角堆栈布局中的一个界面-----网格布局
    QWidget *leftW;                         //左边界面
    QWidget *rightW;                        //右边界面
    QListWidget *leftW_listWidget;          //左边的列表项
    QWidget *rightTopWin;                   //右上角总体的界面--虚的
    QListWidgetItem *leftW_listWidget_item; //左边列表项的item
    QWidget *rightTopWin_grid;              //右上角的网格画面
    QWidget *rightTopWin_single;            //右上角的单个画面
    QWidget *rightDownWin;                  //右下角的画面
    QLabel *video_channel1;                 //右上角的4个画面，1-4
    QLabel *video_channel2;
    QLabel *video_channel3;
    QLabel *video_channel4;
    QLabel *onechannel;                     //单通道

    DecodeVideo * decodeThread;
    EncodeVideo * encodeThread;
    QImage image;

    QHBoxLayout *layout;                    //单通道的布局

    QPushButton *singleChannelBtn;          //单通道按钮
    QPushButton *fourChannelBtn;            //4通道按钮
    QPushButton *photoBtn;                  //拍照按钮

    int oneorFour;                          //当前单通道还是多通道    0--单通道  1---多通道

    ModelControl *con;
    BaseModel *photomodel;
    BaseModel *settingModel;

    QQueue<FirstFrameInfo*>firstFrameQueue; //首帧照片信息队列
signals:

public slots:
    void receiveImage(QImage image,int index);
    void one_to_four();
    void four_to_one();

    void photo(int userid,QString photoPath);
    void firstPhoto(int userid,QString photoPath);
    void photoFirst();
protected:
    void paintEvent(QPaintEvent *event);
};

#endif // MONITORWIDGET_H

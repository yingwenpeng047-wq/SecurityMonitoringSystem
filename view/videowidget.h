#ifndef VIDEOWIDGET_H
#define VIDEOWIDGET_H

#include <QWidget>
#include "Thread/decodevideo.h"
#include "Thread/encodevideo.h"
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDialog>
#include <QComboBox>
#include "Thread/transformvideo.h"
#include <QFileDialog>
#include <QMessageBox>
#include "model/tbl_photomodel.h"

class VideoWidget:public QWidget
{
public:
    VideoWidget(QWidget *parent=nullptr);
    void init_connect();
    void init_control();
    DecodeVideo *getDecodeThread() const;
    void setDecodeThread(DecodeVideo *value);

    QComboBox *getRateCombox() const;
    void setRateCombox(QComboBox *value);

    int getPauseOrResume() const;
    void setPauseOrResume(int value);

private:
    DecodeVideo * decodeThread;                 //解码线程
    EncodeVideo * encodeThread;                 //编码线程
    TransformVideo *transformThread;            //转码线程
    QImage image;

    QSlider *slider;                            //滚动条
    QVBoxLayout *totalLayout;                   //总体布局--垂直
    QHBoxLayout *topLayout;                     //上面布局--水平
    QVBoxLayout *midLayout;                     //中间布局--垂直
    QHBoxLayout *downLayout;                    //上面布局--水平

    QWidget *topW;                              //上面画面
    QWidget *midW;                              //中间画面

    QWidget *downW;                             //下面画面

    QLabel *label;                              //显示区域
    QLabel *logo;                               //logo
    QLabel *title;                              //安防监控系统的title
    QLabel *rate;                               //倍速标签

    QPushButton *startorStopBtn;                //开始/暂停按钮
    QComboBox *rateCombox;                      //倍速下拉框
    QPushButton *exportBtn;                     //导出按钮
    QComboBox *typeCombox;                      //导出类型下拉框
    QPushButton *photoBtn;                      //截屏按钮

    int num;                                    //滚动条当前数值
    int pauseOrResume;                          //0--暂停 1--继续

    ModelControl *con;
    BaseModel *photoModel;
    BaseModel *settingModel;

    int userid;
public slots:
    void receiveImage(QImage image,int index);
    void startOrStop();
    void changeSpeed(QString text);
    void exportFile();
    void takePhoto();
    void setUserId(int userid);
protected:
    void paintEvent(QPaintEvent *event);
    void closeEvent(QCloseEvent *event);
};

#endif // VIDEOWIDGET_H

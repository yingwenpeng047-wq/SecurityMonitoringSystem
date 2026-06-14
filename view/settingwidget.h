#ifndef SETTINGWIDGET_H
#define SETTINGWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QFileDialog>                                  //文件对话框
#include <QPaintEvent>
#include <QPainter>
#include <QDebug>
#include <QCameraInfo>
#include <QList>
#include <QMessageBox>
#include "control/modelcontrol.h"
#include "view/monitorwidget.h"

class Settingwidget : public QWidget
{
    Q_OBJECT
public:
    explicit Settingwidget(QWidget *parent = nullptr);
    void init_control();
    void init_connect();

    bool getFlag() const;
    void setFlag(bool value);

    QLineEdit *getVideoPathEdit() const;
    void setVideoPathEdit(QLineEdit *value);

    QLineEdit *getPhotoPathEdit() const;
    void setPhotoPathEdit(QLineEdit *value);

    QComboBox *getVideoTimeCombox() const;
    void setVideoTimeCombox(QComboBox *value);

    QComboBox *getCameraInfoCombox() const;
    void setCameraInfoCombox(QComboBox *value);

    bool getNeedInit() const;
    void setNeedInit(bool value);

    bool getNeedUpdate() const;
    void setNeedUpdate(bool value);

    bool getDifferentCamera() const;
    void setDifferentCamera(bool value);

private:
    QLabel *title;                 //标题
    QLabel *videoPath;             //视频存储路径
    QLabel *photoPath;             //图片存储路径
    QLabel *videoTime;             //录屏时间
    QLabel *cameraInfo;            //摄像头配置

    QLineEdit *videoPathEdit;      //视频存储路径编辑框
    QLineEdit *photoPathEdit;      //图片存储路径编辑框

    QPushButton *videoPathBtn;      //视频存储路径按钮
    QPushButton *photoPathBtn;      //图片存储路径按钮
    QPushButton *enterBtn;          //确认按钮
    QPushButton *cancelBtn;         //取消按钮

    QComboBox *videoTimeCombox;     //录屏时间下拉框
    QComboBox *cameraInfoCombox;    //摄像头配置下拉框

    ModelControl *con;
    BaseModel *model;

    bool flag;                      //设置表是否为空       true--空 false--不空

    bool needInit;

    bool needUpdate;                //需要更新Initdecode里面的路径

    bool differentCamera;

signals:
    void backMainWidget();

public slots:
    void selectVideoPath();
    void selectPhotoPath();
    void sureSetting();
    // QWidget interface

};

#endif // SETTINGWIDGET_H

#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include "view/settingwidget.h"
#include "view/loginwidget.h"
#include "Thread/decodevideo.h"
#include "Thread/encodevideo.h"
#include "Thread/transformvideo.h"
#include <QCameraInfo>
#include <QList>
#include <QHBoxLayout>                  //水平布局
#include <QStackedLayout>               //堆栈布局
#include <QListWidget>                  //列表项
#include <QVBoxLayout>                  //垂直布局
#include <QButtonGroup>                 //按钮组
#include <QStackedWidget>               //堆栈界面
#include <QTimer>
#include "view/monitorwidget.h"
#include "view/logcheckwin.h"
#include "view/videoreplaywin.h"
#include "control/modelcontrol.h"

enum PageIndex {
    MONITOR = 0,
    LOGCHECK = 1,
    REPLAY = 2,
};

class MainWidget:public QWidget
{
    Q_OBJECT
public:
    MainWidget(QWidget *parent=nullptr);
    void init_control();                //初始化控件
    void init_connect();                //建立连接
    Settingwidget *getSettingWidget() const;
    void setSettingWidget(Settingwidget *value);

    MonitorWidget *getMonitorWidget() const;
    void setMonitorWidget(MonitorWidget *value);

private:
    Settingwidget * settingWidget;       //设置界面
    LoginWidget * loginWidget;           //登录界面
    MonitorWidget *monitorWidget;        //下面的监控画面
    LogCheckWin *logCheckWidget;         //日志检查界面
    VideoReplayWin *videoReplayWin;      //视频回放界面
    //布局方式
    QVBoxLayout *totalLayout;             //总体布局--垂直
    QHBoxLayout *topLayout;               //顶部的布局--水平
    QStackedLayout *downLayout;           //底部的布局--堆栈
    //QWidget
    QWidget *topWin,*downWin;
    QStackedWidget *topStackWidget;       //顶部的登录按钮/个人信息的一个切换

    //QPushbutton
    QPushButton *loginBtn;               //登录按钮
    QPushButton *monitorBtn;             //监控模式按钮
    QPushButton *replayBtn;              //回放模式按钮
    QPushButton *logCheckBtn;            //日志查询按钮
    QPushButton *settingBtn;             //系统设置按钮
    //QLabel
    QLabel *logoLbl;                     //主界面上部分的logo
    QLabel *titleLbl;                    //主界面上部分的标题
    QLabel *userinfoLbl;                 //主界面上部分的欢迎xxx
    QLabel *timeLbl;                     //主界面上部分的系统时间的显示

    QTimer *timer;

    ModelControl *con;
    BaseModel *model;

    int userid;

    bool isLogin;                        //判断是否登录过了
signals:
    void beginPhoto(int userid,QString photoPath);
    void first_photo(int userid,QString photoPath);
    void emitUseritToVideoWin(int userid);
    void addLog();
public slots:
    void backMainWidget_setting();
    void showMyself(Tbl_user * user);
    void updateTime();
    void goLoginWin();
    void goSettingWin();
    void showMonitor();
    void showReplay();
    void showLog();
    void takePhoto();
    void firstPhoto();
};

#endif // MAINWIDGET_H

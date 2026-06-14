#ifndef LOGCHECKWIN_H
#define LOGCHECKWIN_H

#include <QWidget>
#include <QListWidget>
#include <QListWidgetItem>
#include "control/modelcontrol.h"
#include "model/basemodel.h"
#include "model/tbl_logmodel.h"
#include <QHBoxLayout>                      //水平布局
#include <QVBoxLayout>                      //垂直布局
#include <QTableWidget>                     //表格窗口
#include <QHeaderView>
#include "data/logmsg.h"

class LogCheckWin : public QWidget
{
    Q_OBJECT
public:
    explicit LogCheckWin(QWidget *parent = nullptr);
    void init_control();
    void init_connect();
signals:

private:
    QHBoxLayout *totalLayout;               //总体布局--水平
    QVBoxLayout *leftLayout;                //左边界面的布局--垂直
    QVBoxLayout *rightLayout;               //右边界面的布局--垂直
    QWidget *rightW;
    QWidget *leftW;                         //左边界面
    QTableWidget *tableW;                   //右边界面
    QListWidget *leftWinListWidget;         //左边界面的列表
    QListWidgetItem *leftWinListWidget_item;//左边界面列表的项

    ModelControl *con;
    BaseModel *logModel;
    BaseModel *logmsgModel;
    BaseModel *userModel;

    QList<Logmsg*>logMsgList;               //存放日志信息的容器
public slots:
    void updateLogInfo();

};

#endif // LOGCHECKWIN_H

#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include <QGraphicsView>
#include <QIcon>
#include <QPixmap>
#include <QBrush>
#include <QGraphicsScene>       //场景
#include "myitem.h"
#include <QTimer>               //定时器
#include <QLabel>
#include <QMovie>
#include <QGraphicsProxyWidget>
#include <QTime>
#include "view/mainwidget.h"
#include "control/modelcontrol.h"
#include "model/tbl_settingmodel.h"

class myWidget : public QGraphicsView
{
    Q_OBJECT
public:
    explicit myWidget(QWidget *parent = nullptr);
    void Sleep(int msec);
private:
    QGraphicsScene *myScene;
    MyItem *item1;
    MyItem *item2;
    MyItem *item3;
    QTimer *timer;

    QLabel *gifLabel;       //动图图标
    QMovie *gifMovie;
    QGraphicsProxyWidget *gifProxy;

    MainWidget *mainWin;    //主界面
    ModelControl *con;
    BaseModel *model;

signals:


public slots:
    void stopTimer();
};

#endif // MYWIDGET_H

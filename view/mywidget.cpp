#include "mywidget.h"

//view 摄像机,展示的窗口
//scene场景，管理图元，无展示外框
//item 图元 添加到场景中 paint重绘 boundingRect

myWidget::myWidget(QWidget *parent):QGraphicsView(parent)
{
    this->mainWin=new MainWidget();
    this->con=ModelControl::getInstance();
    this->model=this->con->createModel("tbl_setting");
    //设置窗口大小
    //设置图标
    //设置背景
    this->setWindowTitle("欢迎界面");
    this->setFixedSize(1366,600);
    this->setWindowIcon(QIcon(":/images/openicon.png"));
    this->setBackgroundBrush(QBrush(QPixmap(":/images/openbg.jpg")));    //背景自适应长宽高QPixmap(":/images/openBg.jpg").scaled(this->size())
    //场景
    this->myScene=new QGraphicsScene();
    this->setScene(this->myScene);
    //场景和视图的中心一致
    this->setSceneRect(0,0,this->width()-2,this->height()-2);            //设置场景的矩形区域
    //创建图元
    this->item1=new MyItem(":/images/tomato.png",0);
    this->item2=new MyItem(":/images/tomato.png",1);

    this->item1->setScale(0.75);        //图标缩放0.75
    this->item2->setScale(0.75);
    //创建站位
    this->item1->setPos(10,this->height()/2+20);//xy坐标
    this->item2->setPos(1356,this->height()/2+20);
    //图元添加到场景
    this->myScene->addItem(this->item1);
    this->myScene->addItem(this->item2);
    //创建定时器
    this->timer=new QTimer();
    this->timer->start(40);       //人眼1s要至少观察25张照片才能感觉连续
    //定时时间到，信号发出，场景接收到，操作图元进行移动
    connect(this->timer,SIGNAL(timeout()),this->myScene,SLOT(advance()));   //调用的场景的advance，但是场景会让图元去advance
    connect(this->item2,SIGNAL(stopTimer()),this,SLOT(stopTimer()));
}



void myWidget::stopTimer()
{
    //关闭定时器
    this->timer->stop();
    //把第三个图片显示出来--爆炸的图片
    this->item1->setVisible(false);                           //隐藏掉
    this->item2->setVisible(false);                           //隐藏掉
    this->item3=new MyItem(":/images/boom.png",0);
    this->item3->setPos(this->item1->x(),this->item1->y());   //在碰撞处显示爆炸的图标
    this->item3->setScale(0.5);                               //设置缩放
    this->myScene->addItem(this->item3);
    Sleep(1000);                                              //延迟1s
    this->close();
    //判断设置表是否为空，为空就显示，不为空就直接进入主界面
    Tbl_setting *setting=this->model->getTbl_settingInfo();

    if(setting==nullptr)                                     //设置表是空的
    {
        this->mainWin->getSettingWidget()->setFlag(true);
        this->mainWin->getSettingWidget()->show();
    }
    else {
        this->mainWin->getSettingWidget()->setFlag(false);
        this->mainWin->getSettingWidget()->getVideoPathEdit()->setText(setting->getVideoPath());
        this->mainWin->getSettingWidget()->getPhotoPathEdit()->setText(setting->getPhotoPath());
        this->mainWin->getSettingWidget()->getVideoTimeCombox()->setCurrentText(setting->getVideoTime());
        this->mainWin->getSettingWidget()->getCameraInfoCombox()->setCurrentText(setting->getCameraSetting());
        this->mainWin->show();
    }
}


//延时函数
void myWidget::Sleep(int msec)
{
    QTime dieTime = QTime::currentTime().addMSecs(msec);
    while( QTime::currentTime()<dieTime)
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}





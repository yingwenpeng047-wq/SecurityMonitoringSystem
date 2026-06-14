#include "mainwidget.h"


/*
/①点击其他界面的按钮就停止解码和编码，点击监控模式再开始
/②编码的代码要换成最新的，同时采集满了3分钟(3*60*24=4320)也就是4320帧就停止编码
*/

MainWidget::MainWidget(QWidget *parent):QWidget(parent)
{
    //初始化一些界面
    this->settingWidget=new Settingwidget();
    this->loginWidget=new LoginWidget();
    this->monitorWidget=new MonitorWidget(this);
    this->logCheckWidget=new LogCheckWin(this);
    this->videoReplayWin=new VideoReplayWin(this);
    this->timer=new QTimer(this);
    this->isLogin=false;

    this->con=ModelControl::getInstance();
    this->model=this->con->createModel("tbl_log");
    this->init_control();
    this->init_connect();
    this->timer->start(1000);
}

void MainWidget::init_control()
{
    //1.窗口设置
    this->setWindowTitle("安防监控系统主界面");                  //窗口标题
    this->setWindowIcon(QIcon(":/images/mainicon.png"));      //窗口图标
    this->resize(1366,700);                                   //不超过1366*768
    //2.初始化控件
    this->totalLayout=new QVBoxLayout();        //总布局
    //------------上面----------------
    this->topWin=new QWidget();
    this->topWin->setStyleSheet("border:none;background:#00FFFF");
    this->topLayout=new QHBoxLayout(this);
        this->logoLbl=new QLabel(this);
        this->logoLbl->setPixmap(QPixmap(":/images/mainlogo.png").scaledToHeight(40, Qt::SmoothTransformation));
        this->titleLbl=new QLabel("安防监控系统",this);
        this->titleLbl->setStyleSheet("font-size:24px");
        this->monitorBtn=new QPushButton("监控模式",this);
        this->replayBtn=new QPushButton("回放模式",this);
        this->logCheckBtn=new QPushButton("日志查询",this);
        this->settingBtn=new QPushButton("系统设置",this);
        this->monitorBtn->setCheckable(true);
        this->logCheckBtn->setCheckable(true);
        this->settingBtn->setCheckable(true);
        this->replayBtn->setCheckable(true);
        QButtonGroup *buttongroup=new QButtonGroup(this);
        buttongroup->addButton(monitorBtn);
        buttongroup->addButton(replayBtn);
        buttongroup->addButton(logCheckBtn);
        buttongroup->addButton(settingBtn);
        buttongroup->setExclusive(true);
        QString setStyleSheet="QPushButton{border:1px solid black;font-size:20px;width:90px;height:50px}"
                              "QPushButton:hover{background:lightgray;color:darkorange}"
                              "QPushButton:pressed{background:#FFFF77}"
                              "QPushButton:checked{color:black;background:#00FF00}";
        this->monitorBtn->setStyleSheet(setStyleSheet);
        this->replayBtn->setStyleSheet(setStyleSheet);
        this->logCheckBtn->setStyleSheet(setStyleSheet);
        this->settingBtn->setStyleSheet(setStyleSheet);
        this->loginBtn=new QPushButton("登录",this);
        this->loginBtn->setStyleSheet("QPushButton{border:1px solid black;font-size:20px;width:90px;height:50px}"
                                     "QPushButton:hover{background:lightgray;color:darkorange}"
                                     "QPushButton:pressed{background:#FFFF77}"
                                     );
        this->userinfoLbl=new QLabel(this);
        this->userinfoLbl->setStyleSheet("font-size:18px");
        this->userinfoLbl->setAlignment(Qt::AlignCenter);
        this->topStackWidget= new QStackedWidget();
        topStackWidget->addWidget(this->loginBtn);
        topStackWidget->addWidget(this->userinfoLbl);
        topStackWidget->setMaximumWidth(140);
        topStackWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        QDateTime currentDateTime =QDateTime::currentDateTime();
        QString timeString = currentDateTime.toString("yyyy-MM-dd hh:mm:ss");       //显示时间
        this->timeLbl=new QLabel(timeString,this);
        this->timeLbl->setStyleSheet("font-size:18px");
        this->topLayout->addWidget(this->logoLbl,2);
        this->topLayout->addWidget(this->titleLbl,4);
        this->topLayout->addWidget(this->monitorBtn,2);
        this->topLayout->addWidget(this->replayBtn,2);
        this->topLayout->addWidget(this->logCheckBtn,2);
        this->topLayout->addWidget(this->settingBtn,2);
        this->topLayout->addWidget(topStackWidget,2);
        this->topLayout->addWidget(this->timeLbl,2);
        this->topLayout->setSpacing(5);
        this->topLayout->setMargin(10);
        this->topWin->setLayout(this->topLayout);

    //------------下面----------------
    this->downWin=new QWidget(this);
    this->downWin->setStyleSheet("background:#ffffff");
    this->downLayout=new QStackedLayout();
        //监控界面、回放界面、日志查看界面
        //new出来，加入到堆栈布局里面，然后给每个相应的按钮按下时候设置setcurrentindex
        this->downLayout->addWidget(this->monitorWidget);
        this->downLayout->addWidget(this->logCheckWidget);
        this->downLayout->addWidget(this->videoReplayWin);
        this->downWin->setLayout(this->downLayout);
    this->totalLayout->addWidget(this->topWin,1);
    this->totalLayout->addWidget(this->downWin,7);
    this->totalLayout->setSpacing(0);
    this->totalLayout->setMargin(0);
    this->setLayout(this->totalLayout);
}

void MainWidget::init_connect()
{
    connect(this->settingWidget,&Settingwidget::backMainWidget,this,&MainWidget::backMainWidget_setting);
    connect(this->loginWidget,&LoginWidget::backMainWin,this,&MainWidget::showMyself);
    connect(this->timer,&QTimer::timeout,this,&MainWidget::updateTime);
    connect(this->loginBtn,&QPushButton::clicked,this,&MainWidget::goLoginWin);             //登录点击
    connect(this->settingBtn,&QPushButton::clicked,this,&MainWidget::goSettingWin);         //设置界面点击
    connect(this->monitorBtn,&QPushButton::clicked,this,&MainWidget::showMonitor);          //监控模式点击
    connect(this->replayBtn,&QPushButton::clicked,this,&MainWidget::showReplay);            //回放模式点击
    connect(this->logCheckBtn,&QPushButton::clicked,this,&MainWidget::showLog);             //日志查询点击
    connect(this->monitorWidget->getPhotoBtn(),&QPushButton::clicked,this,&MainWidget::takePhoto);
    connect(this,&MainWidget::beginPhoto,this->monitorWidget,&MonitorWidget::photo);

    //发送一个首帧信号过来，
    connect(this->monitorWidget->getEncodeThread(),&EncodeVideo::firstFrame,this,&MainWidget::firstPhoto);
    connect(this,&MainWidget::first_photo,this->monitorWidget,&MonitorWidget::firstPhoto);

    connect(this,&MainWidget::emitUseritToVideoWin,this->videoReplayWin->getVideoWin(),&VideoWidget::setUserId);
    connect(this,&MainWidget::addLog,this->logCheckWidget,&LogCheckWin::updateLogInfo);
}

Settingwidget *MainWidget::getSettingWidget() const
{
    return settingWidget;
}

void MainWidget::setSettingWidget(Settingwidget *value)
{
    settingWidget = value;
}

MonitorWidget *MainWidget::getMonitorWidget() const
{
    return monitorWidget;
}

void MainWidget::setMonitorWidget(MonitorWidget *value)
{
    monitorWidget = value;
}

void MainWidget::backMainWidget_setting()
{
    if(this->settingWidget->getNeedInit()==true)
    {
        this->monitorWidget->getDecodeThread()->initDecode("video="+this->settingWidget->getCameraInfoCombox()->currentText(),1);
        this->monitorWidget->getEncodeThread()->initEncode(this->monitorWidget->getDecodeThread()->getWidth(),this->monitorWidget->getDecodeThread()->getHeight(),this->settingWidget->getVideoPathEdit()->text()+"/"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")+".H264");
        this->monitorWidget->getDecodeThread()->start();
        this->monitorWidget->getEncodeThread()->start();
        this->settingWidget->setNeedInit(false);
    }
    if(this->monitorWidget->getDecodeThread()->getNeedUpdate()==true)
    {
        this->monitorWidget->getDecodeThread()->initDecode("video="+this->settingWidget->getCameraInfoCombox()->currentText(),1);
        this->monitorWidget->getEncodeThread()->initEncode(this->monitorWidget->getDecodeThread()->getWidth(),this->monitorWidget->getDecodeThread()->getHeight(),this->settingWidget->getVideoPathEdit()->text()+"/"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")+".H264");
        this->monitorWidget->getDecodeThread()->start();
        this->monitorWidget->getEncodeThread()->start();
        this->monitorWidget->getDecodeThread()->setNeedUpdate(false);
    }
    this->settingWidget->close();
    this->show();
}

void MainWidget::showMyself(Tbl_user * user)
{
    this->userid=user->getUserid();
    //正常来说就是显示之前已经有的记录，然后我登陆成功后，再次发送信号，给他新加一个
    QDateTime currentDateTime = QDateTime::currentDateTime();
    QString timeString = currentDateTime.toString("yyyy.MM.dd");

    this->model->addlog(timeString,this->userid);            //新增日志表信息
    emit addLog();

    emit emitUseritToVideoWin(this->userid);
    this->userinfoLbl->setText("你好,"+user->getUserAccount());

    this->monitorWidget->getDecodeThread()->threadResume();
    this->monitorWidget->getEncodeThread()->threadResume();
    this->topStackWidget->setCurrentIndex(1);
    this->isLogin=true;
    this->loginWidget->close();
    this->show();
}

void MainWidget::updateTime()
{
    QDateTime currentDateTime = QDateTime::currentDateTime();
    QString timeString = currentDateTime.toString("yyyy-MM-dd hh:mm:ss");       //显示时间--tostring是变成QString
    this->timeLbl->setText(timeString);
}

void MainWidget::goLoginWin()
{
    this->monitorWidget->getDecodeThread()->threadPause();
    this->monitorWidget->getEncodeThread()->threadPause();
    this->close();
    this->loginWidget->show();
}

void MainWidget::goSettingWin()
{
    this->monitorWidget->getDecodeThread()->threadPause();
    this->monitorWidget->getEncodeThread()->threadPause();
    this->close();
    this->settingWidget->show();
}

void MainWidget::showMonitor()
{
    if(this->isLogin==true)
    {
        this->monitorWidget->getDecodeThread()->threadResume();
        this->monitorWidget->getEncodeThread()->threadResume();
        downLayout->setCurrentIndex(MONITOR);
    }
    else {
        QMessageBox::information(this,"提醒","还未登录，无法进入监控界面",QMessageBox::Ok,QMessageBox::Ok);
    }

}

void MainWidget::showReplay()
{
    if(this->isLogin==true)
    {
        //更新照片列表和视频列表的新数据
        this->videoReplayWin->windowInfoUpdate();
        this->monitorWidget->getDecodeThread()->threadPause();
        this->monitorWidget->getEncodeThread()->threadPause();
        downLayout->setCurrentIndex(REPLAY);
    }
    else {
        QMessageBox::information(this,"提醒","还未登录，无法进入回放界面",QMessageBox::Ok,QMessageBox::Ok);
    }
}

void MainWidget::showLog()
{
    if(this->isLogin==true)
    {
        this->monitorWidget->getDecodeThread()->threadPause();
        this->monitorWidget->getEncodeThread()->threadPause();
        downLayout->setCurrentIndex(LOGCHECK);
    }
    else {
        QMessageBox::information(this,"提醒","还未登录，无法进入日志界面",QMessageBox::Ok,QMessageBox::Ok);
    }
}

//如果监控界面的是单通道情况且登录完成的情况下进行拍照
void MainWidget::takePhoto()
{
    //未登录
    if(this->isLogin==false)           //还没登录
    {
        QMessageBox::StandardButton result=QMessageBox::information(this,"提醒","还未登录，无法拍照",QMessageBox::Ok|QMessageBox::Cancel,QMessageBox::Ok);
        if(result==QMessageBox::Ok)
        {
            this->close();
            this->loginWidget->show();
        }
        return;
    }
    //单通道不满足
    else if(this->monitorWidget->getOneorFour()==1)
    {
        QMessageBox::information(this,"提醒","单通道情况下才能拍照",QMessageBox::Ok,QMessageBox::Ok);
        return;
    }
    //拍照操作
    QString photoPath=this->settingWidget->getPhotoPathEdit()->text();

    emit beginPhoto(userid,photoPath);
}

void MainWidget::firstPhoto()
{
    QString photoPath=this->settingWidget->getPhotoPathEdit()->text();
    emit first_photo(this->userid,photoPath);
}



#include "videoreplaywin.h"

VideoReplayWin::VideoReplayWin(QWidget *parent) : QWidget(parent)
{
    this->channelIndex=0;                       //默认是视频回放
    this->videoWin=new VideoWidget();
    this->calenderWidget=new CalendarWidget();
    this->con=ModelControl::getInstance();
    this->recordModel=this->con->createModel("tbl_record");
    this->settingModel=this->con->createModel("tbl_setting");
    this->videoMsgModel=this->con->createModel("videomsg");
    this->photoModel=this->con->createModel("tbl_photo");
    this->videoMsgList=this->videoMsgModel->getVideoMsgInfo();
    this->number=0;
    this->number_check=0;
    this->pagecount=0;                         //九宫格
    this->checkOrnot=0;                        //未查询
    this->init_control();
    this->init_connect();
}

void VideoReplayWin::init_control()
{
    QFont font;
    font.setPointSize(12);
    this->resize(1100,600);
    //分页面，不用设置标题和图标等信息
    this->totalLayout=new QHBoxLayout();            //总布局
    //------------左边----------------
    this->leftW=new QWidget();
    this->leftW->setStyleSheet("background-color:#AAAAAA");
    this->leftLayout=new QVBoxLayout();
    this->leftW_listWidget=new QListWidget();
    this->leftW_listWidget_item1=new QListWidgetItem("视频回放",this->leftW_listWidget);
    this->leftW_listWidget_item1->setData(Qt::UserRole,0);
    this->leftW_listWidget_item2=new QListWidgetItem("照片列表",this->leftW_listWidget);
    this->leftW_listWidget_item2->setData(Qt::UserRole,1);
    this->leftW_listWidget->setStyleSheet("QListWidget{background-color:dimgray;border:1px solid dimgray;padding:10 15px}"
                                          "QListWidget::item{color:white;margin:10px;height:30px}"
                                          "QListWidget::item:selected{background-color: darkturquoise;color: black;}"//dimgray darkturquoise
                                          "QListWidget::item:hover{background-color: dimgray;color: darkorange;}");
        this->leftW_listWidget->setFont(font);
        this->leftLayout->addWidget(this->leftW_listWidget);
        this->leftLayout->setMargin(0);
        this->leftW->setLayout(this->leftLayout);
    //------------右边------------------
    this->rightW=new QWidget();
    this->rightLayout=new QStackedLayout();                 //右边是堆栈布局
        this->stackWinVideo=new QWidget();                  //右边的视频回放界面
        this->stackVideoLayout=new QHBoxLayout();
            this->videoLabel=new QLabel("默认播放最后一个视频",this);
            this->videoLabel->setStyleSheet("border:1px solid black;font-size:18px");
            this->stackWinVideo_right=new QWidget();                        //右边的右边
                this->stackWinVideo_rightLayout=new QVBoxLayout();
                      this->stackWinVideo_right_top=new QWidget();          //右边的右边的上面
                      this->stackWinVideo_right_topLayout=new QHBoxLayout();
                           this->checkBtn=new QPushButton("查询",this);
                           this->checkBtn->setStyleSheet("font-size:18px");
                           this->stackWinVideo_right_topLayout->addWidget(this->checkBtn);
                           //查询按钮左对齐
                           this->stackWinVideo_right_topLayout->setAlignment(Qt::AlignLeft);
                           this->stackWinVideo_right_topLayout->addStretch();
                           this->stackWinVideo_right_top->setLayout(this->stackWinVideo_right_topLayout);
                      this->stackWinVideo_right_down=new QWidget();         //右边右边的下面
                      this->stackWinVideo_right_downLayout=new QStackedLayout();
                           this->videoListWidegt=new QListWidget();                     //未查询的列表
                           this->videoListWidegt->setIconSize(QSize(100,100));
                           QString videoPath,photoPath;
                           for(int i=0;i<this->videoMsgList.size();i++)
                           {
                               videoPath=this->videoMsgList[i]->getVideoPath().split("/").last();       //获取到2025....h264类型
                               photoPath=this->videoMsgList[i]->getPhotoPath();
                               this->videoListWidgetItem=new QListWidgetItem(QIcon(photoPath),videoPath,this->videoListWidegt);
                               //塞自定义数据类型videoMsg*,同时再塞一个下标进去
                               this->videoListWidgetItem->setData(Qt::UserRole,QVariant::fromValue(this->videoMsgList[i]));
                               this->videoListWidgetItem->setData(Qt::UserRole+1,i);
                           }
                           this->videoListWidegt_check=new QListWidget();               //已查询的列表
                           this->videoListWidegt_check->setIconSize(QSize(100,100));
                           this->stackWinVideo_right_downLayout->addWidget(this->videoListWidegt);
                           this->stackWinVideo_right_downLayout->addWidget(this->videoListWidegt_check);
                           this->stackWinVideo_right_down->setLayout(this->stackWinVideo_right_downLayout);
                this->stackWinVideo_rightLayout->addWidget(this->stackWinVideo_right_top,1);
                this->stackWinVideo_rightLayout->addWidget(this->stackWinVideo_right_down,4);
                this->stackWinVideo_right->setLayout(this->stackWinVideo_rightLayout);
        this->stackVideoLayout->addWidget(this->videoLabel,4);
        this->stackVideoLayout->addWidget(this->stackWinVideo_right,2);
        this->stackWinVideo->setLayout(this->stackVideoLayout);
        this->stackWinPhoto=new QWidget();                  //右边的照片列表界面
            this->stackPhotoLayout=new QHBoxLayout();
                this->stackWinPhoto_left=new QWidget();                                     //照片区域
                this->stackPhoto_leftLayout=new QStackedLayout();
                    this->stackPhoto_leftLayout->setAlignment(Qt::AlignCenter);
                    this->stackWinPhoto_left_nine=new QWidget();                            //照片区域堆栈1--九宫格
                    this->stackWinPhoto_left_nine->setMinimumWidth(725);
                    this->stackWinPhoto_left_nine_layout=new QHBoxLayout();
                        this->photoList=new QListWidget();
                        this->photoList->setViewMode(QListView::IconMode);                  //图标模式
                        this->photoList->setDragEnabled(false);
                        this->photoList->setIconSize(QSize(220,220));                       //设置图片大小
                        this->photo_List=this->photoModel->getPhotoInfo();
                        for(int i=0;i<this->photo_List.size();i++)
                        {
                           this->photoListItem=new QListWidgetItem(this->photoList);
                           this->photoListItem->setIcon(QIcon(this->photo_List[i]->getPhotoPath()));
                           this->photoListItem->setData(Qt::UserRole,QVariant::fromValue(this->photo_List[i]));     //每个图片设置了一个照片信息
                        }
                        this->stackWinPhoto_left_nine_layout->addWidget(this->photoList);
                        this->stackWinPhoto_left_nine->setLayout(this->stackWinPhoto_left_nine_layout);
                    this->stackWinPhoto_left_one=new QWidget();                             //照片区域堆栈2--放大版
                    this->stackWinPhoto_left_one_layout=new QHBoxLayout();
                        this->singlePhoto=new QLabel(this->stackWinPhoto_left_one);
                        this->singlePhoto->setAlignment(Qt::AlignCenter);
                        this->stackWinPhoto_left_one_layout->addWidget(this->singlePhoto);
                        this->stackWinPhoto_left_one->setLayout(this->stackWinPhoto_left_one_layout);
                    this->stackWinPhoto_left_check=new QWidget();                           //照片区域堆栈3--查询版
                    this->stackWinPhoto_left_check->setMinimumWidth(725);
                    this->stackWinPhoto_left_check_Layout=new QHBoxLayout();
                        this->photoListWidget_check=new QListWidget();
                        this->photoListWidget_check->setViewMode(QListView::IconMode);
                        this->photoListWidget_check->setDragEnabled(false);
                        this->photoListWidget_check->setIconSize(QSize(220,220));
                        this->stackWinPhoto_left_check_Layout->addWidget(this->photoListWidget_check);
                        this->stackWinPhoto_left_check->setLayout(this->stackWinPhoto_left_check_Layout);
                    this->stackPhoto_leftLayout->addWidget(this->stackWinPhoto_left_nine);
                    this->stackPhoto_leftLayout->addWidget(this->stackWinPhoto_left_one);
                    this->stackPhoto_leftLayout->addWidget(this->stackWinPhoto_left_check);
                    this->stackWinPhoto_left->setLayout(this->stackPhoto_leftLayout);
                this->stackWinPhoto_right=new QWidget();
                this->stackWinPhoto_right->setStyleSheet("border:none;font-size:15px");
                this->stackPhoto_rightLayout=new QVBoxLayout();
                    this->photoInfoList=new QListWidget();
                    this->photoInfoList->setSpacing(10);                //项之间的间距
                    this->photoInfoListItem_photoname=new QListWidgetItem("图片名称",this->photoInfoList);
                    this->photoInfoListItem_photosize=new QListWidgetItem("图片大小",this->photoInfoList);
                    this->photoInfoListItem_photodimension=new QListWidgetItem("图片尺寸",this->photoInfoList);

                    this->check_photoBtn=new QPushButton("查询",this);
                    this->check_photoBtn->setStyleSheet("font-size:18px;border:1px solid black");
                    this->stackPhoto_rightLayout->addWidget(this->photoInfoList);
                    this->stackPhoto_rightLayout->addWidget(this->check_photoBtn);
                    this->stackWinPhoto_right->setLayout(this->stackPhoto_rightLayout);
            this->stackPhotoLayout->addWidget(this->stackWinPhoto_left,7);
            this->stackPhotoLayout->addWidget(this->stackWinPhoto_right,3);
            this->stackWinPhoto->setLayout(this->stackPhotoLayout);
        this->rightLayout->addWidget(this->stackWinVideo);
        this->rightLayout->addWidget(this->stackWinPhoto);
        this->rightW->setLayout(this->rightLayout);
    this->totalLayout->addWidget(this->leftW,1);
    this->totalLayout->addWidget(this->rightW,6);
    this->totalLayout->setSpacing(0);
    this->totalLayout->setMargin(0);
    this->setLayout(this->totalLayout);
}


void VideoReplayWin::init_connect()
{
    connect(this->leftW_listWidget,&QListWidget::itemClicked,this,&VideoReplayWin::pageChange);
    connect(this->checkBtn,&QPushButton::clicked,this,&VideoReplayWin::check);
    connect(this->check_photoBtn,&QPushButton::clicked,this,&VideoReplayWin::check);
    connect(this->videoListWidegt,&QListWidget::itemClicked,this,&VideoReplayWin::startVideo);
    connect(this->videoWin->getDecodeThread(),&DecodeVideo::end,this,&VideoReplayWin::nextVideo);
    connect(this->photoList,&QListWidget::itemClicked,this,&VideoReplayWin::showPhotoInfo);
    connect(this->photoList,&QListWidget::itemDoubleClicked,this,&VideoReplayWin::photoPageChange);
    connect(this->calenderWidget,&CalendarWidget::dateSelected,this,&VideoReplayWin::calanderCheck);

    connect(this->videoListWidegt_check,&QListWidget::itemClicked,this,&VideoReplayWin::startVideo);

    connect(this->photoListWidget_check,&QListWidget::itemClicked,this,&VideoReplayWin::showPhotoInfo);
    connect(this->photoListWidget_check,&QListWidget::itemDoubleClicked,this,&VideoReplayWin::photoPageChange);
}

VideoWidget *VideoReplayWin::getVideoWin() const
{
    return videoWin;
}

void VideoReplayWin::setVideoWin(VideoWidget *value)
{
    videoWin = value;
}

void VideoReplayWin::windowInfoUpdate()
{
    //清空视频数据
    if(this->videoListWidegt->count()>0)        //有数据
    {
        this->videoListWidegt->clear();         //清空里面的数据项目和内存空间
        qDeleteAll(this->videoMsgList);
        this->videoMsgList.clear();
    }
    //获取新的视频数据
    this->videoMsgList=this->videoMsgModel->getVideoMsgInfo();
    QString videoPath,photoPath;
    for(int i=0;i<this->videoMsgList.size();i++)
    {
        videoPath=this->videoMsgList[i]->getVideoPath().split("/").last();       //获取到2025....h264类型
        photoPath=this->videoMsgList[i]->getPhotoPath();
        this->videoListWidgetItem=new QListWidgetItem(QIcon(photoPath),videoPath,this->videoListWidegt);
        //塞自定义数据类型videoMsg*,同时再塞一个下标进去
        this->videoListWidgetItem->setData(Qt::UserRole,QVariant::fromValue(this->videoMsgList[i]));
        this->videoListWidgetItem->setData(Qt::UserRole+1,i);
    }
    //清空照片数据
    if(this->photoList->count()>0)
    {
        this->photoList->clear();
        qDeleteAll(this->photo_List);
        this->photo_List.clear();
    }
    //获取新的照片数据
    this->photo_List=this->photoModel->getPhotoInfo();
    for(int i=0;i<this->photo_List.size();i++)
    {
       this->photoListItem=new QListWidgetItem(this->photoList);
       this->photoListItem->setIcon(QIcon(this->photo_List[i]->getPhotoPath()));
       this->photoListItem->setData(Qt::UserRole,QVariant::fromValue(this->photo_List[i]));     //每个图片设置了一个照片信息
    }
}



void VideoReplayWin::pageChange(QListWidgetItem *item)
{
    this->channelIndex=item->data(Qt::UserRole).toInt();
    this->rightLayout->setCurrentIndex(this->channelIndex);
}




//查询
void VideoReplayWin::check()
{
    //日历显示，并且选择完之后要将视频列表的信息进行修改
    this->calenderWidget->show();
}



//这下面这两个播放的函数还得斟酌，感觉不严谨
void VideoReplayWin::startVideo(QListWidgetItem *item)
{
    //测试点击的会不会打印出东西
//    qDebug()<<"photopath="<<item->data(Qt::UserRole).value<VideoMsg*>()->getPhotoPath();
//    qDebug()<<"videopath="<<item->data(Qt::UserRole).value<VideoMsg*>()->getVideoPath();

    //窗口没有显示的话就显示它
    if(!this->videoWin->isVisible())
    {
        this->videoWin->show();
    }
    if(this->checkOrnot==0)                                                 //未查询
    {
        if(this->videoWin->getDecodeThread()==nullptr)                      //没有线程就新创建---关闭窗口后的情况
        {
            this->videoWin->setDecodeThread(new DecodeVideo());
            connect(this->videoWin->getDecodeThread(),&DecodeVideo::sendImage,this->videoWin,&VideoWidget::receiveImage);
            this->number=item->data(Qt::UserRole+1).toInt();
            this->videoWin->getDecodeThread()->initDecode(this->videoMsgList[number]->getVideoPath(),0);
            this->videoWin->getDecodeThread()->start();
            this->videoWin->getDecodeThread()->threadResume();
            qDebug()<<"4444";
        }
        else if(this->videoWin->getDecodeThread()!=nullptr && this->videoWin->getDecodeThread()->getIsRun()==false){ //有线程，但是还没打开过视频--刚开始
            this->number=item->data(Qt::UserRole+1).toInt();
            this->videoWin->getDecodeThread()->initDecode(this->videoMsgList[number]->getVideoPath(),0);
            this->videoWin->getDecodeThread()->threadResume();
            qDebug()<<"1111";
        }
        else if(this->videoWin->getDecodeThread()!=nullptr && this->videoWin->getDecodeThread()->getIsRun()==true){ //在运行
            this->videoWin->getDecodeThread()->threadPause();
            this->videoWin->getDecodeThread()->close();                 //释放资源
            this->videoWin->getDecodeThread()->setRate(1);
            this->videoWin->getRateCombox()->setCurrentText("1.0");
            this->videoWin->getDecodeThread()->setIndex(1);             //恢复第一帧    
            this->number=item->data(Qt::UserRole+1).toInt();
            this->videoWin->getDecodeThread()->initDecode(this->videoMsgList[number]->getVideoPath(),0);
            this->videoWin->getDecodeThread()->threadResume();
            qDebug()<<"2222";
        }
    }
    else if (this->checkOrnot==1) {
        this->videoWin->setPauseOrResume(1);
        if(this->videoWin->getDecodeThread()==nullptr)                      //没有线程就新创建---关闭窗口后的情况
        {
            this->videoWin->setDecodeThread(new DecodeVideo());
            this->videoWin->init_connect();
            this->number_check=item->data(Qt::UserRole+1).toInt();
            this->videoWin->getDecodeThread()->initDecode(this->videoMsgList_check[number_check]->getVideoPath(),0);
            this->videoWin->getDecodeThread()->start();
            this->videoWin->getDecodeThread()->threadResume();
            qDebug()<<"4444";
        }
        else if(this->videoWin->getDecodeThread()!=nullptr && this->videoWin->getDecodeThread()->getIsRun()==false){ //有线程，但是还没打开过视频--刚开始
            this->number_check=item->data(Qt::UserRole+1).toInt();
            this->videoWin->getDecodeThread()->initDecode(this->videoMsgList_check[number_check]->getVideoPath(),0);
            this->videoWin->getDecodeThread()->threadResume();
            qDebug()<<"1111";
        }
        else if(this->videoWin->getDecodeThread()!=nullptr && this->videoWin->getDecodeThread()->getIsRun()==true){ //在运行
            this->videoWin->getDecodeThread()->threadPause();
            this->videoWin->getDecodeThread()->close();                 //释放资源
            this->videoWin->getDecodeThread()->setIndex(1);             //恢复第一帧
            this->videoWin->getRateCombox()->setCurrentText("1.0");
            this->videoWin->getDecodeThread()->setRate(1);
            this->number_check=item->data(Qt::UserRole+1).toInt();
            this->videoWin->getDecodeThread()->initDecode(this->videoMsgList_check[number_check]->getVideoPath(),0);
            this->videoWin->getDecodeThread()->threadResume();
            qDebug()<<"2222";
        }
    }
}

//播放完视频后自动切换
void VideoReplayWin::nextVideo()
{
    //线程暂停，然后释放资源，重新获取视频路径，解码初始化函数，线程继续
    if(this->checkOrnot==0)
    {
        this->number++;
        if(this->number>=this->videoMsgList.size())
        {
            this->number=0;
        }
        this->videoWin->getDecodeThread()->threadPause();
        this->videoWin->getDecodeThread()->close();                 //释放资源
        this->videoWin->getDecodeThread()->setIndex(1);             //恢复第一帧
        this->videoWin->getDecodeThread()->setRate(1);              //恢复一倍速
        this->videoWin->getRateCombox()->setCurrentText("1.0");
        this->videoWin->getDecodeThread()->initDecode(this->videoMsgList[number]->getVideoPath(),0);
        this->videoWin->getDecodeThread()->threadResume();
    }
    else if (this->checkOrnot==1) {
        this->videoWin->setPauseOrResume(1);
        this->number_check++;
        if(this->number_check>=this->videoMsgList_check.size())
        {
            this->number_check=0;
        }
        this->videoWin->getDecodeThread()->threadPause();
        this->videoWin->getDecodeThread()->close();                 //释放资源
        this->videoWin->getDecodeThread()->setIndex(1);             //恢复第一帧
        this->videoWin->getDecodeThread()->setRate(1);              //恢复一倍速
        this->videoWin->getRateCombox()->setCurrentText("1.0");
        this->videoWin->getDecodeThread()->initDecode(this->videoMsgList_check[number_check]->getVideoPath(),0);
        this->videoWin->getDecodeThread()->threadResume();
    }
}

void VideoReplayWin::showPhotoInfo(QListWidgetItem *item)
{
    this->photoInfoListItem_photoname->setText("图片名称:"+item->data(Qt::UserRole).value<Tbl_photo*>()->getPhotoname());
    this->photoInfoListItem_photosize->setText("图片大小:"+item->data(Qt::UserRole).value<Tbl_photo*>()->getPhotosize()+"KB");
    this->photoInfoListItem_photodimension->setText("图片尺寸:"+item->data(Qt::UserRole).value<Tbl_photo*>()->getPhotoDimension());
}

void VideoReplayWin::photoPageChange(QListWidgetItem *item)
{
    this->pagecount=1;
    this->singlePhoto->setPixmap(QPixmap(item->data(Qt::UserRole).value<Tbl_photo*>()->getPhotoPath()).scaledToWidth(750,Qt::SmoothTransformation));
    this->stackPhoto_leftLayout->setCurrentIndex(this->pagecount);            //变成单个照片界面
}

void VideoReplayWin::calanderCheck(QString datetime)
{
    if(this->channelIndex==0)                               //视频回放界面点的
    {
        if(this->videoListWidegt_check->count()>0)
        {
            this->videoListWidegt_check->clear();           //清除列表界面的所有项目并且释放内存
            qDeleteAll(this->videoMsgList_check);           //清除临时存放查询结果的QList里面的信息
            this->videoMsgList_check.clear();               //QList容器数量置空
        }
        this->videoMsgList_check=this->videoMsgModel->getVideoMsgInfoByTime(datetime);
        QString photopath,videopath;
        for(int i=0;i<this->videoMsgList_check.size();i++)
        {
            videopath=this->videoMsgList_check[i]->getVideoPath().split("/").last();
            photopath=this->videoMsgList_check[i]->getPhotoPath();
            this->videoListWidget_checkItem=new QListWidgetItem(QIcon(photopath),videopath,this->videoListWidegt_check);
            this->videoListWidget_checkItem->setData(Qt::UserRole,QVariant::fromValue(this->videoMsgList_check[i]));
            this->videoListWidget_checkItem->setData(Qt::UserRole+1,i);
        }
        this->checkOrnot=1;
        this->stackWinVideo_right_downLayout->setCurrentIndex(this->checkOrnot);           //进入查询列表项
    }
    else if (this->channelIndex==1) {                       //照片列表里面点的
        if(this->photoListWidget_check->count()>0)
        {
            this->photoListWidget_check->clear();
            qDeleteAll(this->photo_List_check);
            this->photo_List_check.clear();
        }
        this->photo_List_check=this->photoModel->getPhotoInfoByTime(datetime);
        for(int i=0;i<this->photo_List_check.size();i++)
        {
           this->photoListWidget_checkItem=new QListWidgetItem(this->photoListWidget_check);
           this->photoListWidget_checkItem->setIcon(QIcon(this->photo_List_check[i]->getPhotoPath()));
           this->photoListWidget_checkItem->setData(Qt::UserRole,QVariant::fromValue(this->photo_List_check[i]));     //每个图片设置了一个照片信息
        }
        this->pagecount=2;
        this->stackPhoto_leftLayout->setCurrentIndex(this->pagecount);
    }
}


void VideoReplayWin::Sleep(int msec)
{
    QTime dieTime = QTime::currentTime().addMSecs(msec);
    while( QTime::currentTime()<dieTime)
    QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
}



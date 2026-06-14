#include "monitorwidget.h"

MonitorWidget::MonitorWidget(QWidget *parent):QWidget(parent)
{
    this->decodeThread=new DecodeVideo();
    this->encodeThread=new EncodeVideo();

    this->con=ModelControl::getInstance();
    this->photomodel=this->con->createModel("tbl_photo");
    this->settingModel=this->con->createModel("tbl_setting");

    //设置表不空，而且当前识别出来的摄像头和数据库的一样，直接从这里设置进去
    if(this->settingModel->getTbl_settingInfo()!=nullptr)
    {
        QList<QCameraInfo> camera=QCameraInfo::availableCameras();
        QString cameraInfo=camera[0].description();
        if(cameraInfo==this->settingModel->getTbl_settingInfo()->getCameraSetting())
        {
            this->decodeThread->initDecode("video="+this->settingModel->getTbl_settingInfo()->getCameraSetting(),1);
            qDebug()<<this->settingModel->getTbl_settingInfo()->getCameraSetting();
            this->encodeThread->initEncode(this->decodeThread->getWidth(),this->decodeThread->getHeight(),this->settingModel->getTbl_settingInfo()->getVideoPath()+"/"+QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss")+".H264");
            this->decodeThread->start();
            this->encodeThread->start();
        }
        else {
            this->decodeThread->setNeedUpdate(true);
        }
    }
    this->oneorFour=1;
    this->init_control();
    this->init_connect();

}

void MonitorWidget::init_control()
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
        QList<QCameraInfo> camera=QCameraInfo::availableCameras();
        this->leftW_listWidget_item=new QListWidgetItem("设备列表",leftW_listWidget);
        this->leftW_listWidget_item->setFlags(this->leftW_listWidget_item->flags()&~Qt::ItemIsSelectable);
        for(int i=0;i<camera.size();i++)
        {
            this->leftW_listWidget_item=new QListWidgetItem(camera[i].description(),leftW_listWidget);
        }
        this->leftW_listWidget->setStyleSheet("QListWidget{background-color:dimgray;border:1px solid dimgray;padding:10 15px}"
                                              "QListWidget::item{color:white;margin:10px;height:30px}"
                                              "QListWidget::item:selected{background-color: dimgray;color: darkturquoise;}"
                                              "QListWidget::item:hover{background-color: dimgray;color: darkorange;}");
        this->leftW_listWidget->setFont(font);
        this->leftLayout->addWidget(this->leftW_listWidget);
        this->leftLayout->setMargin(0);
        this->leftW->setLayout(this->leftLayout);
    //------------右边----------------
    this->rightW=new QWidget();
    this->rightLayout=new QVBoxLayout();
        //一个被设置了堆栈布局的窗口(这个窗口里面假如两个窗口，一个是网格布局，一个是普通的)，下面一个窗口
        //------------右上角------------------
        this->rightTopWin=new QWidget();
        this->rightTopLayout=new QStackedLayout();
            //4个窗口，一个播放摄像头的内容，另外3个放3个标签放数字1--用于测试
            //四宫格窗口
            this->rightTopWin_grid=new QWidget();
            this->rightTopItemLayout=new QGridLayout();
            QString labelSheet="border:1px solid dimgray";
            this->video_channel1=new QLabel(this);
            this->video_channel1->setStyleSheet(labelSheet);
            this->video_channel1->setAlignment(Qt::AlignCenter);
            this->video_channel2=new QLabel("视频通道2",this);
            this->video_channel2->setStyleSheet(labelSheet);
            this->video_channel3=new QLabel("视频通道3",this);
            this->video_channel3->setStyleSheet(labelSheet);
            this->video_channel4=new QLabel("视频通道4",this);
            this->video_channel4->setStyleSheet(labelSheet);
            this->rightTopItemLayout->addWidget(this->video_channel1,0,0);
            this->rightTopItemLayout->addWidget(this->video_channel2,0,1);
            this->rightTopItemLayout->addWidget(this->video_channel3,1,0);
            this->rightTopItemLayout->addWidget(this->video_channel4,1,1);
            this->rightTopWin_grid->setLayout(this->rightTopItemLayout);
            //普通放大窗口----单通道
            this->rightTopWin_single=new QWidget();
            this->layout=new QHBoxLayout();
                this->onechannel=new QLabel(this);
                this->onechannel->setAlignment(Qt::AlignCenter);                        //图片居中
                this->layout->addWidget(this->onechannel);
                this->rightTopWin_single->setLayout(this->layout);
        this->rightTopLayout->addWidget(this->rightTopWin_grid);
        this->rightTopLayout->addWidget(this->rightTopWin_single);
        this->rightTopWin->setLayout(this->rightTopLayout);
        //------------右下角------------------
        this->rightDownWin=new QWidget();
        this->rightDownLayout=new QHBoxLayout();
            QString styleSheet="border:1px solid white;background-color:none";
            this->singleChannelBtn=new QPushButton(QIcon(":/images/onechal.png"),"");
            this->singleChannelBtn->setStyleSheet(styleSheet);
            this->singleChannelBtn->setIconSize(QSize(50,50));
            this->fourChannelBtn=new QPushButton(QIcon(":/images/fourchal.png"),"");
            this->fourChannelBtn->setStyleSheet(styleSheet);
            this->fourChannelBtn->setIconSize(QSize(50,50));
            this->photoBtn=new QPushButton("拍照",this);
            this->photoBtn->setStyleSheet("border:1px solid white;background-color:none;font-size:16px");
            this->rightDownLayout->addWidget(this->singleChannelBtn);
            this->rightDownLayout->addWidget(this->fourChannelBtn);
            this->rightDownLayout->addWidget(this->photoBtn);
            // 设置布局的对齐方式为左对齐
            this->rightDownLayout->setAlignment(Qt::AlignLeft);
            // 添加伸缩项，使按钮保持靠左
            this->rightDownLayout->addStretch();
            this->rightDownWin->setLayout(rightDownLayout);
        this->rightLayout->addWidget(this->rightTopWin,7);
        this->rightLayout->addWidget(this->rightDownWin,1);
        this->rightW->setLayout(this->rightLayout);
    this->totalLayout->addWidget(this->leftW,1);
    this->totalLayout->addWidget(this->rightW,7);
    this->totalLayout->setSpacing(0);
    this->totalLayout->setMargin(0);
    this->setLayout(this->totalLayout);
}

void MonitorWidget::init_connect()
{
    connect(this->decodeThread,&DecodeVideo::sendImage,this,&MonitorWidget::receiveImage);
    //解码线程发给编码线程一帧数据
    connect(this->decodeThread,&DecodeVideo::sendYUV,this->encodeThread,&EncodeVideo::receiveYUV);
    //解码线程发送一个逻辑结束信号，编码线程关闭文件，写尾帧
    //connect(this->decodeThread,&DecodeVideo::sendClose,this->encodeThread,&EncodeVideo::closeFile);

    connect(this->singleChannelBtn,&QPushButton::clicked,this,&MonitorWidget::four_to_one);
    connect(this->fourChannelBtn,&QPushButton::clicked,this,&MonitorWidget::one_to_four);

    connect(this->encodeThread,&EncodeVideo::videoEnd,this,&MonitorWidget::photoFirst);
}

DecodeVideo *MonitorWidget::getDecodeThread() const
{
    return decodeThread;
}

void MonitorWidget::setDecodeThread(DecodeVideo *value)
{
    decodeThread = value;
}

QPushButton *MonitorWidget::getPhotoBtn() const
{
    return photoBtn;
}

void MonitorWidget::setPhotoBtn(QPushButton *value)
{
    photoBtn = value;
}

int MonitorWidget::getOneorFour() const
{
    return oneorFour;
}

void MonitorWidget::setOneorFour(int value)
{
    oneorFour = value;
}

EncodeVideo *MonitorWidget::getEncodeThread() const
{
    return encodeThread;
}

void MonitorWidget::setEncodeThread(EncodeVideo *value)
{
    encodeThread = value;
}

BaseModel *MonitorWidget::getSettingModel() const
{
    return settingModel;
}

void MonitorWidget::setSettingModel(BaseModel *value)
{
    settingModel = value;
}

void MonitorWidget::receiveImage(QImage image,int index)
{
    this->image=image;
    //窗口刷新，自动触发窗口重绘事件
    update();
}

void MonitorWidget::one_to_four()
{
    this->rightTopLayout->setCurrentIndex(0);           //四通道
    this->oneorFour=1;
}

void MonitorWidget::four_to_one()
{
    this->rightTopLayout->setCurrentIndex(1);           //单通道
    this->oneorFour=0;
}


//这个图片路径的前缀就是数据库里面的路径
void MonitorWidget::photo(int userid,QString photoPath)
{
    if (this->image.isNull())
    {
        QMessageBox::warning(this, "错误", "没有可用的图像数据！");
        return;
    }
    //照片id,userid,照片名字，照片尺寸，照片分辨率，照片路径，照片类型
    //照片类型
    int photoType=1;                  //代表截图
    //图片id自增
    //userId
    //照片名字
    QString fileName = QDateTime::currentDateTime().toString("yyyyMMddhhmmss")+".jpg";
    //图片路径
    QString savePath =photoPath+"/"+fileName;
    bool success=this->image.save(savePath,"JPEG");
    if(success)
    {
        //图片大小KB
        QFileInfo fileInfo(savePath);
        double fileSizeKB = fileInfo.size()/1024.0;
        QString str = QString::number(fileSizeKB);
        //图片尺寸分辨率
        int width = this->image.width();
        int height = this->image.height();
        QMessageBox::information(this, "拍照成功",QString("照片已保存！\n""路径：%1\n""大小：%2 KB\n""分辨率：%3x%4").arg(savePath).arg(str).arg(width).arg(height));
        //插入数据库
        this->photomodel->addPhotoInfo(userid,fileName,str,QString("%1x%2").arg(width).arg(height),savePath,photoType);
    }
    else
    {
        QMessageBox::warning(this, "拍照失败", "保存照片时出错！");
    }
}

void MonitorWidget::firstPhoto(int userid, QString photoPath)
{
//    //把照片先存入队列，然后那边编码结束了我再发送信号过来，出队列然后保存图片
//    if (this->image.isNull())
//    {
//        QMessageBox::warning(this, "错误", "没有可用的图像数据！");
//        return;
//    }
//    //照片id,userid,照片名字，照片尺寸，照片分辨率，照片路径，照片类型
//    //照片类型
//    int photoType=0;                  //代表首帧
//    //图片id自增
//    //userId
//    //照片名字
//    QString fileName = QDateTime::currentDateTime().toString("yyyyMMddhhmmss")+"first"+".jpg";
//    //图片路径
//    QString savePath =photoPath+"/"+fileName;
//    bool success=this->image.save(savePath,"JPEG");
//    if(success)
//    {
//        //图片大小KB
//        QFileInfo fileInfo(savePath);
//        double fileSizeKB = fileInfo.size()/1024.0;
//        QString str = QString::number(fileSizeKB);
//        //图片尺寸分辨率
//        int width = this->image.width();
//        int height = this->image.height();
//        qDebug()<<"首帧保存成功";
//        //插入数据库
//        this->photomodel->addPhotoInfo(userid,fileName,str,QString("%1x%2").arg(width).arg(height),savePath,photoType);
//    }
//    else
//    {
//        QMessageBox::warning(this, "拍照失败", "保存照片时出错！");
//    }
    FirstFrameInfo *firstFrame=new FirstFrameInfo();;
    firstFrame->setImage(this->image);
    firstFrame->setUserid(userid);
    firstFrame->setPhotoPath(photoPath);
    this->firstFrameQueue.enqueue(firstFrame);              //入队
}

void MonitorWidget::photoFirst()
{
    if (this->firstFrameQueue.isEmpty()) {
        qDebug() << "队列为空，无法保存首帧！";
        return;
    }
    FirstFrameInfo *firstFrame = this->firstFrameQueue.dequeue();
    if (firstFrame->getImage().isNull())
    {
        QMessageBox::warning(this, "错误", "没有可用的图像数据！");
        return;
    }
    //照片id,userid,照片名字，照片尺寸，照片分辨率，照片路径，照片类型
    //照片类型
    int photoType=0;                  //代表首帧
    //图片id自增
    //userId
    //照片名字
    QString fileName = QDateTime::currentDateTime().toString("yyyyMMddhhmmss")+"first"+".jpg";
    //图片路径
    QString savePath =firstFrame->getPhotoPath()+"/"+fileName;
    bool success=this->image.save(savePath,"JPEG");
    if(success)
    {
        //图片大小KB
        QFileInfo fileInfo(savePath);
        double fileSizeKB = fileInfo.size()/1024.0;
        QString str = QString::number(fileSizeKB);
        //图片尺寸分辨率
        int width = this->image.width();
        int height = this->image.height();
        qDebug()<<"首帧保存成功";
        //插入数据库
        this->photomodel->addPhotoInfo(firstFrame->getUserid(),fileName,str,QString("%1x%2").arg(width).arg(height),savePath,photoType);
    }
    else
    {
        QMessageBox::warning(this, "拍照失败", "保存照片时出错！");
    }
}



void MonitorWidget::paintEvent(QPaintEvent *event)
{
    if(!this->image.isNull())
    {
        this->video_channel1->setPixmap(QPixmap::fromImage(this->image).scaledToWidth(500, Qt::SmoothTransformation));
        QPixmap singlePixmap = QPixmap::fromImage(this->image).scaled(
        this->onechannel->size(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
    );
    this->onechannel->setPixmap(singlePixmap);
    }
}




/*  摄像头测试
    QList<QCameraInfo> camera=QCameraInfo::availableCameras();
    qDebug()<<QString("总共拥有%1个摄像头").arg(camera.size());
    for(int i=0;i<camera.size();i++)
    {
        qDebug()<<QString("第%1个摄像头名称:%2").arg(i+1).arg(camera[i].description());
    }
    QString str="video="+camera[0].description();       //这个video=Ysd-Anzija才是ffmpeg用的
    qDebug()<<str;
*/

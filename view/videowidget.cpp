#include "videowidget.h"

VideoWidget::VideoWidget(QWidget *parent):QWidget (parent)
{
    this->decodeThread=new DecodeVideo();
    this->decodeThread->start();
    this->transformThread=new TransformVideo();
    this->transformThread->start();
    this->num=1;
    this->con=ModelControl::getInstance();
    this->photoModel=this->con->createModel("tbl_photo");
    this->settingModel=this->con->createModel("tbl_setting");
    this->init_control();
    this->init_connect();
    this->pauseOrResume=1;              //播放
}


void VideoWidget::init_connect()
{
    connect(this->decodeThread,&DecodeVideo::sendImage,this,&VideoWidget::receiveImage);
    connect(this->startorStopBtn,&QPushButton::clicked,this,&VideoWidget::startOrStop);
    connect(this->rateCombox,&QComboBox::currentTextChanged,this,&VideoWidget::changeSpeed);
    connect(this->exportBtn,&QPushButton::clicked,this,&VideoWidget::exportFile);
    connect(this->photoBtn,&QPushButton::clicked,this,&VideoWidget::takePhoto);
}


void VideoWidget::init_control()
{
    this->resize(800,600);
    this->setWindowTitle("视频播放界面");
    this->setWindowIcon(QIcon(":/images/mainicon.png"));
    this->totalLayout=new QVBoxLayout();
    this->topW=new QWidget();
        this->topLayout=new QHBoxLayout();
        this->logo=new QLabel(this);
        this->logo->setPixmap(QPixmap(":/images/mainicon.png").scaledToHeight(50,Qt::SmoothTransformation));
        this->title=new QLabel("安防监控系统",this);
        this->title->setStyleSheet("font-size:16px");
        this->topLayout->addWidget(this->logo,1);
        this->topLayout->addWidget(this->title,4);
        this->topLayout->setAlignment(Qt::AlignLeft);
        this->topLayout->setSpacing(0);
        this->topLayout->setMargin(0);
        this->topW->setLayout(this->topLayout);
    this->midW=new QWidget();
        this->midLayout=new QVBoxLayout();
        this->label=new QLabel(this);
        this->label->setStyleSheet("border:1px solid black");
        this->label->setAlignment(Qt::AlignCenter);
        this->slider=new QSlider();
        this->slider->setMinimum(1);
        this->slider->setMaximum(4320);
        this->slider->setOrientation(Qt::Horizontal);           //水平滚动条
        this->midLayout->addWidget(this->label,5);
        this->midLayout->addWidget(this->slider,1);
        this->midW->setLayout(this->midLayout);
    this->downW=new QWidget();
        this->downLayout=new QHBoxLayout();
        this->startorStopBtn=new QPushButton("开始/暂停",this);
        this->downLayout->addWidget(this->startorStopBtn);
        //中间插入弹性空间，将右侧按钮推到最右
        this->rate=new QLabel("倍速",this);
        this->downLayout->addStretch();
        this->rateCombox=new QComboBox(this);
        QStringList rate;
        rate<<"0.5"<<"1.0"<<"2.0";
        this->rateCombox->addItems(rate);
        this->rateCombox->setCurrentText("1.0");
        this->exportBtn=new QPushButton("导出",this);
        this->typeCombox=new QComboBox(this);
        QStringList type;
        type<<"MP4"<<"FLV"<<"WMV";
        this->typeCombox->addItems(type);
        this->photoBtn=new QPushButton("截屏",this);
        this->downLayout->addWidget(this->rate);
        this->downLayout->addWidget(this->rateCombox);
        this->downLayout->addWidget(this->exportBtn);
        this->downLayout->addWidget(this->typeCombox);
        this->downLayout->addWidget(this->photoBtn);
        this->downW->setLayout(this->downLayout);
    this->totalLayout->addWidget(this->topW,1);
    this->totalLayout->addWidget(this->midW,5);
    this->totalLayout->addWidget(this->downW,1);
    this->setLayout(this->totalLayout);
}

DecodeVideo *VideoWidget::getDecodeThread() const
{
    return decodeThread;
}

void VideoWidget::setDecodeThread(DecodeVideo *value)
{
    decodeThread = value;
}

QComboBox *VideoWidget::getRateCombox() const
{
    return rateCombox;
}

void VideoWidget::setRateCombox(QComboBox *value)
{
    rateCombox = value;
}

int VideoWidget::getPauseOrResume() const
{
    return pauseOrResume;
}

void VideoWidget::setPauseOrResume(int value)
{
    pauseOrResume = value;
}


void VideoWidget::receiveImage(QImage image, int index)
{
    //画面重绘，并且滚动条要进行变化
    this->image=image;
    this->num=index;
    update();
}

//开始或者暂停
void VideoWidget::startOrStop()
{
    if(this->pauseOrResume==1)
    {
        this->pauseOrResume=0;
        this->decodeThread->threadPause();
    }
    else if(this->pauseOrResume==0)
    {
        this->pauseOrResume=1;
        this->decodeThread->threadResume();
    }
}

void VideoWidget::changeSpeed(QString text)
{
    this->decodeThread->threadPause();
    this->decodeThread->setRate(text.toDouble());
    this->decodeThread->threadResume();
}

void VideoWidget::exportFile()
{
    this->transformThread->setFilePath(this->decodeThread->getFilePath());
    qDebug()<<"this->decodeThread->getFilePath()"<<this->decodeThread->getFilePath();
    //弹出对话框根据选择的路径和填的文件名给到setfilename，然后线程开始，然后暂停
    QString allowedSuffix = this->typeCombox->currentText().toLower();
    // 允许的后缀列表
    const QStringList allowedSuffixes = {"mp4", "flv", "wmv"};
    // 确保后缀有效，否则默认使用mp4
    if (!allowedSuffixes.contains(allowedSuffix))
    {
        allowedSuffix = "mp4";
    }
    // 生成文件名过滤器
    QString filter = QString("Video Files (*.%1)").arg(allowedSuffix);
    // 创建并配置对话框
    QFileDialog dialog;
    dialog.setFileMode(QFileDialog::AnyFile);
    dialog.setNameFilter(filter);
    dialog.setDefaultSuffix(allowedSuffix);  // 自动补全后缀
    if (dialog.exec())
    {
        QString selectedFile = dialog.selectedFiles().first();
        QFileInfo fileInfo(selectedFile);
        // 提取后缀并检查合法性
        QString fileSuffix = fileInfo.suffix().toLower();
        if (!allowedSuffixes.contains(fileSuffix))
        {
            //非法后缀：重命名文件
            QString baseName = fileInfo.completeBaseName();
            selectedFile = baseName + "." + allowedSuffix;
        }
        // 此时selectedFile已确保合法，执行保存操作
        qDebug() << "保存路径：" << selectedFile;
        this->transformThread->setFileName(selectedFile);
        this->transformThread->openH246File();
        this->transformThread->threadResume();
    }
}

void VideoWidget::takePhoto()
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
    QString savePath =this->settingModel->getTbl_settingInfo()->getPhotoPath()+"/"+fileName;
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
        this->photoModel->addPhotoInfo(this->userid,fileName,str,QString("%1x%2").arg(width).arg(height),savePath,photoType);
    }
    else
    {
        QMessageBox::warning(this, "拍照失败", "保存照片时出错！");
    }
}

void VideoWidget::setUserId(int userid)
{
    this->userid=userid;
}


void VideoWidget::paintEvent(QPaintEvent *event)
{
    if(!this->image.isNull())
    {
        this->label->setPixmap(QPixmap::fromImage(this->image).scaledToWidth(600, Qt::SmoothTransformation));
        this->slider->setValue(this->num);
    }
}

void VideoWidget::closeEvent(QCloseEvent *event)
{
    //线程暂停,释放资源
    this->decodeThread->threadStop();
    this->decodeThread->wait();
    this->decodeThread->close();
    this->rateCombox->setCurrentIndex(1);           //倍速恢复到1
    delete this->decodeThread;
    this->decodeThread=nullptr;
    event->accept();  // 确保事件被处理
    qDebug()<<"3333";
}

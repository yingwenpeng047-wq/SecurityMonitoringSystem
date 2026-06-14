#include "settingwidget.h"

Settingwidget::Settingwidget(QWidget *parent) : QWidget(parent)
{
    this->init_control();
    this->init_connect();
    this->con=ModelControl::getInstance();
    this->model=this->con->createModel("tbl_setting");
    this->flag=false;
    this->needInit=false;
    this->needUpdate=false;
    this->differentCamera=false;
}

void Settingwidget::init_control()
{
    //窗口自身设置
    this->setWindowIcon(QIcon(":/images/setting.png"));     //图标
    this->setGeometry(600,300,700,800);                     //位置
    this->setFixedSize(700,500);                            //大小
    this->setWindowTitle("设置界面");                        //标题
    this->setStyleSheet("background-color:#DDDDDD");        //背景颜色

    //控件设置
    //标题label
    this->title=new QLabel("设置界面",this);
    this->title->setGeometry(300,30,30*4,40);
    this->title->setStyleSheet("color:black;font-size:30px;");

    //视频存储位置label
    this->videoPath=new QLabel("视频存储位置",this);
    this->videoPath->setGeometry(200-20,120,18*6,40);
    this->videoPath->setStyleSheet("color:black;font-size:18px;");

    //图片存储位置label
    this->photoPath=new QLabel("图片存储位置",this);
    this->photoPath->setGeometry(200-20,200,18*6,40);
    this->photoPath->setStyleSheet("color:black;font-size:18px;");

    //采集时间label
    this->videoTime=new QLabel("采集时间",this);
    this->videoTime->setGeometry(200-20,280,18*6,40);
    this->videoTime->setStyleSheet("color:black;font-size:18px;");

    //摄像头配置label
    this->cameraInfo=new QLabel("摄像头配置",this);
    this->cameraInfo->setGeometry(200-20,360,18*6,40);
    this->cameraInfo->setStyleSheet("color:black;font-size:18px;");

    //视频存储位置edit
    this->videoPathEdit=new QLineEdit(this);
    this->videoPathEdit->setGeometry(200+18*6+10-20,120,200,40);
    this->videoPathEdit->setStyleSheet("border:2px solid #AAAAAA;background-color: white;font-size:18px");
    this->videoPathEdit->setEnabled(false);                             //无法输入

    //图片存储位置edit
    this->photoPathEdit=new QLineEdit(this);
    this->photoPathEdit->setGeometry(200+18*6+10-20,200,200,40);
    this->photoPathEdit->setStyleSheet("border:2px solid #AAAAAA;background-color: white;font-size:18px");
    this->photoPathEdit->setEnabled(false);                             //无法输入

    //采集时间下拉框
    this->videoTimeCombox=new QComboBox(this);
    this->videoTimeCombox->setGeometry(200+18*6+10-20,280,200,40);
    QStringList videoTime;
    videoTime<<"3分钟";
    this->videoTimeCombox->addItems(videoTime);
    this->videoTimeCombox->setStyleSheet("QComboBox{font-size:18px;border:2px solid #AAAAAA;}""QComboBox::drop-down { border:none;}");

    //摄像头配置下拉框
    this->cameraInfoCombox=new QComboBox(this);
    this->cameraInfoCombox->setGeometry(200+18*6+10-20,360,200,40);
    QList<QCameraInfo> camera=QCameraInfo::availableCameras();          //获取所有的摄像头--知道第0个是我用的
    QString str=camera[0].description();                                //获取到第0个摄像头的名称
    QStringList cameraInfo;
    cameraInfo<<str;
    this->cameraInfoCombox->addItems(cameraInfo);
    this->cameraInfoCombox->setStyleSheet("QComboBox{font-size:18px;border:2px solid #AAAAAA;}" "QComboBox::drop-down { border:none;}");
    //视频存储位置按钮
    this->videoPathBtn=new QPushButton("...",this);
    this->videoPathBtn->setGeometry(200+18*6+10+200+10-20,120,30,40);
    this->videoPathBtn->setStyleSheet("border:2px solid #AAAAAA;font-size:16px;color:#AAAAAA");
    //图片存储位置按钮
    this->photoPathBtn=new QPushButton("...",this);
    this->photoPathBtn->setGeometry(200+18*6+10+200+10-20,200,30,40);
    this->photoPathBtn->setStyleSheet("border:2px solid #AAAAAA;font-size:16px;color:#AAAAAA");

    //确定按钮
    this->enterBtn=new QPushButton("确定",this);
    this->enterBtn->setGeometry(250,420,60,40);
    this->enterBtn->setStyleSheet("border:2px solid #AAAAAA;font-size:18px;");
    //取消按钮
    this->cancelBtn=new QPushButton("取消",this);
    this->cancelBtn->setGeometry(440,420,60,40);
    this->cancelBtn->setStyleSheet("border:2px solid #AAAAAA;font-size:18px;");
}

void Settingwidget::init_connect()
{
    connect(this->videoPathBtn,&QPushButton::clicked,this,&Settingwidget::selectVideoPath);
    connect(this->photoPathBtn,&QPushButton::clicked,this,&Settingwidget::selectPhotoPath);
    connect(this->enterBtn,&QPushButton::clicked,this,&Settingwidget::sureSetting);
}

bool Settingwidget::getFlag() const
{
    return flag;
}

void Settingwidget::setFlag(bool value)
{
    flag = value;
}

QLineEdit *Settingwidget::getVideoPathEdit() const
{
    return videoPathEdit;
}

void Settingwidget::setVideoPathEdit(QLineEdit *value)
{
    videoPathEdit = value;
}

QLineEdit *Settingwidget::getPhotoPathEdit() const
{
    return photoPathEdit;
}

void Settingwidget::setPhotoPathEdit(QLineEdit *value)
{
    photoPathEdit = value;
}

QComboBox *Settingwidget::getVideoTimeCombox() const
{
    return videoTimeCombox;
}

void Settingwidget::setVideoTimeCombox(QComboBox *value)
{
    videoTimeCombox = value;
}

QComboBox *Settingwidget::getCameraInfoCombox() const
{
    return cameraInfoCombox;
}

void Settingwidget::setCameraInfoCombox(QComboBox *value)
{
    cameraInfoCombox = value;
}

bool Settingwidget::getNeedInit() const
{
    return needInit;
}

void Settingwidget::setNeedInit(bool value)
{
    needInit = value;
}

bool Settingwidget::getNeedUpdate() const
{
    return needUpdate;
}

void Settingwidget::setNeedUpdate(bool value)
{
    needUpdate = value;
}

bool Settingwidget::getDifferentCamera() const
{
    return differentCamera;
}

void Settingwidget::setDifferentCamera(bool value)
{
    differentCamera = value;
}


void Settingwidget::selectVideoPath()
{
    QString fileName=QFileDialog::getExistingDirectory(this,tr("选择文件夹"),QDir::currentPath(),QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks); //QFileDialog::ShowDirsOnly只显示目录（过滤掉文件）,QFileDialog::DontResolveSymlinks不解析符号链接
    if(!fileName.isEmpty())
    {
        QString relativeVideoPath= QDir(QDir::currentPath()).relativeFilePath(fileName);
        this->videoPathEdit->setText(relativeVideoPath);
    }
    //QFileInfo fileInfo(fileName);
    //this->videoPathEdit->setText(fileInfo.fileName());
}

void Settingwidget::selectPhotoPath()
{
    QString fileName=QFileDialog::getExistingDirectory(this,tr("选择文件夹"),QDir::currentPath(),QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks); //QFileDialog::ShowDirsOnly只显示目录（过滤掉文件）,QFileDialog::DontResolveSymlinks不解析符号链接
    if(!fileName.isEmpty())
    {
        QString relativePhotoPath= QDir(QDir::currentPath()).relativeFilePath(fileName);
        this->photoPathEdit->setText(relativePhotoPath);
    }
    //    QFileInfo fileInfo(fileName);
    //    this->photoPathEdit->setText(fileInfo.fileName());
}

void Settingwidget::sureSetting()
{
    QString videoPath=this->videoPathEdit->text().trimmed();
    QString photoPath=this->photoPathEdit->text().trimmed();
    QString videoTime=this->videoTimeCombox->currentText();
    //qDebug()<<"this->videoTimeCombox->currentText()="<<this->videoTimeCombox->currentText();
    QString cameraSetting=this->cameraInfoCombox->currentText().trimmed();
    if(videoPath.isEmpty() || photoPath.isEmpty())
    {
        QMessageBox::warning(this,"设置界面","表单不能为空");
        return;
    }
    QMessageBox::StandardButton result=(QMessageBox::information(this,"设置界面","是否确认保存当前设置",QMessageBox::Ok | QMessageBox::Cancel,QMessageBox::Ok));
    if(result==QMessageBox::Ok)
    {
        if(this->flag==false)                    //数据存在就更新
        {
            this->model->updateSettingInfo(videoPath,photoPath,videoTime,cameraSetting);    //数据库更新
            //如果选择的摄像头和之前的不一样，可不可以直接删除两个线程然后重新创建新的
        }
        else if(this->flag==true)               //数据不存在就插入
        {
            this->model->insertSettingInfo(videoPath,photoPath,videoTime,cameraSetting);
            this->flag=false;
            this->needInit=true;
        }
        emit backMainWidget();
    }
    else if (result==QMessageBox::Cancel){
        return;
    }
}



#include "reginwidget.h"


ReginWidget::ReginWidget(QWidget *parent):QWidget(parent)
{
    this->con=ModelControl::getInstance();
    this->model=this->con->createModel("tbl_user");
    this->pwd_visible=false;
    this->ensurepwd_visible=false;
    this->init_control();
    this->init_connect();
}


void ReginWidget::init_connect()
{
    connect(this->ensureBtn,SIGNAL(clicked()),this,SLOT(doRegin()));
    connect(this->cancelBtn,SIGNAL(clicked()),this,SIGNAL(backLogin()));
    connect(this->isvisible_pwd,&QPushButton::clicked,this,&ReginWidget::visiblechange_pwd);
    connect(this->isvisible_ensurepwd,&QPushButton::clicked,this,&ReginWidget::visiblechange_ensurepwd);
}


void ReginWidget::init_control()
{
    //1.创建窗口相关参数    大小、位置、logo、背景图
    this->setWindowIcon(QIcon(":/images/reginicon.png"));      //icon是图标的意思
    this->setFixedSize(700,500);                               //设置窗口大小
    this->setWindowTitle("安防监控系统注册界面");                 //设置窗口标题
    QPalette pallete;                                          //自动根据窗口的大小缩放
    pallete.setBrush(QPalette::Background,QBrush(QPixmap(":/images/reginBg.jpg").scaled(this->size())));
    this->setPalette(pallete);

    //2.创建各个控件，把窗口设置为控件的父窗口
    //账号标签
    this->account=new QLabel("账号:",this);                    //表明label属于这个窗口
    this->account->setGeometry(200,70,100,40);                //设置x,y,w,h
    //0-255 rgb(0,0,0) 黑色 rgb(255,255,255)白色               #000000 #ffffff
    this->account->setStyleSheet("color:white;font-size:18px;");

    //昵称标签
    this->name=new QLabel("昵称:",this);                  //表明label属于这个窗口
    this->name->setGeometry(200,140,100,40);             //设置x,y,w,h
    //0-255 rgb(0,0,0) 黑色 rgb(255,255,255)白色          #000000 #ffffff
    this->name->setStyleSheet("color:white;font-size:18px;");

    //密码标签
    this->pwdLabel=new QLabel("密码:",this);
    this->pwdLabel->setGeometry(200,210,100,40);
    this->pwdLabel->setStyleSheet("color:white;font-size:18px;");//设置颜色的时候可以输入16进制的 #ff4e5f也可以表示颜色，两位表示一种颜色

    //确认密码标签
    this->ensurePwdLabel=new QLabel("确认密码:",this);
    this->ensurePwdLabel->setGeometry(200,280,100,40);
    this->ensurePwdLabel->setStyleSheet("color:white;font-size:18px;");

    //账户编辑框
    this->accountEdit=new QLineEdit("",this);
    QRegExp accountExp("^[A-Za-z0-9]{6,10}$");                                //正则表达式
    QRegExpValidator *accountvalidator=new QRegExpValidator(accountExp,this->accountEdit);
    this->accountEdit->setValidator(accountvalidator);
    this->accountEdit->setEchoMode(QLineEdit::Normal);
    this->accountEdit->setGeometry(300,70,200,50);
    this->accountEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:18px");
    this->accountEdit->setPlaceholderText("6-10位英文数字");

    //昵称编辑框
    this->nameEdit=new QLineEdit("",this);
    QRegExp nameExp("^[A-Za-z0-9\\u4e00-\\u9fa5]{6,10}$");                     //正则表达式
    QRegExpValidator *namevalidator=new QRegExpValidator(nameExp,this->nameEdit);
    this->nameEdit->setValidator(namevalidator);
    this->nameEdit->setEchoMode(QLineEdit::Normal);
    this->nameEdit->setGeometry(300,140,200,50);
    this->nameEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:18px");
    this->nameEdit->setPlaceholderText("6-10位中英文数字");

    //密码编辑框
    this->pwdEdit=new QLineEdit("",this);
    QRegExp pwdExp("^[A-Za-z0-9\\u4e00-\\u9fa5]{6,10}$");                     //正则表达式
    QRegExpValidator *pwdvalidator=new QRegExpValidator(pwdExp,this->pwdEdit);
    this->pwdEdit->setValidator(pwdvalidator);
    this->pwdEdit->setEchoMode(QLineEdit::Password);
    this->pwdEdit->setGeometry(300,210,200,50);
    this->pwdEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:18px");
    this->pwdEdit->setPlaceholderText("6-10位英文数字");

    //确认密码编辑框
    this->ensurePwdEdit=new QLineEdit("",this);
    this->ensurePwdEdit->setValidator(pwdvalidator);
    this->ensurePwdEdit->setEchoMode(QLineEdit::Password);
    this->ensurePwdEdit->setGeometry(300,280,200,50);
    this->ensurePwdEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:18px");
    this->ensurePwdEdit->setPlaceholderText("和密码输入一致");

    //密码的眼睛
    this->isvisible_pwd=new QPushButton(QIcon(":/images/nosee.png"),"",this);
    this->isvisible_pwd->setIconSize(QSize(40,40));
    this->isvisible_pwd->setGeometry(510,210,50,50);
    this->isvisible_pwd->setStyleSheet("border:none");

    //确认密码的眼睛
    this->isvisible_ensurepwd=new QPushButton(QIcon(":/images/nosee.png"),"",this);
    this->isvisible_ensurepwd->setIconSize(QSize(40,40));
    this->isvisible_ensurepwd->setGeometry(510,280,50,50);
    this->isvisible_ensurepwd->setStyleSheet("border:none");

    //确定按钮
    this->ensureBtn=new QPushButton("确定",this);            //同时设置悬浮按下和普通状态setStyleSheet(R"()")
    this->ensureBtn->setStyleSheet("QPushButton{""width:100px;""height:50px;""background:white;""color: black;""border: none;""font-size: 18px;""}"
                                  "QPushButton:hover{""background: lightgray;""color: darkorange;""}"
                                  "QPushButton:pressed{""background: darkgray;""color:white;""}");
    this->ensureBtn->move(225,380);
    //取消按钮
    this->cancelBtn=new QPushButton("取消",this);
    this->cancelBtn->setStyleSheet("QPushButton{""width:100px;""height:50px;""background:white;""color: black;""border: none;""font-size: 18px;""}"
                                  "QPushButton:hover{""background: lightgray;""color: darkorange;""}"
                                  "QPushButton:pressed{""background: darkgray;""color:white;""}");
    this->cancelBtn->move(425,380);
}

void ReginWidget::doRegin()
{
    QString account=this->accountEdit->text().trimmed();
    QString name=this->nameEdit->text().trimmed();
    QString pwd=this->pwdEdit->text().trimmed();
    QString ensurePwd=this->ensurePwdEdit->text();
    //为空判断
    if(account.length()==0 || name.length()==0 || pwd.size()==0 || ensurePwd.size()==0 )
    {
        QMessageBox::warning(this,"注册界面","表单不能为空");
        return;
    }
    //长度判断
    if(account.length()<6 || name.length()<6 || pwd.size()<6)
    {
        QMessageBox::warning(this,"注册界面","账户、昵称、密码最小长度为6");
        return;
    }
    //两次密码输入是否一致
    if(pwd!=ensurePwd)
    {
        QMessageBox::warning(this,"注册界面","两次密码输入不一致");
        return;
    }
    //判断是否已经存在
    Tbl_user * user=this->model->getUserByAccount(account);
    //用户存在
    if(user!=nullptr)
    {
        QMessageBox::warning(this,"注册界面","抱歉，用户名已经存在");
        return;
    }
    //注册成功
    QDateTime currentDateTime =QDateTime::currentDateTime();
    QString timeString = currentDateTime.toString("yyyy-MM-dd hh:mm:ss");       //显示时间
    //加入到数据库的时候要MD5加密
    QString MD5;
    QByteArray str;
    str = QCryptographicHash::hash(pwd.toLatin1(),QCryptographicHash::Md5);
    MD5.append(str.toHex());
    this->model->addUser(account,name,MD5,1,timeString);
    QMessageBox::information(this,"注册界面","注册成功",QMessageBox::Ok);
    this->accountEdit->clear();
    this->nameEdit->clear();
    this->pwdEdit->clear();
    this->ensurePwdEdit->clear();
    this->pwd_visible=false;
    this->ensurepwd_visible=false;
    emit backLogin(account);
    return;
}

void ReginWidget::visiblechange_pwd()
{
    if(this->pwd_visible==false)
    {
        this->isvisible_pwd->setIcon(QIcon(":/images/cansee.png"));
        this->pwdEdit->setEchoMode(QLineEdit::Normal);
        this->pwd_visible=true;
    }
    else {
        this->isvisible_pwd->setIcon(QIcon(":/images/nosee.png"));
        this->pwdEdit->setEchoMode(QLineEdit::Password);
        this->pwd_visible=false;
    }
}

void ReginWidget::visiblechange_ensurepwd()
{
    if(this->ensurepwd_visible==false)
    {
        this->isvisible_ensurepwd->setIcon(QIcon(":/images/cansee.png"));
        this->ensurePwdEdit->setEchoMode(QLineEdit::Normal);
        this->ensurepwd_visible=true;
    }
    else {
        this->isvisible_ensurepwd->setIcon(QIcon(":/images/nosee.png"));
        this->ensurePwdEdit->setEchoMode(QLineEdit::Password);
        this->ensurepwd_visible=false;
    }
}



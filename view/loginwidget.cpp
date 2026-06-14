#include "loginwidget.h"

LoginWidget::LoginWidget(QWidget *parent):QWidget(parent)   //相当于子类有参构造的时候要显示调用父类的构造函数
{
    this->regwin=new ReginWidget();
    this->con=ModelControl::getInstance();
    this->model=this->con->createModel("tbl_user");
    this->init_control();
    this->init_connect();
    this->codeNumber = this->code->getCode();
    this->pwd_visible=false;
}


LoginWidget::~LoginWidget()
{

}


void LoginWidget::init_connect()
{
    connect(this->loginBtn,SIGNAL(clicked()),this,SLOT(doLogin()));
    connect(this->reginBtn,SIGNAL(clicked()),this,SLOT(goRegin()));
    connect(this->regwin,SIGNAL(backLogin()),this,SLOT(backLoginWin()));
    connect(this->isvisible_pwd,&QPushButton::clicked,this,&LoginWidget::visiblechange_pwd);
    //只需要数据类型就行了，不能传入变量，而且信号的参数就是传给槽函数的参数
    connect(this->regwin,SIGNAL(backLogin(QString)),this,SLOT(backLoginWin(QString)));
}


void LoginWidget::init_control()
{
    //1.创建窗口相关参数    大小、位置、logo、背景图
    this->setWindowIcon(QIcon(":/images/loginicon.png"));       //icon是图标的意思
    this->setGeometry(100,200,700,800);
    this->setFixedSize(700,500);                                //设置图片大小
    this->setWindowTitle("安防监控系统登录界面");                  //设置窗口标题
    //2.创建各个控件，把窗口设置为控件的父窗口
    //用户名标签
    this->userLabel=new QLabel("用户名:",this);             //表明label属于这个窗口
    this->userLabel->setGeometry(200,70,100,40);           //设置x,y,w,h
    //0-255 rgb(0,0,0) 黑色 rgb(255,255,255)白色     #000000 #ffffff
    this->userLabel->setStyleSheet("color:white;font-size:18px;");

    //密码标签
    this->pwdLabel=new QLabel("密码:",this);
    this->pwdLabel->setGeometry(200,140,100,40);
    this->pwdLabel->setStyleSheet("color:white;font-size:18px;");//设置颜色的时候可以输入16进制的 #ff4e5f也可以表示颜色，两位表示一种颜色

    //获取验证码标签
    this->codeLabel=new QLabel("验证码:",this);
    this->codeLabel->setGeometry(200,210,100,40);
    this->codeLabel->setStyleSheet("color:white;font-size:18px;");

    //用户名编辑框
    this->accountEdit=new QLineEdit("",this);
    this->accountEdit->setEchoMode(QLineEdit::Normal);
    this->accountEdit->setGeometry(300,70,200,50);
    this->accountEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:18px");
    //this->userEdit->installEventFilter(this);                 //建立过滤器   也就是说有userEdit的事件的时候先给this去处理
    QRegExp regExp("^[A-Za-z0-9]{6,10}$");                     //正则表达式
    QRegExpValidator *validator=new QRegExpValidator(regExp,this->accountEdit);
    this->accountEdit->setValidator(validator);
    this->accountEdit->setPlaceholderText("请输入6-10位字母、数字或下划线");
    //密码编辑框
    this->pwdEdit=new QLineEdit("",this);
    this->pwdEdit->setEchoMode(QLineEdit::Password);
    this->pwdEdit->setGeometry(300,140,200,50);
    this->pwdEdit->setValidator(validator);
    this->pwdEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:18px");
    this->pwdEdit->setPlaceholderText("请输入6-10位字母、数字或下划线");
    //验证码编辑框
    this->codeEdit=new QLineEdit("",this);
    this->codeEdit->setMaxLength(4);
    this->codeEdit->setEchoMode(QLineEdit::Normal);
    this->codeEdit->setGeometry(300,210,90,50);
    this->codeEdit->setStyleSheet("border:none;border:1px solid black;color:black;font-size:14px;");
    this->codeEdit->setPlaceholderText("请输入验证码");      //！！占位符，显示提示内容，虚幻的

    //密码眼睛
    this->isvisible_pwd=new QPushButton(QIcon(":/images/nosee.png"),"",this);
    this->isvisible_pwd->setIconSize(QSize(40,40));
    this->isvisible_pwd->setGeometry(510,140,50,50);
    this->isvisible_pwd->setStyleSheet("border:none");

    //登录按钮
    this->loginBtn=new QPushButton("登录",this);
    this->loginBtn->setStyleSheet("color:black");
    this->loginBtn->move(210,300);                         //相当于gotoxy()
    this->loginBtn->setStyleSheet("QPushButton{""width:100px;""height:50px;""background:white;""color: black;""border: none;""font-size: 18px;""}"
                                  "QPushButton:hover{""background: lightgray;""color: darkorange;""}"
                                  "QPushButton:pressed{""background: darkgray;""color:white;""}");
    //注册按钮
    this->reginBtn=new QPushButton("注册",this);
    this->reginBtn->setStyleSheet("color:black");
    this->reginBtn->move(460,300);
    this->reginBtn->setStyleSheet("QPushButton{""width:100px;""height:50px;""background:white;""color: black;""border: none;""font-size: 18px;""}"
                                  "QPushButton:hover{""background: lightgray;""color: darkorange;""}"
                                  "QPushButton:pressed{""background: darkgray;""color:white;""}");
    //获取验证码按钮
    this->code=new Code(this);
    this->code->setGeometry(400,210,100,50);
}


void LoginWidget::doLogin()
{
    //1.获取用户名密码
   QString account=this->accountEdit->text().trimmed();       //去除字符串两端的空格
   QString pwd=this->pwdEdit->text().trimmed();
   QString codeEdit=this->codeEdit->text().trimmed();
    //2.表单验证    用户名/密码为空？
    if(account.length()==0 || pwd.size()==0)
    {
        QMessageBox::warning(this,"登录界面","表单不能为空");
        return;
    }
    //用户名和密码 长度验证
    if(account.length()<6 || pwd.size()<6)
    {
        QMessageBox::warning(this,"登录界面","用户名和密码最小长度6位");
        return;
    }
    //验证码为空？
    if(codeEdit.size()==0)
    {
        QMessageBox::warning(this,"登录界面","验证码不能为空");
        return;
    }
    //验证码长度判断
    if(codeEdit.length()!=4)
    {
        QMessageBox::warning(this,"登录界面","请输入长度为4的验证码");
        return;
    }
    //验证码是否输入一样
    if(codeEdit.toLower()!=this->codeNumber.toLower())      //不验证大小写
    {
        QMessageBox::warning(this,"登录界面","验证码不对");
        this->code->refreshCode();                          //生成新的验证码
        this->codeNumber = this->code->getCode();           //获取新的验证码
        this->codeEdit->clear();                            //清空输入框
        return;
    }
    //3.判断是否能登录成功
    Tbl_user * user=this->con->createModel("tbl_user")->getUserByAccount(account);
    if(user!=nullptr)                                                 //存在
    {
        QString MD5;
        QByteArray str;
        str = QCryptographicHash::hash(pwd.toLatin1(),QCryptographicHash::Md5);
        MD5.append(str.toHex());
        qDebug()<<"MD5="<<MD5;
        if(user->getPwd()==MD5)
        {
            QMessageBox::information(this,"登录界面","登录成功",QMessageBox::Ok);
            this->accountEdit->clear();
            this->pwdEdit->clear();
            this->code->refreshCode();
            this->codeNumber = this->code->getCode();
            this->codeEdit->clear();
            emit this->backMainWin(user);                          //登录成功发送信号，返回主界面
            return;
        }
    }
    //登陆失败要提示加清空表单
    QMessageBox::warning(this,"登录界面","登陆失败");
    this->accountEdit->clear();
    this->pwdEdit->clear();
    this->code->refreshCode();
    this->codeNumber = this->code->getCode();
    this->codeEdit->clear();
    return;
}



void LoginWidget::goRegin()
{
    this->close();
    this->regwin->show();
}

void LoginWidget::backLoginWin()
{
    this->show();
    this->regwin->close();
}

void LoginWidget::backLoginWin(QString name)
{
    this->accountEdit->setText(name);
    this->backLoginWin();
}

void LoginWidget::visiblechange_pwd()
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



//图像重绘的触发方法：
//1.窗口扩大缩小 大小变换 2.窗口被遮挡 3.update() 4.repaint() 5.初始化显示
void LoginWidget::paintEvent(QPaintEvent *event)
{
   event->setAccepted(true);
   QPainter painter(this);
   painter.drawPixmap(this->rect(),QPixmap(":/images/loginBg.png").scaled(this->size()));
}


void LoginWidget::keyPressEvent(QKeyEvent *event)
{
    if(event->key()==Qt::Key_Return)            //按下回车键
    {
        this->doLogin();
    }
}


//this->userEdit->installEventFilter(this);                         //建立过滤器   也就是说有userEdit的事件的时候先给this去处理
//bool LoginWidget::eventFilter(QObject *target, QEvent *event)
//{   //观察对象  && 触发条件 && 触发条件
//    if(target==this->userEdit && event->type()==QEvent::KeyPress)   //检查对象是userEdit且检测到了键盘按下
//    {
//        QKeyEvent *keyObject=static_cast<QKeyEvent*>(event);
//        if(keyObject->key()==Qt::Key_A)                             //按下的是A
//        {
//            return true;                                            //返回true，也就是说被this处理掉了，userEdit没有任何反应
//        }
//    }
//    return false;       //处理不了，继续给userEdit自己处理
//}

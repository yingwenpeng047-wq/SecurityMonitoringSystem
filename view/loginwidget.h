#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>              //引用的是所有用户界面的基类
#include <QLineEdit>            //单行编辑框
#include <QPushButton>          //按钮
#include <QLabel>               //标签
#include <QIcon>                //图标
#include <QPalette>             //调色板
#include <QBrush>               //刷子
#include <QPixmap>              //图像处理
#include <QDebug>
#include <QString>              //字符串
#include <QMessageBox>          //弹窗
#include <ctime>
#include <cstdlib>
#include <QRegExpValidator>     //正则表达式设置
#include "view/reginwidget.h"
#include <QPaintEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include "myCode.h"
#include <QPainter>


class LoginWidget : public QWidget
{
    Q_OBJECT            //QT的宏定义    信号和槽的基石
public:
    //构造函数功能：
    //1.开辟空间    2.类的数据成员赋初值     3.引用外部资源
    explicit LoginWidget(QWidget *parent = nullptr);    //类型转换构造函数前面要加explict
    ~LoginWidget();
    void init_control();                //记载控件
    void init_connect();                //加载连接


signals:
    void backMainWin(Tbl_user * user);                //登录成功返回主界面


public slots:                           //公共槽函数区
    void doLogin();                     //进行登录验证
    void goRegin();                     //前往注册界面
    void backLoginWin();                //从注册界面回来
    void backLoginWin(QString name);    //从注册界面回来并且带会来注册的用户ID
    void visiblechange_pwd();           //密码是否可见
protected:
     /**重写父类的重绘事件
     * @brief paintEvent
     * @param event 事件
     */
    void paintEvent(QPaintEvent *event);

    /**重写父类的键盘按下事件
     * @brief keyPressEvent
     * @param event
     */
    void keyPressEvent(QKeyEvent *event);

    //bool eventFilter(QObject *target,QEvent *event);
private:
    ReginWidget *regwin;                //声明注册界面
    QLabel *userLabel;
    QLabel *pwdLabel;
    QLabel *codeLabel;

    QLineEdit *accountEdit;
    QLineEdit *pwdEdit;
    QLineEdit *codeEdit;

    QPushButton *loginBtn;
    QPushButton *reginBtn;
    QPushButton *isvisible_pwd;

    Code *code;                          //验证码对象
    QString codeNumber;                  //验证码数字

    bool pwd_visible;

    ModelControl *con;
    BaseModel *model;
};


#endif // LOGINWIDGET_H

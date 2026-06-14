#ifndef REGINWIDGET_H
#define REGINWIDGET_H

#include <QWidget>
#include <QFile>
#include <QLineEdit>    //单行编辑框
#include <QPushButton>  //按钮
#include <QLabel>       //标签
#include <QIcon>        //图标
#include <QPalette>     //调色板
#include <QBrush>       //刷子
#include <QPixmap>      //图像处理
#include <QDebug>
#include <QString>      //字符串
#include <QMessageBox>  //弹窗
#include <QComboBox>    //下拉框
#include <QStringList>  //字符串链表
#include <QCheckBox>    //复选框
#include <QDateTime>    //时间
#include "control/modelcontrol.h"
#include <QCryptographicHash>  //md5加密的库

class ReginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ReginWidget(QWidget *parent = nullptr);
    void init_control();
    void init_connect();
signals:

public slots:
    void doRegin();
    void visiblechange_pwd();
    void visiblechange_ensurepwd();
signals:
    void backLogin();
    void backLogin(QString name);

private:
    QLabel *account;
    QLabel *name;
    QLabel *pwdLabel;
    QLabel *ensurePwdLabel;

    QLineEdit *accountEdit;
    QLineEdit *nameEdit;
    QLineEdit *pwdEdit;
    QLineEdit *ensurePwdEdit;

    QPushButton *ensureBtn;
    QPushButton *cancelBtn;
    QPushButton *isvisible_pwd;
    QPushButton *isvisible_ensurepwd;

    ModelControl *con;
    BaseModel *model;

    bool pwd_visible;
    bool ensurepwd_visible;
};

#endif // REGINWIDGET_H

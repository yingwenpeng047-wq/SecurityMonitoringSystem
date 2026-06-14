#ifndef CODE_H
#define CODE_H

#include <QString>
#include <QLabel>
#include <QWidget>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainter>
#include <QDebug>
class Code:public QLabel
{
public:
    explicit Code(QWidget *parent=nullptr);
    //处理并获取随机验证码
    QString &getCode();
    void refreshCode();
private:
    QString code;
protected:
    void mousePressEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *event);
};

#endif // CODE_H

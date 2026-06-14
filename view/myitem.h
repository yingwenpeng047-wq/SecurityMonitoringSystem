#ifndef MYITEM_H
#define MYITEM_H

#include <QObject>
#include <QGraphicsItem>            //图元类
#include <QString>
#include <QPixmap>
#include <QRectF>
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QWidget>
#include <QDebug>

class MyItem : public QObject,public QGraphicsItem  //多继承
{
    Q_OBJECT
public:
    /**
     * @brief MyItem
     * @param img_path  图片路径
     * @param status    图元状态 0--向右移动  1--向左移动
     */
    explicit MyItem(QString img_path,int status);
    //纯虚函数进行重写
    QRectF boundingRect() const;
    //重绘
    void paint(QPainter *painter,const QStyleOptionGraphicsItem *option,QWidget *widget = Q_NULLPTR);
    //图元移动
    void advance(int phase);
signals:
    void stopTimer();
private:
    QPixmap img;
    int status;
public slots:

};

#endif // MYITEM_H

#include "myitem.h"

MyItem::MyItem(QString img_path,int status)
{
    this->img.load(img_path);
    this->status=status;
}

QRectF MyItem::boundingRect() const
{
    return QRectF(-this->img.width()/2,-this->img.height()/2,this->img.width(),this->img.height());
}


void MyItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->drawPixmap(-this->img.width()/2,-this->img.height()/2,this->img.width(),this->img.height(),this->img);
}

//移动规则
void MyItem::advance(int phase)
{
    if(this->status==1)
    {
        this->setPos(this->mapToScene(-10,0)); //x是一个矢量 -向左 +向右 y矢量   -上 +下
    }
    else if(this->status==0)
    {
        this->setPos(this->mapToScene(+10,0));
    }
    if(this->collidingItems().size()>0)
    {
        emit stopTimer();
    }
}

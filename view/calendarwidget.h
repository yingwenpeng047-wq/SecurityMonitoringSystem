#ifndef CALENDARWIDGET_H
#define CALENDARWIDGET_H

#include <QWidget>
#include <QCalendarWidget>
#include <QDebug>
#include <QVBoxLayout>
class CalendarWidget:public QWidget
{
    Q_OBJECT
public:
    CalendarWidget(QWidget *parent=nullptr);
    void init_control();
    void init_connect();

private:
    QCalendarWidget *calendar;
    QVBoxLayout *layout;
signals:
    void dateSelected(QString datetime);
};


#endif // CALENDARWIDGET_H

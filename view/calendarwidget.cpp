#include "calendarwidget.h"

CalendarWidget::CalendarWidget(QWidget *parent):QWidget (parent)
{
    this->init_control();
    this->init_connect();
}

void CalendarWidget::init_control()
{
    this->resize(800,600);
    this->layout = new QVBoxLayout();
    this->calendar = new QCalendarWidget(this);
    calendar->setGridVisible(true);
    calendar->setSelectionMode(QCalendarWidget::SingleSelection);

    // 设置第一列显示为周一
    calendar->setFirstDayOfWeek(Qt::Monday);

    // 设置日期范围
    calendar->setMinimumDate(QDate(2025, 1, 1));
    calendar->setMaximumDate(QDate(2030, 12, 31));

    // 设置当前显示的月份和年份
    calendar->setCurrentPage(2025, 5); // 显示2025年5月
    calendar->setStyleSheet(
        "QCalendarWidget QToolButton {"
        "    height: 20px;"
        "    width: 50px;"
        "    color: white;"
        "    font-size: 14px;"
        "    background-color: #2C3E50;"
        "}"
        "QCalendarWidget QMenu {"
        "    width: 150px;"
        "    left: 20px;"
        "    color: white;"
        "    font-size: 14px;"
        "    background-color: #2C3E50;"
        "}"
        "QCalendarWidget QSpinBox {"
        "    width: 80px;"
        "    font-size: 12px;"
        "    color: white;"
        "    background-color: #2C3E50;"
        "}"
        "QCalendarWidget QWidget {"
        "    alternate-background-color: #34495E;"
        "}"
        "QCalendarWidget QAbstractItemView:enabled {"
        "    font-size: 14px;"
        "    color: rgb(180, 180, 180);"
        "    background-color: #34495E;"
        "    selection-background-color: rgb(39, 44, 56);"
        "    selection-color: rgb(255, 255, 255);"
        "}"
    );
    this->layout->addWidget(this->calendar);
    this->layout->setContentsMargins(0, 0, 0, 0);  // 去除边距
    this->setLayout(this->layout);
}

void CalendarWidget::init_connect()
{
    connect(this->calendar, &QCalendarWidget::selectionChanged, [=](){
        QDate date = calendar->selectedDate();
        //qDebug() << "Selected date:" << date.toString("yyyyMMdd");
        QString datetime=date.toString("yyyyMMdd");
        emit this->dateSelected(datetime);
        this->close(); // 选择后关闭窗口
    });
}



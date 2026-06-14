#include "logcheckwin.h"

LogCheckWin::LogCheckWin(QWidget *parent):QWidget(parent)
{
    this->con=ModelControl::getInstance();
    this->logmsgModel=this->con->createModel("logmsg");
    this->userModel=this->con->createModel("tbl_user");

    this->init_control();
    this->init_connect();
}

void LogCheckWin::init_control()
{
    QFont font;
    font.setPointSize(14);
    //分页面，不用设置标题和图标
    this->resize(1100,600);
    this->totalLayout=new QHBoxLayout();
    //-----------左边-----------------
    this->leftW=new QWidget();
    this->leftW->setStyleSheet("background-color:#AAAAAA");
    this->leftLayout=new QVBoxLayout();
        this->leftWinListWidget=new QListWidget();
        this->leftWinListWidget_item=new QListWidgetItem("本地日志",this->leftWinListWidget);
        this->leftWinListWidget->setStyleSheet("QListWidget{background-color:dimgray;border:1px solid dimgray;padding:10 0px;}"
                                               "QListWidget::item{color:white;margin:10px;height:30px;}"
                                               "QListWidget::item:selected{background-color: #00BBFF;color:black;}"
                                               "QListWidget::item:hover{background-color:dimgray;color:darkorange;}");
        this->leftWinListWidget->setFont(font);
        this->leftLayout->addWidget(this->leftWinListWidget);
        this->leftLayout->setSpacing(0);
        this->leftLayout->setMargin(0);
        this->leftW->setLayout(this->leftLayout);
    //-----------右边-----------------
    this->rightW=new QWidget();
    this->rightW->setStyleSheet("border:none;font-size:16px;background-color:white");
    this->rightLayout=new QVBoxLayout();
    this->rightLayout->setContentsMargins(20,20,20,20);
        this->tableW=new QTableWidget(5,4,this);
        this->tableW->verticalHeader()->hide();
        this->tableW->setHorizontalHeaderLabels(QStringList()<<"序号"<<"时间"<<"用户"<<"内容");           //行表头
        this->tableW->setEditTriggers(QAbstractItemView::NoEditTriggers);                               //整个单元格无法编辑
        this->tableW->setShowGrid(false);                                                               //去除虚线框
        this->tableW->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);                   //根据表头设置每一列宽，不会出现滚动条
        //确保居中的最终解决方案
        for(int row = 0; row < this->tableW->rowCount(); ++row)
        {
            for(int col = 0; col < this->tableW->columnCount(); ++col)
            {
                QTableWidgetItem *item = this->tableW->item(row, col);
                if(item)
                {
                    item->setTextAlignment(Qt::AlignCenter);
                }
            }
        }
        this->tableW->setStyleSheet("QHeaderView::section{""border:none;background-color:white""}");    //表头无框
        this->tableW->verticalHeader()->setDefaultSectionSize(60);                                      //设置默认行高
        this->rightLayout->addWidget(this->tableW);
        this->rightLayout->setMargin(20);                                                               //表格离边界距离
        this->rightW->setLayout(this->rightLayout);
    this->totalLayout->addWidget(this->leftW,1);
    this->totalLayout->addWidget(this->rightW,7);
    this->totalLayout->setSpacing(0);
    this->totalLayout->setMargin(0);
    this->setLayout(this->totalLayout);
}

void LogCheckWin::init_connect()
{

}

void LogCheckWin::updateLogInfo()
{
    this->logMsgList=this->logmsgModel->getLogMsg();
    this->tableW->setRowCount(this->logMsgList.size());  // 根据数据量设置行数
    // 3. 填充数据
    for(int i = 0; i < this->logMsgList.size(); i++)
    {
        //设置单元格数据（优化：避免重复创建QTableWidgetItem）
        QTableWidgetItem* item = nullptr;
        //序号列
        item = new QTableWidgetItem(QString::number(this->logMsgList[i]->getLogid()));
        item->setTextAlignment(Qt::AlignCenter);
        this->tableW->setItem(i,0,item);
        //时间列
        item = new QTableWidgetItem(this->logMsgList[i]->getTime());
        item->setTextAlignment(Qt::AlignCenter);
        this->tableW->setItem(i,1,item);
        //用户列
        item = new QTableWidgetItem(this->logMsgList[i]->getUserName());
        item->setTextAlignment(Qt::AlignCenter);
        this->tableW->setItem(i,2,item);
        //内容列
        item = new QTableWidgetItem(this->logMsgList[i]->getContent());
        item->setTextAlignment(Qt::AlignCenter);
        this->tableW->setItem(i,3,item);
    }
    this->tableW->setEditTriggers(QAbstractItemView::NoEditTriggers);               //无法编辑
    this->tableW->setShowGrid(false);                                               //没有网格
    this->tableW->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);   //自动扩充
    this->tableW->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);                //垂直滚轮
    this->tableW->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    //确保居中的最终解决方案
    for(int row = 0; row < this->tableW->rowCount(); ++row)
    {
        for(int col = 0; col < this->tableW->columnCount(); ++col)
        {
            QTableWidgetItem *item = this->tableW->item(row, col);
            if(item)
            {
                item->setTextAlignment(Qt::AlignCenter);
            }
        }
    }
}

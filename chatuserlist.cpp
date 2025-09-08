#include "chatuserlist.h"
#include <QWheelEvent>
#include <QDebug>

ChatUserList::ChatUserList(QWidget* parent):QListWidget(parent)
{
    this->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    this->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //安装时间过滤器
    this->viewport()->installEventFilter(this);
}

bool ChatUserList::eventFilter(QObject *watched, QEvent *event)
{
    //检查事件是否是鼠标悬浮进入或者离开
    if(watched==this->viewport()){
        if(event->type()==QEvent::Enter){
            //鼠标悬浮，显示列表滚动条
            this->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }
        else if (event->type()==QEvent::Leave) {
            //鼠标离开，隐藏滚动条
            this->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        }
    }

    //如果是滚轮事件，设置滚轮查看列表的速度
    if(watched==this->viewport()&&event->type()==QEvent::Wheel){
        QWheelEvent* wheelEvent= static_cast<QWheelEvent*>(event);
        int numDegrees=wheelEvent->angleDelta().y()/8;
        int numSteps=numDegrees/15;
        //设置滚动幅度
        this->verticalScrollBar()->setValue(this->verticalScrollBar()->value()-numSteps);
        //检查是否滚动到底部
        QScrollBar* scrollBar=this->verticalScrollBar();
        int maxScrollValue=scrollBar->maximum();
        int currentValue=scrollBar->value();
        if(maxScrollValue-currentValue<=0){
            //已经滑到底部，加载更多联系人
            qDebug()<<"loaded end,loading more users";
            emit sig_loading_ChatUserList();
        }
        return true;//这类事件通知事件传播
    }
    return QListWidget::eventFilter(watched,event);//其他事件继续进行事件传播
}


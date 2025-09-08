#include "chatview.h"
#include <QScrollBar>
#include <QEvent>
#include <QStyleOption>
#include <QPainter>

ChatView::ChatView(QWidget *parent):QWidget(parent),isAppended(false)
{
    QVBoxLayout *pMainVBL=new QVBoxLayout();
    this->setLayout(pMainVBL);
    pMainVBL->setMargin(0);

    m_pScrollArea=new QScrollArea();
    m_pScrollArea->setObjectName("chat_area");
    pMainVBL->addWidget(m_pScrollArea);

    QWidget *w=new QWidget(this);
    w->setObjectName("chat_bg");
    w->setAutoFillBackground(true);

    QVBoxLayout* pVBL_1=new QVBoxLayout();
    pVBL_1->addWidget(new QWidget(),100000);
    w->setLayout(pVBL_1);
    m_pScrollArea->setWidget(w);

    m_pScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    QScrollBar* pVScrollBar=m_pScrollArea->verticalScrollBar();
    connect(pVScrollBar,&QScrollBar::rangeChanged,this,&ChatView::onVScrollBarMoved);

    QHBoxLayout* pHBL_2=new QHBoxLayout();
    pHBL_2->addWidget(pVScrollBar,0,Qt::AlignRight);
    pHBL_2->setMargin(0);
    m_pScrollArea->setLayout(pHBL_2);
    pVScrollBar->setHidden(true);

    m_pScrollArea->setWidgetResizable(true);
    m_pScrollArea->installEventFilter(this);
    initStyleSheet();
}

void ChatView::appendChatItem(QWidget *item)
{
    QVBoxLayout *pVBL=qobject_cast<QVBoxLayout*>(m_pScrollArea->widget()->layout());
    pVBL->insertWidget(pVBL->count()-1,item);
    isAppended=true;
}

void ChatView::prependChatItem(QWidget *item)
{
    QVBoxLayout *pVBL=qobject_cast<QVBoxLayout*>(m_pScrollArea->widget()->layout());
    pVBL->insertWidget(0,item);
    isAppended=true;
}

void ChatView::insertChatItem(QWidget *before, QWidget *item)
{

}

bool ChatView::eventFilter(QObject *o, QEvent *e)
{
    if(e->type()==QEvent::Enter && o==m_pScrollArea){
        m_pScrollArea->verticalScrollBar()->setHidden(m_pScrollArea->verticalScrollBar()->maximum()==0);
    }
    else if(e->type()==QEvent::Leave && o==m_pScrollArea){
        m_pScrollArea->verticalScrollBar()->setHidden(true);
    }
    return QWidget::eventFilter(o,e);
}

void ChatView::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.init(this);
    QPainter painter(this);
    style()->drawPrimitive(QStyle::PE_Widget,&opt,&painter,this);
}

void ChatView::onVScrollBarMoved(int min, int max)
{
    if(isAppended){ //添加item时调用，调整滚动条的位置
        QScrollBar *pVScrollBar=m_pScrollArea->verticalScrollBar();
        pVScrollBar->setSliderPosition(pVScrollBar->maximum());
        QTimer::singleShot(500,[this](){ //500ms内如有多次添加item时只调用一次
            isAppended=false;
        });
    }
}

void ChatView::initStyleSheet()
{

}

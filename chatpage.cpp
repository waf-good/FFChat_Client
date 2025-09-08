#include "chatpage.h"
#include "ui_chatpage.h"
#include <QStyleOption>
#include <QPainter>
#include "chatitembase.h"
#include "textbubble.h"
#include "picturebubble.h"


ChatPage::ChatPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ChatPage)
{
    ui->setupUi(this);
    ui->recv_pb->SetState("normal","hover","press");
    ui->send_pb->SetState("normal","hover","press");

    ui->emo_label->SetState("normal","hover","press","normal","hover","press");
    ui->file_label->SetState("normal","hover","press","normal","hover","press");
}

ChatPage::~ChatPage()
{
    delete ui;
}

void ChatPage::paintEvent(QPaintEvent *event)
{
    QStyleOption opt;
    opt.init(this);
    QPainter painter(this);
    style()->drawPrimitive(QStyle::PE_Widget,&opt,&painter,this);
}


void ChatPage::on_send_pb_clicked()
{
    auto pTextEdit=ui->chat_edit;
    ChatRole role=ChatRole::Self;
    QString userName=QStringLiteral("吴其峰");
    QString userIcon=":/res/head_1.jpg";

    const QVector<MsgInfo>& msgList=pTextEdit->getMsgList();
    for(int i=0;i<msgList.size();++i){
        QString type=msgList[i].msgFlag;
        ChatItemBase *pChatItem=new ChatItemBase(role);
        pChatItem->setUserName(userName);
        pChatItem->setUserIcon(QPixmap(userIcon));
        QWidget *pBubble=nullptr;
        if(type=="text"){
            pBubble=new TextBubble(role,msgList[i].content);
        }
        else if (type=="image") {
            pBubble=new PictureBubble(QPixmap(msgList[i].content),role);
        }
        else if (type=="file") {

        }
        if(pBubble!=nullptr){
            pChatItem->setWidget(pBubble);
            ui->message_wid->appendChatItem(pChatItem);
        }
    }
}

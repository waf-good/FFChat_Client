/********************************************************************************
** Form generated from reading UI file 'chatpage.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHATPAGE_H
#define UI_CHATPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <clickedbtn.h>
#include <clickedlabel.h>
#include "chatview.h"
#include "messagetextedit.h"

QT_BEGIN_NAMESPACE

class Ui_ChatPage
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *chat_data_wid;
    QVBoxLayout *verticalLayout_3;
    QWidget *title_wid;
    QHBoxLayout *horizontalLayout_3;
    QLabel *title_label;
    ChatView *message_wid;
    QWidget *tool_wid;
    QHBoxLayout *horizontalLayout_4;
    ClickedLabel *emo_label;
    ClickedLabel *file_label;
    QSpacerItem *horizontalSpacer_2;
    QWidget *chat_wid;
    QHBoxLayout *horizontalLayout;
    MessageTextEdit *chat_edit;
    QWidget *bottomTool_wid;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer_3;
    ClickedBtn *recv_pb;
    ClickedBtn *send_pb;

    void setupUi(QWidget *ChatPage)
    {
        if (ChatPage->objectName().isEmpty())
            ChatPage->setObjectName(QString::fromUtf8("ChatPage"));
        ChatPage->resize(600, 574);
        ChatPage->setMinimumSize(QSize(0, 0));
        verticalLayout = new QVBoxLayout(ChatPage);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        chat_data_wid = new QWidget(ChatPage);
        chat_data_wid->setObjectName(QString::fromUtf8("chat_data_wid"));
        verticalLayout_3 = new QVBoxLayout(chat_data_wid);
        verticalLayout_3->setSpacing(0);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        title_wid = new QWidget(chat_data_wid);
        title_wid->setObjectName(QString::fromUtf8("title_wid"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(title_wid->sizePolicy().hasHeightForWidth());
        title_wid->setSizePolicy(sizePolicy);
        title_wid->setMinimumSize(QSize(0, 50));
        title_wid->setMaximumSize(QSize(16777215, 50));
        horizontalLayout_3 = new QHBoxLayout(title_wid);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 2, 2, 2);
        title_label = new QLabel(title_wid);
        title_label->setObjectName(QString::fromUtf8("title_label"));

        horizontalLayout_3->addWidget(title_label);


        verticalLayout_3->addWidget(title_wid);

        message_wid = new ChatView(chat_data_wid);
        message_wid->setObjectName(QString::fromUtf8("message_wid"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(2);
        sizePolicy1.setHeightForWidth(message_wid->sizePolicy().hasHeightForWidth());
        message_wid->setSizePolicy(sizePolicy1);
        message_wid->setMinimumSize(QSize(0, 300));

        verticalLayout_3->addWidget(message_wid);

        tool_wid = new QWidget(chat_data_wid);
        tool_wid->setObjectName(QString::fromUtf8("tool_wid"));
        sizePolicy.setHeightForWidth(tool_wid->sizePolicy().hasHeightForWidth());
        tool_wid->setSizePolicy(sizePolicy);
        tool_wid->setMinimumSize(QSize(0, 35));
        tool_wid->setMaximumSize(QSize(16777215, 35));
        horizontalLayout_4 = new QHBoxLayout(tool_wid);
        horizontalLayout_4->setSpacing(20);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(10, 0, 0, 0);
        emo_label = new ClickedLabel(tool_wid);
        emo_label->setObjectName(QString::fromUtf8("emo_label"));
        emo_label->setMinimumSize(QSize(25, 25));
        emo_label->setMaximumSize(QSize(25, 25));

        horizontalLayout_4->addWidget(emo_label);

        file_label = new ClickedLabel(tool_wid);
        file_label->setObjectName(QString::fromUtf8("file_label"));
        file_label->setMinimumSize(QSize(25, 25));
        file_label->setMaximumSize(QSize(25, 25));

        horizontalLayout_4->addWidget(file_label);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);


        verticalLayout_3->addWidget(tool_wid);

        chat_wid = new QWidget(chat_data_wid);
        chat_wid->setObjectName(QString::fromUtf8("chat_wid"));
        horizontalLayout = new QHBoxLayout(chat_wid);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        chat_edit = new MessageTextEdit(chat_wid);
        chat_edit->setObjectName(QString::fromUtf8("chat_edit"));
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(4);
        sizePolicy2.setHeightForWidth(chat_edit->sizePolicy().hasHeightForWidth());
        chat_edit->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(chat_edit);


        verticalLayout_3->addWidget(chat_wid);

        bottomTool_wid = new QWidget(chat_data_wid);
        bottomTool_wid->setObjectName(QString::fromUtf8("bottomTool_wid"));
        sizePolicy.setHeightForWidth(bottomTool_wid->sizePolicy().hasHeightForWidth());
        bottomTool_wid->setSizePolicy(sizePolicy);
        bottomTool_wid->setMinimumSize(QSize(0, 35));
        bottomTool_wid->setMaximumSize(QSize(16777215, 35));
        horizontalLayout_5 = new QHBoxLayout(bottomTool_wid);
        horizontalLayout_5->setSpacing(20);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 15, 0);
        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);

        recv_pb = new ClickedBtn(bottomTool_wid);
        recv_pb->setObjectName(QString::fromUtf8("recv_pb"));
        recv_pb->setMinimumSize(QSize(80, 28));
        recv_pb->setMaximumSize(QSize(80, 28));

        horizontalLayout_5->addWidget(recv_pb);

        send_pb = new ClickedBtn(bottomTool_wid);
        send_pb->setObjectName(QString::fromUtf8("send_pb"));
        send_pb->setMinimumSize(QSize(80, 28));
        send_pb->setMaximumSize(QSize(80, 28));

        horizontalLayout_5->addWidget(send_pb);


        verticalLayout_3->addWidget(bottomTool_wid);


        verticalLayout->addWidget(chat_data_wid);


        retranslateUi(ChatPage);

        QMetaObject::connectSlotsByName(ChatPage);
    } // setupUi

    void retranslateUi(QWidget *ChatPage)
    {
        ChatPage->setWindowTitle(QCoreApplication::translate("ChatPage", "Form", nullptr));
        title_label->setText(QCoreApplication::translate("ChatPage", "\346\271\226\345\214\227\345\244\247\345\255\246", nullptr));
        emo_label->setText(QString());
        file_label->setText(QString());
        recv_pb->setText(QCoreApplication::translate("ChatPage", "\346\216\245\346\224\266", nullptr));
        send_pb->setText(QCoreApplication::translate("ChatPage", "\345\217\221\351\200\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChatPage: public Ui_ChatPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHATPAGE_H

/********************************************************************************
** Form generated from reading UI file 'chatuserwid.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHATUSERWID_H
#define UI_CHATUSERWID_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChatUserWid
{
public:
    QHBoxLayout *horizontalLayout;
    QWidget *headIcon_wid;
    QHBoxLayout *horizontalLayout_2;
    QLabel *headIcon_label;
    QWidget *user_info_wid;
    QVBoxLayout *verticalLayout;
    QLabel *user_name_label;
    QLabel *user_chat_label;
    QWidget *time_wid;
    QVBoxLayout *verticalLayout_2;
    QSpacerItem *verticalSpacer;
    QLabel *label;

    void setupUi(QWidget *ChatUserWid)
    {
        if (ChatUserWid->objectName().isEmpty())
            ChatUserWid->setObjectName(QString::fromUtf8("ChatUserWid"));
        ChatUserWid->resize(388, 70);
        ChatUserWid->setMinimumSize(QSize(0, 70));
        ChatUserWid->setMaximumSize(QSize(16777215, 70));
        horizontalLayout = new QHBoxLayout(ChatUserWid);
        horizontalLayout->setSpacing(5);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(6, 2, 6, 2);
        headIcon_wid = new QWidget(ChatUserWid);
        headIcon_wid->setObjectName(QString::fromUtf8("headIcon_wid"));
        headIcon_wid->setMinimumSize(QSize(50, 50));
        headIcon_wid->setMaximumSize(QSize(50, 50));
        horizontalLayout_2 = new QHBoxLayout(headIcon_wid);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        headIcon_label = new QLabel(headIcon_wid);
        headIcon_label->setObjectName(QString::fromUtf8("headIcon_label"));
        headIcon_label->setMinimumSize(QSize(45, 45));
        headIcon_label->setMaximumSize(QSize(45, 45));

        horizontalLayout_2->addWidget(headIcon_label);


        horizontalLayout->addWidget(headIcon_wid);

        user_info_wid = new QWidget(ChatUserWid);
        user_info_wid->setObjectName(QString::fromUtf8("user_info_wid"));
        user_info_wid->setMaximumSize(QSize(130, 16777215));
        verticalLayout = new QVBoxLayout(user_info_wid);
        verticalLayout->setSpacing(7);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(2, 2, 2, 2);
        user_name_label = new QLabel(user_info_wid);
        user_name_label->setObjectName(QString::fromUtf8("user_name_label"));

        verticalLayout->addWidget(user_name_label);

        user_chat_label = new QLabel(user_info_wid);
        user_chat_label->setObjectName(QString::fromUtf8("user_chat_label"));
        user_chat_label->setMaximumSize(QSize(130, 16777215));

        verticalLayout->addWidget(user_chat_label);


        horizontalLayout->addWidget(user_info_wid);

        time_wid = new QWidget(ChatUserWid);
        time_wid->setObjectName(QString::fromUtf8("time_wid"));
        time_wid->setMinimumSize(QSize(50, 50));
        time_wid->setMaximumSize(QSize(50, 50));
        verticalLayout_2 = new QVBoxLayout(time_wid);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(3, -1, 0, 3);
        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_2->addItem(verticalSpacer);

        label = new QLabel(time_wid);
        label->setObjectName(QString::fromUtf8("label"));

        verticalLayout_2->addWidget(label);


        horizontalLayout->addWidget(time_wid);


        retranslateUi(ChatUserWid);

        QMetaObject::connectSlotsByName(ChatUserWid);
    } // setupUi

    void retranslateUi(QWidget *ChatUserWid)
    {
        ChatUserWid->setWindowTitle(QCoreApplication::translate("ChatUserWid", "Form", nullptr));
        headIcon_label->setText(QCoreApplication::translate("ChatUserWid", "headIcon", nullptr));
        user_name_label->setText(QCoreApplication::translate("ChatUserWid", "wqf", nullptr));
        user_chat_label->setText(QCoreApplication::translate("ChatUserWid", "nihao", nullptr));
        label->setText(QCoreApplication::translate("ChatUserWid", "13:14", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChatUserWid: public Ui_ChatUserWid {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHATUSERWID_H

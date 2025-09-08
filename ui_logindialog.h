/********************************************************************************
** Form generated from reading UI file 'logindialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "clickedlabel.h"

QT_BEGIN_NAMESPACE

class Ui_LoginDialog
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget;
    QVBoxLayout *verticalLayout_5;
    QWidget *loginShow_wid;
    QHBoxLayout *horizontalLayout_7;
    QLabel *logo_label;
    QLabel *logoName_label;
    QHBoxLayout *horizontalLayout_6;
    QLabel *head_label;
    QLabel *err_tip;
    QGridLayout *gridLayout_2;
    QLineEdit *email_edit;
    ClickedLabel *pass_visible;
    QLineEdit *password_edit;
    QLabel *password_label;
    QLabel *email_label;
    QSpacerItem *horizontalSpacer_6;
    QSpacerItem *horizontalSpacer_7;
    QSpacerItem *verticalSpacer;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_3;
    QSpacerItem *horizontalSpacer;
    QPushButton *login_PushButton;
    QSpacerItem *horizontalSpacer_3;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *register_PushButton;
    QSpacerItem *horizontalSpacer_4;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer_5;
    ClickedLabel *forget_label;

    void setupUi(QDialog *LoginDialog)
    {
        if (LoginDialog->objectName().isEmpty())
            LoginDialog->setObjectName(QString::fromUtf8("LoginDialog"));
        LoginDialog->resize(300, 400);
        LoginDialog->setMinimumSize(QSize(300, 400));
        LoginDialog->setMaximumSize(QSize(16777215, 16777215));
        LoginDialog->setCursor(QCursor(Qt::CrossCursor));
        LoginDialog->setStyleSheet(QString::fromUtf8(""));
        verticalLayout = new QVBoxLayout(LoginDialog);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        widget = new QWidget(LoginDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        verticalLayout_5 = new QVBoxLayout(widget);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalLayout_5->setContentsMargins(0, 0, 0, 0);
        loginShow_wid = new QWidget(widget);
        loginShow_wid->setObjectName(QString::fromUtf8("loginShow_wid"));
        loginShow_wid->setMinimumSize(QSize(0, 80));
        horizontalLayout_7 = new QHBoxLayout(loginShow_wid);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalLayout_7->setContentsMargins(0, 0, 0, 0);
        logo_label = new QLabel(loginShow_wid);
        logo_label->setObjectName(QString::fromUtf8("logo_label"));
        logo_label->setMinimumSize(QSize(80, 80));
        logo_label->setMaximumSize(QSize(80, 80));
        logo_label->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(logo_label);

        logoName_label = new QLabel(loginShow_wid);
        logoName_label->setObjectName(QString::fromUtf8("logoName_label"));
        logoName_label->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(logoName_label);


        verticalLayout_5->addWidget(loginShow_wid);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        head_label = new QLabel(widget);
        head_label->setObjectName(QString::fromUtf8("head_label"));
        head_label->setMinimumSize(QSize(80, 80));
        head_label->setMaximumSize(QSize(80, 80));
        head_label->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(head_label);


        verticalLayout_5->addLayout(horizontalLayout_6);


        verticalLayout->addWidget(widget);

        err_tip = new QLabel(LoginDialog);
        err_tip->setObjectName(QString::fromUtf8("err_tip"));
        err_tip->setMinimumSize(QSize(0, 25));
        err_tip->setMaximumSize(QSize(16777215, 25));
        err_tip->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(err_tip);

        gridLayout_2 = new QGridLayout();
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        email_edit = new QLineEdit(LoginDialog);
        email_edit->setObjectName(QString::fromUtf8("email_edit"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(5);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(email_edit->sizePolicy().hasHeightForWidth());
        email_edit->setSizePolicy(sizePolicy);
        email_edit->setMinimumSize(QSize(0, 35));
        email_edit->setMaximumSize(QSize(500, 50));

        gridLayout_2->addWidget(email_edit, 0, 2, 1, 1);

        pass_visible = new ClickedLabel(LoginDialog);
        pass_visible->setObjectName(QString::fromUtf8("pass_visible"));
        pass_visible->setMinimumSize(QSize(25, 25));
        pass_visible->setMaximumSize(QSize(25, 25));

        gridLayout_2->addWidget(pass_visible, 1, 3, 1, 1);

        password_edit = new QLineEdit(LoginDialog);
        password_edit->setObjectName(QString::fromUtf8("password_edit"));
        sizePolicy.setHeightForWidth(password_edit->sizePolicy().hasHeightForWidth());
        password_edit->setSizePolicy(sizePolicy);
        password_edit->setMinimumSize(QSize(0, 35));
        password_edit->setMaximumSize(QSize(500, 50));
        password_edit->setEchoMode(QLineEdit::Password);

        gridLayout_2->addWidget(password_edit, 1, 2, 1, 1);

        password_label = new QLabel(LoginDialog);
        password_label->setObjectName(QString::fromUtf8("password_label"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(password_label->sizePolicy().hasHeightForWidth());
        password_label->setSizePolicy(sizePolicy1);
        password_label->setMinimumSize(QSize(0, 35));
        password_label->setMaximumSize(QSize(16777215, 50));

        gridLayout_2->addWidget(password_label, 1, 1, 1, 1);

        email_label = new QLabel(LoginDialog);
        email_label->setObjectName(QString::fromUtf8("email_label"));
        sizePolicy1.setHeightForWidth(email_label->sizePolicy().hasHeightForWidth());
        email_label->setSizePolicy(sizePolicy1);
        email_label->setMinimumSize(QSize(0, 35));
        email_label->setMaximumSize(QSize(16777215, 50));

        gridLayout_2->addWidget(email_label, 0, 1, 1, 1);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_6, 0, 3, 1, 1);

        horizontalSpacer_7 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout_2->addItem(horizontalSpacer_7, 0, 0, 1, 1);


        verticalLayout->addLayout(gridLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);

        login_PushButton = new QPushButton(LoginDialog);
        login_PushButton->setObjectName(QString::fromUtf8("login_PushButton"));
        login_PushButton->setMinimumSize(QSize(0, 25));
        login_PushButton->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_3->addWidget(login_PushButton);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_3);


        verticalLayout_3->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_2);

        register_PushButton = new QPushButton(LoginDialog);
        register_PushButton->setObjectName(QString::fromUtf8("register_PushButton"));
        register_PushButton->setMinimumSize(QSize(0, 25));
        register_PushButton->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_4->addWidget(register_PushButton);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_4);


        verticalLayout_3->addLayout(horizontalLayout_4);


        verticalLayout->addLayout(verticalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_5);

        forget_label = new ClickedLabel(LoginDialog);
        forget_label->setObjectName(QString::fromUtf8("forget_label"));
        forget_label->setMinimumSize(QSize(0, 25));
        forget_label->setMaximumSize(QSize(16777215, 25));
        forget_label->setCursor(QCursor(Qt::ArrowCursor));

        horizontalLayout_5->addWidget(forget_label);


        verticalLayout->addLayout(horizontalLayout_5);


        retranslateUi(LoginDialog);

        QMetaObject::connectSlotsByName(LoginDialog);
    } // setupUi

    void retranslateUi(QDialog *LoginDialog)
    {
        LoginDialog->setWindowTitle(QCoreApplication::translate("LoginDialog", "Dialog", nullptr));
        logo_label->setText(QString());
        logoName_label->setText(QString());
        head_label->setText(QString());
        err_tip->setText(QCoreApplication::translate("LoginDialog", "\351\224\231\350\257\257\346\217\220\347\244\272", nullptr));
#if QT_CONFIG(statustip)
        email_edit->setStatusTip(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267", nullptr));
#endif // QT_CONFIG(statustip)
        pass_visible->setText(QString());
#if QT_CONFIG(statustip)
        password_edit->setStatusTip(QCoreApplication::translate("LoginDialog", "\345\257\206\347\240\201", nullptr));
#endif // QT_CONFIG(statustip)
        password_label->setText(QCoreApplication::translate("LoginDialog", "\345\257\206\347\240\201\357\274\232", nullptr));
        email_label->setText(QCoreApplication::translate("LoginDialog", "\351\202\256\347\256\261\357\274\232", nullptr));
#if QT_CONFIG(statustip)
        login_PushButton->setStatusTip(QCoreApplication::translate("LoginDialog", "login", nullptr));
#endif // QT_CONFIG(statustip)
        login_PushButton->setText(QCoreApplication::translate("LoginDialog", "\347\231\273\345\275\225", nullptr));
#if QT_CONFIG(statustip)
        register_PushButton->setStatusTip(QCoreApplication::translate("LoginDialog", "register", nullptr));
#endif // QT_CONFIG(statustip)
        register_PushButton->setText(QCoreApplication::translate("LoginDialog", "\346\263\250\345\206\214", nullptr));
        forget_label->setText(QCoreApplication::translate("LoginDialog", "\345\277\230\350\256\260\345\257\206\347\240\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginDialog: public Ui_LoginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H

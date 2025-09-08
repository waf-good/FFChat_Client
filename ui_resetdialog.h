/********************************************************************************
** Form generated from reading UI file 'resetdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.15.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RESETDIALOG_H
#define UI_RESETDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "clickedlabel.h"
#include "timerbtn.h"

QT_BEGIN_NAMESPACE

class Ui_ResetDialog
{
public:
    QVBoxLayout *verticalLayout_2;
    QVBoxLayout *verticalLayout;
    QWidget *widget_3;
    QSpacerItem *verticalSpacer;
    QLabel *err_tip;
    QWidget *widget;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout;
    QLabel *user_label;
    QLineEdit *user_lineEdit;
    QHBoxLayout *horizontalLayout_2;
    QLabel *email_label;
    QLineEdit *email_lineEdit;
    QHBoxLayout *horizontalLayout_3;
    QLabel *varify_label;
    QLineEdit *varify_lineEdit;
    TimerBtn *varify_pushButton;
    QHBoxLayout *horizontalLayout_4;
    QLabel *pwd_label;
    QLineEdit *pwd_lineEdit;
    ClickedLabel *resetpwd_visible;
    QSpacerItem *verticalSpacer_2;
    QWidget *widget_2;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer;
    QPushButton *sure_pushButton;
    QPushButton *return_pushButton;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *verticalSpacer_3;

    void setupUi(QDialog *ResetDialog)
    {
        if (ResetDialog->objectName().isEmpty())
            ResetDialog->setObjectName(QString::fromUtf8("ResetDialog"));
        ResetDialog->resize(300, 400);
        ResetDialog->setMinimumSize(QSize(300, 400));
        ResetDialog->setMaximumSize(QSize(300, 400));
        verticalLayout_2 = new QVBoxLayout(ResetDialog);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        widget_3 = new QWidget(ResetDialog);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));

        verticalLayout->addWidget(widget_3);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        err_tip = new QLabel(ResetDialog);
        err_tip->setObjectName(QString::fromUtf8("err_tip"));
        err_tip->setMinimumSize(QSize(0, 25));
        err_tip->setMaximumSize(QSize(16777215, 25));
        err_tip->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(err_tip);

        widget = new QWidget(ResetDialog);
        widget->setObjectName(QString::fromUtf8("widget"));
        verticalLayout_3 = new QVBoxLayout(widget);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        user_label = new QLabel(widget);
        user_label->setObjectName(QString::fromUtf8("user_label"));
        user_label->setMinimumSize(QSize(0, 25));
        user_label->setMaximumSize(QSize(16777215, 25));

        horizontalLayout->addWidget(user_label);

        user_lineEdit = new QLineEdit(widget);
        user_lineEdit->setObjectName(QString::fromUtf8("user_lineEdit"));
        user_lineEdit->setMinimumSize(QSize(0, 25));
        user_lineEdit->setMaximumSize(QSize(16777215, 25));

        horizontalLayout->addWidget(user_lineEdit);


        verticalLayout_3->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        email_label = new QLabel(widget);
        email_label->setObjectName(QString::fromUtf8("email_label"));
        email_label->setMinimumSize(QSize(0, 25));
        email_label->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_2->addWidget(email_label);

        email_lineEdit = new QLineEdit(widget);
        email_lineEdit->setObjectName(QString::fromUtf8("email_lineEdit"));
        email_lineEdit->setMinimumSize(QSize(0, 25));
        email_lineEdit->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_2->addWidget(email_lineEdit);


        verticalLayout_3->addLayout(horizontalLayout_2);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        varify_label = new QLabel(widget);
        varify_label->setObjectName(QString::fromUtf8("varify_label"));
        varify_label->setMinimumSize(QSize(0, 25));
        varify_label->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_3->addWidget(varify_label);

        varify_lineEdit = new QLineEdit(widget);
        varify_lineEdit->setObjectName(QString::fromUtf8("varify_lineEdit"));
        varify_lineEdit->setMinimumSize(QSize(0, 25));
        varify_lineEdit->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_3->addWidget(varify_lineEdit);

        varify_pushButton = new TimerBtn(widget);
        varify_pushButton->setObjectName(QString::fromUtf8("varify_pushButton"));
        varify_pushButton->setMinimumSize(QSize(0, 25));
        varify_pushButton->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_3->addWidget(varify_pushButton);


        verticalLayout_3->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        pwd_label = new QLabel(widget);
        pwd_label->setObjectName(QString::fromUtf8("pwd_label"));
        pwd_label->setMinimumSize(QSize(0, 25));
        pwd_label->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_4->addWidget(pwd_label);

        pwd_lineEdit = new QLineEdit(widget);
        pwd_lineEdit->setObjectName(QString::fromUtf8("pwd_lineEdit"));
        pwd_lineEdit->setMinimumSize(QSize(0, 25));
        pwd_lineEdit->setMaximumSize(QSize(16777215, 25));
        pwd_lineEdit->setEchoMode(QLineEdit::Password);

        horizontalLayout_4->addWidget(pwd_lineEdit);

        resetpwd_visible = new ClickedLabel(widget);
        resetpwd_visible->setObjectName(QString::fromUtf8("resetpwd_visible"));
        resetpwd_visible->setMinimumSize(QSize(25, 25));
        resetpwd_visible->setMaximumSize(QSize(25, 25));

        horizontalLayout_4->addWidget(resetpwd_visible);


        verticalLayout_3->addLayout(horizontalLayout_4);


        verticalLayout->addWidget(widget);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer_2);

        widget_2 = new QWidget(ResetDialog);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        verticalLayout_4 = new QVBoxLayout(widget_2);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer);

        sure_pushButton = new QPushButton(widget_2);
        sure_pushButton->setObjectName(QString::fromUtf8("sure_pushButton"));
        sure_pushButton->setMinimumSize(QSize(0, 25));
        sure_pushButton->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_5->addWidget(sure_pushButton);

        return_pushButton = new QPushButton(widget_2);
        return_pushButton->setObjectName(QString::fromUtf8("return_pushButton"));
        return_pushButton->setMinimumSize(QSize(0, 25));
        return_pushButton->setMaximumSize(QSize(16777215, 25));

        horizontalLayout_5->addWidget(return_pushButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_2);


        verticalLayout_4->addLayout(horizontalLayout_5);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_4->addItem(verticalSpacer_3);


        verticalLayout->addWidget(widget_2);


        verticalLayout_2->addLayout(verticalLayout);


        retranslateUi(ResetDialog);

        QMetaObject::connectSlotsByName(ResetDialog);
    } // setupUi

    void retranslateUi(QDialog *ResetDialog)
    {
        ResetDialog->setWindowTitle(QCoreApplication::translate("ResetDialog", "Dialog", nullptr));
        err_tip->setText(QCoreApplication::translate("ResetDialog", "\351\224\231\350\257\257\346\217\220\347\244\272", nullptr));
        user_label->setText(QCoreApplication::translate("ResetDialog", "\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        email_label->setText(QCoreApplication::translate("ResetDialog", "\351\202\256\347\256\261\345\217\267\357\274\232", nullptr));
        varify_label->setText(QCoreApplication::translate("ResetDialog", "\351\252\214\350\257\201\347\240\201\357\274\232", nullptr));
        varify_pushButton->setText(QCoreApplication::translate("ResetDialog", "\350\216\267\345\217\226", nullptr));
        pwd_label->setText(QCoreApplication::translate("ResetDialog", "\346\226\260\345\257\206\347\240\201\357\274\232", nullptr));
        resetpwd_visible->setText(QString());
        sure_pushButton->setText(QCoreApplication::translate("ResetDialog", "\347\241\256\350\256\244", nullptr));
        return_pushButton->setText(QCoreApplication::translate("ResetDialog", "\350\277\224\345\233\236", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ResetDialog: public Ui_ResetDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RESETDIALOG_H

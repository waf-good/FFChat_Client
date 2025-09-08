#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include "global.h"

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();



private:
    Ui::LoginDialog *ui;
    void initHead();
    QMap<TipErr,QString> _tip_errs;
    QMap<ReqId,std::function<void(const QJsonObject&)>> _handlers;
    int _uid;
    QString _token;

    bool checkEmailValid();
    bool checkPwdValid();
    void AddTipErr(TipErr te,QString tips);
    void  DelTipErr(TipErr te);
    void showTip(QString str,bool b_ok);

    void enableBtn(bool enabled);

    void initHttpHandlers();

public slots:
    void slot_forget_pwd();


signals:
    void switchRegister();
    void switchReset();
    void sig_connect_tcp(ServerInfo);


private slots:
    void on_login_PushButton_clicked();
    void slot_login_mod_finish(ReqId id,QString res,ErrorCodes err);
    void slot_tcp_con_finish(bool bsuccess);
    void slot_login_failed(int);
};

#endif // LOGINDIALOG_H

#ifndef RESETDIALOG_H
#define RESETDIALOG_H

#include <QDialog>
#include "global.h"
#include "httpmgr.h"

namespace Ui {
class ResetDialog;
}

class ResetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ResetDialog(QWidget *parent = nullptr);
    ~ResetDialog();

private slots:
    void on_return_pushButton_clicked();
    void on_varify_pushButton_clicked();
    void on_sure_pushButton_clicked();
    void slot_reset_mod_finish(ReqId id,QString res,ErrorCodes err);


private:
    Ui::ResetDialog *ui;

    bool checkUserValid();
    bool checkEmailValid();
    bool checkPassValid();
    bool checkVarifyValid();
    void showTip(QString str,bool b_ok);
    void AddTipErr(TipErr te,QString tips);
    void DelTipErr(TipErr te);
    void initHandlers();
    QMap<TipErr,QString> _tip_errs;
    QMap<ReqId,std::function<void(const QJsonObject&)>> _handlers;

    //定时器实习获取验证码后倒计时
    QTimer* _countdown_timer;
    int _countdown;

signals:
    void switchLogin();
};

#endif // RESETDIALOG_H

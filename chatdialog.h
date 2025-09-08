#ifndef CHATDIALOG_H
#define CHATDIALOG_H

#include <QDialog>
#include "global.h"
#include "statewidget.h"
#include "userdata.h"

namespace Ui {
class ChatDialog;
}

class ChatDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ChatDialog(QWidget *parent = nullptr);
    ~ChatDialog();

    void AddChatUserList();
    void ClearWidState(StateWidget *stateWid);

protected:
    bool eventFilter(QObject *, QEvent *) override;
    void handleGlobalMousePress(QMouseEvent *event);


private:
    void ShowSearch(bool bSearch=false);
    void AddstateWidGroup(StateWidget* stateWid);


    Ui::ChatDialog *ui;

    ChatUIMode _mode;
    ChatUIMode _state;
    bool _b_loading;
    QList<StateWidget*> _stateWid_list;



private slots:
    void slot_loading_ChatUserList();
    void slot_side_chat();
    void slot_side_friend();
    void slot_searchText_changed(const QString &str);

public slots:
    void slot_apply_friend(std::shared_ptr<AddFriendApply> apply);
};

#endif // CHATDIALOG_H

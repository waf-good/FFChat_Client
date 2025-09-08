#ifndef CHATUSERLIST_H
#define CHATUSERLIST_H

#include <QListWidget>
#include <QEvent>
#include <QScrollBar>

class ChatUserList : public QListWidget
{
    Q_OBJECT
public:
    ChatUserList(QWidget* parent=nullptr);

protected:
    bool eventFilter(QObject *watched,QEvent *event);

signals:
    void sig_loading_ChatUserList();

};

#endif // CHATUSERLIST_H

#ifndef CHATVIEW_H
#define CHATVIEW_H

#include <QScrollArea>
#include <QVBoxLayout>
#include <QTimer>
#include <QWidget>

class ChatView:public QWidget
{
    Q_OBJECT
public:
    ChatView(QWidget* parent=nullptr);
    void appendChatItem(QWidget *item);//尾插
    void prependChatItem(QWidget *item);//头插
    void insertChatItem(QWidget *before,QWidget *item);

protected:
    virtual bool eventFilter(QObject* o,QEvent* e) override;
    virtual void paintEvent(QPaintEvent *event) override;

private slots:
    void onVScrollBarMoved(int min,int max);

private:
    void initStyleSheet();

private:
    QVBoxLayout *m_pVBL;
    QScrollArea *m_pScrollArea;
    bool isAppended;



};

#endif // CHATVIEW_H

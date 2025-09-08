#ifndef MESSAGETEXTEDIT_H
#define MESSAGETEXTEDIT_H

#include "global.h"
#include <QTextEdit>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QDrag>
#include <QVector>
#include <QMimeData>
#include <QMimeType>
#include <QFileInfo>
#include <QFileIconProvider>
#include <QPainter>

class MessageTextEdit:public QTextEdit
{
    Q_OBJECT
public:
    explicit MessageTextEdit(QWidget* parent=nullptr);
    ~MessageTextEdit();

    QVector<MsgInfo> getMsgList();

    void insertFileFromUrl(const QStringList &urls);

signals:
    void send();

protected:
    void dragEnterEvent(QDragEnterEvent *e) override;
    void dropEvent(QDropEvent *e) override;
    void keyPressEvent(QKeyEvent *e) override;

private:
    void insertImage(const QString &url);
    void insertTextFile(const QString &url);
    bool canInsertFromMimeData(const QMimeData *source) const override;
    void insertFromMimeData(const QMimeData *source) override;



    bool isImage(QString url);
    void insertMsgList(QVector<MsgInfo>& list,QString flag,QString text,QPixmap pix);

    QStringList getUrl(QString text);
    QPixmap getFileIconPixmap(const QString &url);//获取文件图标及大小，并转化成图片
    QString getFileSize(qint64 size);

private slots:
    void textEditChanged();

private:
    QVector<MsgInfo> m_MsgList;
    QVector<MsgInfo> m_getMsgList;

};

#endif // MESSAGETEXTEDIT_H

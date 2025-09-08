#include "messagetextedit.h"
#include <QMessageBox>

MessageTextEdit::MessageTextEdit(QWidget *parent):QTextEdit(parent)
{
    this->setMaximumHeight(60);
}

MessageTextEdit::~MessageTextEdit()
{

}

QVector<MsgInfo> MessageTextEdit::getMsgList()
{
    m_getMsgList.clear();

    QString doc=this->document()->toPlainText();
    QString text="";//存储文本信息
    int indexUrl=0;
    int count=m_MsgList.size();

    for(int index=0;index<doc.size();++index){
        if(doc[index]==QChar::ObjectReplacementCharacter){
            if(!text.isEmpty()){
                QPixmap pix;
                insertMsgList(m_getMsgList,"text",text,pix);
                text.clear();
            }
            while(indexUrl<count){
                MsgInfo msg=m_MsgList[indexUrl];
                if(this->document()->toHtml().contains(msg.content,Qt::CaseSensitive)){
                    indexUrl++;
                    m_getMsgList.append(msg);
                    break;
                }
                indexUrl++;
            }
        }
        else {
            text.append(doc[index]);
        }
    }

    if(!text.isEmpty()){
        QPixmap pix;
        insertMsgList(m_getMsgList,"text",text,pix);
        text.clear();
    }
    m_MsgList.clear();
    this->clear();
    return m_getMsgList;
}

void MessageTextEdit::insertFileFromUrl(const QStringList &urls)
{
    if(urls.isEmpty()){
        return;
    }
    foreach(QString url,urls){
        if(isImage(url)){
            insertImage(url);
        }
        else {
            insertTextFile(url);
        }
    }
}

void MessageTextEdit::dragEnterEvent(QDragEnterEvent *e)
{
    if(e->source()==this){
        e->ignore();
    }
    else {
        e->accept();
    }
}

void MessageTextEdit::dropEvent(QDropEvent *e)
{
    insertFromMimeData(e->mimeData());
    e->accept();
}

void MessageTextEdit::keyPressEvent(QKeyEvent *e)
{
    if((e->key()==Qt::Key_Enter||e->key()==Qt::Key_Return)&&!(e->modifiers()&Qt::ShiftModifier)){
        emit send();
        return;
    }
    QTextEdit::keyPressEvent(e);
}

void MessageTextEdit::insertImage(const QString &url)
{
    QImage image(url);
    //图片按比例缩放
    if(image.width()>120||image.height()>80){
        if(image.width()>image.height()){
            image=image.scaledToWidth(120,Qt::SmoothTransformation);
        }
        else {
            image=image.scaledToHeight(80,Qt::SmoothTransformation);
        }
    }

    QTextCursor cursor=this->textCursor();
    cursor.insertImage(image,url);
    insertMsgList(m_MsgList,"image",url,QPixmap::fromImage(image));
}

void MessageTextEdit::insertTextFile(const QString &url)
{
    QFileInfo fileInfo(url);
    if(fileInfo.isDir()){
        QMessageBox::information(this,"提示","只允许拖拽单个文件");
        return;
    }
    if(fileInfo.size()>100*1024*1024){
        QMessageBox::information(this,"提示","发送的文件大小不能超过100M");
        return;
    }

    QPixmap pix=getFileIconPixmap(url);
    QTextCursor cursor=this->textCursor();
    cursor.insertImage(pix.toImage(),url);
    insertMsgList(m_MsgList,"file",url,pix);
}

bool MessageTextEdit::canInsertFromMimeData(const QMimeData *source) const
{
    return QTextEdit::canInsertFromMimeData(source);
}

void MessageTextEdit::insertFromMimeData(const QMimeData *source)
{
    QStringList urls=getUrl(source->text());

    if(urls.isEmpty()){
        return;
    }

    foreach(QString url,urls){
        if(isImage(url)){
            insertImage(url);
        }
        else {
            insertTextFile(url);
        }
    }
}

bool MessageTextEdit::isImage(QString url)
{
    QString imageFormat="bmp,jpg,png,tif,gif,pcx,tga,exif,fpx,svg,psd,cdr,pcd,dxf,ufo,eps,ai,raw,wmf,web";
    QStringList imageFormatList=imageFormat.split(",");
    QFileInfo fileInfo(url);
    QString suffix=fileInfo.suffix();
    if(imageFormatList.contains(suffix,Qt::CaseInsensitive)){
        return true;
    }
    else {
        return false;
    }
}

void MessageTextEdit::insertMsgList(QVector<MsgInfo> &list, QString flag, QString text, QPixmap pix)
{
    MsgInfo msg;
    msg.msgFlag=flag;
    msg.content=text;
    msg.pixmap=pix;
    list.append(msg);
}

QStringList MessageTextEdit::getUrl(QString text)
{
    QStringList urls;
    if(text.isEmpty()){
        return urls;
    }

    QStringList list=text.split("\n");
    foreach(QString url,list){
        if(!url.isEmpty()){
            QStringList str=url.split("///");
            if(str.size()>=2){
                urls.append(str.at(1));
            }
        }
    }
    return urls;
}

QPixmap MessageTextEdit::getFileIconPixmap(const QString &url)
{
    QFileIconProvider provider;
    QFileInfo fileInfo(url);
    QIcon icon=provider.icon(fileInfo);

    QString strFileSize=getFileSize(fileInfo.size());

    QFont font(QString("宋体"),10,QFont::Normal,false);
    QFontMetrics fontMetrics(font);
    QSize textSize=fontMetrics.size(Qt::TextSingleLine,fileInfo.fileName());

    QSize FileSize=fontMetrics.size(Qt::TextSingleLine,strFileSize);
    int maxWidth=textSize.width()>FileSize.width()?textSize.width():FileSize.width();
    QPixmap pix(50+maxWidth+10,50);
    pix.fill();

    QPainter painter;
    painter.begin(&pix);
    //文件图标
    QRect rect(0,0,50,50);
    painter.drawPixmap(rect,icon.pixmap(40,40));
    painter.setPen(Qt::black);
    //文件名称
    QRect rectText(50+10,3,textSize.width(),textSize.height());
    painter.drawText(rectText,fileInfo.fileName());
    //文件大小
    QRect rectFile(50+10,textSize.height()+5,FileSize.width(),FileSize.height());
    painter.drawText(rectFile,strFileSize);
    painter.end();
    return pix;

}

QString MessageTextEdit::getFileSize(qint64 size)
{
    QString Unit;
    double num;
    if(size<1024){
        num=size;
        Unit="B";
    }
    else if(size<1024*1024){
        num=size/1024.0;
        Unit="KB";
    }
    else if (size<1024*1024*1024) {
        num=size/1024.0/1024.0;
        Unit="MB";
    }
    else {
        num=size/1024.0/1024.0/1024.0;
        Unit="GB";
    }
    return QString::number(num,'f',2)+" "+Unit;
}

void MessageTextEdit::textEditChanged()
{

}




























#include "customizeedit.h"

CustomizeEdit::CustomizeEdit(QWidget* parent):QLineEdit(parent),_max_len(0)
{
    connect(this,&CustomizeEdit::textChanged,this,&CustomizeEdit::limitTextLength);
}

void CustomizeEdit::SetMaxLength(int maxlen)
{
    _max_len=maxlen;
}

void CustomizeEdit::focusOutEvent(QFocusEvent *event)
{
    //输入框失去焦点
    QLineEdit::focusOutEvent(event);
    emit sig_focus_out();
}

void CustomizeEdit::limitTextLength(QString text)
{
    if(_max_len<=0){
        return;
    }
    QByteArray byteArray=text.toUtf8();
    if(byteArray.size()>_max_len){
        byteArray=byteArray.left(_max_len);
        this->setText(QString::fromUtf8(byteArray));
    }

}

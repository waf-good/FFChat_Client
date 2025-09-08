#include "clickedbtn.h"
#include "global.h"

ClickedBtn::ClickedBtn(QWidget* parent):QPushButton(parent)
{
    this->setCursor(Qt::PointingHandCursor);
    this->setFocusPolicy(Qt::NoFocus);
}

ClickedBtn::~ClickedBtn()
{

}

void ClickedBtn::SetState(QString normal, QString hover, QString press)
{
    _normal=normal;
    _hover=hover;
    _press=press;
    setProperty("state",normal);

    update();
    repolish(this);
    ;
}

void ClickedBtn::enterEvent(QEvent *event)
{
    setProperty("state",_hover);
    update();
    repolish(this);
    QPushButton::enterEvent(event);
}

void ClickedBtn::leaveEvent(QEvent *event)
{
    setProperty("state",_normal);
    update();
    repolish(this);
    QPushButton::leaveEvent(event);
}

void ClickedBtn::mousePressEvent(QMouseEvent *event)
{
    setProperty("state",_press);
    update();
    repolish(this);
    QPushButton::mousePressEvent(event);
}

void ClickedBtn::mouseReleaseEvent(QMouseEvent *event)
{
    setProperty("state",_hover);
    update();
    repolish(this);
    QPushButton::mouseReleaseEvent(event);
}

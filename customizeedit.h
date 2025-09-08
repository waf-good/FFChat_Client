#ifndef CUSTOMIZEEDIT_H
#define CUSTOMIZEEDIT_H
#include <QLineEdit>

class CustomizeEdit : public QLineEdit
{
    Q_OBJECT
public:
    CustomizeEdit(QWidget* parent=nullptr);
    void SetMaxLength(int maxlen);

protected:
    virtual void focusOutEvent(QFocusEvent *event) override;

private:
    int _max_len;
    void limitTextLength(QString text);


signals:
    void sig_focus_out();


};

#endif // CUSTOMIZEEDIT_H

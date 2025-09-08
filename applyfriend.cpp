#include "applyfriend.h"
#include "ui_applyfriend.h"
#include <QScrollBar>
#include "usermgr.h"
#include "tcpmgr.h"
#include <QJsonDocument>

ApplyFriend::ApplyFriend(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ApplyFriend),_label_point(2,6)
{
    ui->setupUi(this);

   this->setWindowFlags(windowFlags()|Qt::FramelessWindowHint);
   this->setModal(true);

    ui->name_ed->setText(tr("峰逸轩"));
    ui->back_ed->setText(tr("爱吃草莓的西瓜"));
    ui->lb_lineEdit->setPlaceholderText("搜索、添加标签");

    ui->lb_lineEdit->setMaxLength(10);
    ui->lb_lineEdit->move(2,2);
    ui->lb_lineEdit->setFixedHeight(20);
    //先把输入标签的提示框隐藏
    ui->input_tip_wid->hide();

    _tip_cur_point=QPoint(5,5);
    _tip_data={"小学同学","初中同学","高中同学","大学同学","研究生同学",
               "博士生同学","大学导师","研究生导师","博士生导师","hello","623478962873","aixin","grad","dqhwuigdi7uqwtg"};

    connect(ui->more_label,&ClickedOnceLabel::clicked,this,&ApplyFriend::ShowMoreLabel);
    InitTipLabels();
    //链接输入标签回车事件
    connect(ui->lb_lineEdit,&CustomizeEdit::returnPressed,this,&ApplyFriend::SlotLabelEnter);
    connect(ui->lb_lineEdit,&CustomizeEdit::textChanged,this,&ApplyFriend::SlotLabelTextChange);
    connect(ui->lb_lineEdit,&CustomizeEdit::editingFinished,this,&ApplyFriend::SlotLabelEditFinished);
    connect(ui->tip_label,&ClickedOnceLabel::clicked,this,&ApplyFriend::SlotAddFirendLabelByClickTip);
    ui->scrollArea->horizontalScrollBar()->setHidden(true);
    ui->scrollArea->verticalScrollBar()->setHidden(true);
    ui->scrollArea->installEventFilter(this);
    ui->sure_pb->SetState("normal","hover","press");
    ui->cancel_pb->SetState("normal","hover","press");
    //连接确认和取消按钮的槽函数
    connect(ui->sure_pb,&QPushButton::clicked,this,&ApplyFriend::SlotApplySure);
    connect(ui->cancel_pb,&QPushButton::clicked,this,&ApplyFriend::SlotApplyCancel);

}

ApplyFriend::~ApplyFriend()
{
    delete ui;
}

void ApplyFriend::InitTipLabels()
{
    int lines = 1;
    for(int i = 0; i < _tip_data.size(); i++){
        auto* lb = new ClickedLabel(ui->lb_list);
        lb->SetState("normal", "hover", "pressed", "selected_normal",
            "selected_hover", "selected_pressed");
        lb->setObjectName("tipslb");
        lb->setText(_tip_data[i]);
        connect(lb, &ClickedLabel::clicked, this, &ApplyFriend::SlotChangeFriendLabelByTip);
        QFontMetrics fontMetrics(lb->font()); // 获取QLabel控件的字体信息
        int textWidth = fontMetrics.width(lb->text()); // 获取文本的宽度
        int textHeight = fontMetrics.height(); // 获取文本的高度
        if (_tip_cur_point.x() + textWidth + tip_offset > ui->lb_list->width()) {
            lines++;
            if (lines > 2) {
                delete lb;
                return;
            }
            _tip_cur_point.setX(tip_offset);
            _tip_cur_point.setY(_tip_cur_point.y() + textHeight + 15);
        }
       auto next_point = _tip_cur_point;
       AddTipLabel(lb, _tip_cur_point,next_point, textWidth, textHeight);
       _tip_cur_point = next_point;
      }
}

void ApplyFriend::AddTipLabel(ClickedLabel *lb, QPoint cur_point, QPoint &next_point, int text_width, int text_height)
{
    lb->move(cur_point);
    lb->show();
    _added_labels.insert(lb->text(),lb);
    _added_label_keys.push_back(lb->text());
    next_point.setX(lb->pos().x()+text_width+15);
    next_point.setY(lb->pos().y());
}

bool ApplyFriend::eventFilter(QObject *obj, QEvent *event)
{
    if(obj==ui->scrollArea && event->type()==QEvent::Enter){
        ui->scrollArea->verticalScrollBar()->setHidden(false);
    }
    else if (obj==ui->scrollArea && event->type()==QEvent::Leave) {
        ui->scrollArea->verticalScrollBar()->setHidden(true);
    }
    return QDialog::eventFilter(obj,event);
}

void ApplyFriend::SetSearchInfo(std::shared_ptr<SearchInfo> searchInfo)
{
    _searchInfo=searchInfo;

    auto applyName=UserMgr::GetInstance()->GetName();
    auto backname=searchInfo->_name;
    ui->name_ed->setText(applyName);
    ui->back_ed->setText(backname);

}

void ApplyFriend::resetLabels()
{
    auto max_width = ui->grid_wid->width();
    auto label_height = 40;
    for(auto iter = _friend_labels.begin(); iter != _friend_labels.end(); iter++){
        //todo... 添加宽度统计
        if( _label_point.x() + iter.value()->width() > max_width) {
            _label_point.setY(_label_point.y()+iter.value()->height()+6);
            _label_point.setX(2);
            label_height += iter.value()->height()+2;
        }
        iter.value()->move(_label_point);
        iter.value()->show();
        _label_point.setX(_label_point.x()+iter.value()->width()+2);
        _label_point.setY(_label_point.y());
    }
    ui->grid_wid->setFixedHeight(label_height);

    if(_friend_labels.isEmpty()){
         ui->lb_lineEdit->move(_label_point);
         return;
    }
    if(_label_point.x() + MIN_APPLY_LABEL_ED_LEN > ui->grid_wid->width()){
        ui->lb_lineEdit->move(2,_label_point.y()+label_height+6);
    }else{
         ui->lb_lineEdit->move(_label_point);
    }
}

void ApplyFriend::addLabel(QString name)
{
    if(_friend_labels.find(name)!=_friend_labels.end()){
        return;
    }
    auto tmpLabel=new FriendLabel(ui->grid_wid);
    tmpLabel->SetText(name);
    tmpLabel->setObjectName("FriendLabel");
    auto max_width=ui->grid_wid->width();
    if(_label_point.x()+tmpLabel->width()>max_width){
        _label_point.setY(_label_point.y()+tmpLabel->height()+6);
        _label_point.setX(2);
    }
    else {

    }

    tmpLabel->move(_label_point);
    tmpLabel->show();
    _friend_labels[tmpLabel->Text()]=tmpLabel;
    _friend_label_keys.push_back(tmpLabel->Text());
    connect(tmpLabel,&FriendLabel::sig_close,this,&ApplyFriend::SlotRemoveFriendLabel);
    _label_point.setX(_label_point.x() + tmpLabel->width() + 2);
    if (_label_point.x() + MIN_APPLY_LABEL_ED_LEN > ui->grid_wid->width()) {
           ui->lb_lineEdit->move(2, _label_point.y() + tmpLabel->height() + 2);
       }
    else {
            ui->lb_lineEdit->move(_label_point);
        }
    ui->lb_lineEdit->clear();
    if(ui->grid_wid->height()<_label_point.y()+tmpLabel->height()+2){
        ui->grid_wid->setFixedHeight(_label_point.y()+tmpLabel->height()*2+2);
        ui->scrollAreaWidgetContents->setFixedHeight(ui->scrollAreaWidgetContents->height() + tmpLabel->height()*2+2);

    }



}

void ApplyFriend::ShowMoreLabel()
{
    qDebug()<<"more_label clicked";
    ui->more_lb_wid->hide();
    ui->lb_list->setFixedWidth(325);
    _tip_cur_point=QPoint(5,5);
    auto next_point=_tip_cur_point;
    int textWidth;
    int textHeight;
    //重排现有的标签
    for(auto & added_key:_added_label_keys){
        auto added_lb=_added_labels[added_key];
        QFontMetrics fontMetrics(added_lb->font()); // 获取QLabel控件的字体信息
        textWidth = fontMetrics.width(added_lb->text()); // 获取文本的宽度
        textHeight = fontMetrics.height(); // 获取文本的高度
        if(_tip_cur_point.x() +textWidth + tip_offset > ui->lb_list->width()){
                   _tip_cur_point.setX(tip_offset);
                   _tip_cur_point.setY(_tip_cur_point.y()+textHeight+15);
               }
        added_lb->move(_tip_cur_point);
        next_point.setX(added_lb->pos().x()+textWidth+15);
        next_point.setY(_tip_cur_point.y());
        _tip_cur_point=next_point;
    }

    //添加未添加的
    for(int i=0;i<_tip_data.size();++i){
        auto iter=_added_labels.find(_tip_data[i]);
        if(iter!=_added_labels.end()){
            continue;
        }

        auto* lb=new ClickedLabel(ui->lb_list);
        lb->SetState("normal", "hover", "pressed", "selected_normal",
                     "selected_hover", "selected_pressed");
        lb->setObjectName("tipslb");
        lb->setText(_tip_data[i]);
        connect(lb,&ClickedLabel::clicked,this,&ApplyFriend::SlotChangeFriendLabelByTip);
        QFontMetrics fontMetrics(lb->font()); // 获取QLabel控件的字体信息
        int textWidth = fontMetrics.width(lb->text()); // 获取文本的宽度
        int textHeight = fontMetrics.height(); // 获取文本的高度
        if (_tip_cur_point.x() + textWidth + tip_offset > ui->lb_list->width()) {
               _tip_cur_point.setX(tip_offset);
               _tip_cur_point.setY(_tip_cur_point.y() + textHeight + 15);
         }

        next_point=_tip_cur_point;
        AddTipLabel(lb,_tip_cur_point,next_point,textWidth,textHeight);
        _tip_cur_point=next_point;

    }
    int diff_height = next_point.y() + textHeight + tip_offset - ui->lb_list->height();
   ui->lb_list->setFixedHeight(next_point.y() + textHeight + tip_offset);
    //qDebug()<<"after resize ui->lb_list size is " <<  ui->lb_list->size();
    ui->scrollAreaWidgetContents->setFixedHeight(ui->scrollAreaWidgetContents->height()+diff_height);

}

void ApplyFriend::SlotLabelEnter()
{
    if(ui->lb_lineEdit->text().isEmpty()){
        return;
    }
    auto text=ui->lb_lineEdit->text();
    addLabel(ui->lb_lineEdit->text());
    ui->input_tip_wid->hide();
    auto find_it=std::find(_tip_data.begin(),_tip_data.end(),text);
    //找到了就只需设置状态为选中即可
    if (find_it == _tip_data.end()) {
        _tip_data.push_back(text);
    }
    //判断标签展示栏是否有该标签
    auto find_add = _added_labels.find(text);
    if (find_add != _added_labels.end()) {
        find_add.value()->SetCurState(ClickLbState::Selected);
        return;
    }
    //标签展示栏也增加一个标签, 并设置绿色选中
    auto *lb=new ClickedLabel(ui->lb_list);
    lb->SetState("normal", "hover", "pressed", "selected_normal",
            "selected_hover", "selected_pressed");
    lb->setObjectName("tipslb");
    lb->setText(text);
    connect(lb,&ClickedLabel::clicked,this,&ApplyFriend::SlotChangeFriendLabelByTip);
    qDebug() << "ui->lb_list->width() is " << ui->lb_list->width();
    qDebug() << "_tip_cur_point.x() is " << _tip_cur_point.x();
    QFontMetrics fontMetrics(lb->font()); // 获取QLabel控件的字体信息
    int textWidth = fontMetrics.width(lb->text()); // 获取文本的宽度
    int textHeight = fontMetrics.height(); // 获取文本的高度
    qDebug() << "textWidth is " << textWidth;
    if (_tip_cur_point.x() + textWidth + tip_offset + 3 > ui->lb_list->width()) {
           _tip_cur_point.setX(5);
           _tip_cur_point.setY(_tip_cur_point.y() + textHeight + 15);
       }
    auto next_point=_tip_cur_point;
    AddTipLabel(lb,_tip_cur_point,next_point,textWidth,textHeight);
    _tip_cur_point=next_point;
    int diff_height = next_point.y() + textHeight + tip_offset - ui->lb_list->height();
    ui->lb_list->setFixedHeight(next_point.y() + textHeight + tip_offset);
    lb->SetCurState(ClickLbState::Selected);
    ui->scrollAreaWidgetContents->setFixedHeight(ui->scrollAreaWidgetContents->height() + diff_height);
}

void ApplyFriend::SlotRemoveFriendLabel(QString name)
{
    qDebug() << "receive close signal";
    _label_point.setX(2);
    _label_point.setY(6);
    auto find_iter=_friend_labels.find(name);
    if(find_iter==_friend_labels.end()){
        return;
    }
    auto find_key = _friend_label_keys.end();
    for(auto iter = _friend_label_keys.begin(); iter != _friend_label_keys.end();
          iter++){
          if(*iter == name){
              find_key = iter;
              break;
        }
    }
    if(find_key!=_friend_label_keys.end()){
        _friend_label_keys.erase(find_key);
    }
    delete  find_iter.value();
    _friend_labels.erase(find_iter);
    resetLabels();
    auto find_add=_added_labels.find(name);
    if(find_add==_added_labels.end()){
        return;
    }
    find_add.value()->ResetNormalState();

}

void ApplyFriend::SlotChangeFriendLabelByTip(QString lbText, ClickLbState state)
{
    auto find_iter=_added_labels.find(lbText);
    if(find_iter==_added_labels.end()){
        return;
    }
    if(state==ClickLbState::Selected){
        //添加
        addLabel(lbText);
        return;
    }
    if(state==ClickLbState::Normal){
        //删除
        SlotRemoveFriendLabel(lbText);
        return;
    }
}

void ApplyFriend::SlotLabelTextChange(const QString &text)
{
    if(text.isEmpty()){
        ui->tip_label->setText("");
        ui->input_tip_wid->hide();
        return;
    }
    auto it=std::find(_tip_data.begin(),_tip_data.end(),text);
    if(it==_tip_data.end()){
        auto new_text=add_prefix+text;
        ui->tip_label->setText(new_text);
        ui->input_tip_wid->show();
        return;
    }
    ui->tip_label->setText(text);
    ui->input_tip_wid->show();
}

void ApplyFriend::SlotLabelEditFinished()
{
    ui->input_tip_wid->hide();
}

void ApplyFriend::SlotAddFirendLabelByClickTip(QString text)
{
    int index=text.indexOf(add_prefix);
    if(index!=-1){
        text=text.mid(index+add_prefix.length());
    }
    addLabel(text);
    auto find_it = std::find(_tip_data.begin(), _tip_data.end(), text);
      //找到了就只需设置状态为选中即可
    if (find_it == _tip_data.end()) {
           _tip_data.push_back(text);
       }
       //判断标签展示栏是否有该标签
       auto find_add = _added_labels.find(text);
       if (find_add != _added_labels.end()) {
           find_add.value()->SetCurState(ClickLbState::Selected);
           return;
       }
       //标签展示栏也增加一个标签, 并设置绿色选中
       auto* lb = new ClickedLabel(ui->lb_list);
       lb->SetState("normal", "hover", "pressed", "selected_normal",
           "selected_hover", "selected_pressed");
       lb->setObjectName("tipslb");
       lb->setText(text);
       connect(lb, &ClickedLabel::clicked, this, &ApplyFriend::SlotChangeFriendLabelByTip);
       qDebug() << "ui->lb_list->width() is " << ui->lb_list->width();
       qDebug() << "_tip_cur_point.x() is " << _tip_cur_point.x();
       QFontMetrics fontMetrics(lb->font()); // 获取QLabel控件的字体信息
       int textWidth = fontMetrics.width(lb->text()); // 获取文本的宽度
       int textHeight = fontMetrics.height(); // 获取文本的高度
       qDebug() << "textWidth is " << textWidth;
       if (_tip_cur_point.x() + textWidth+ tip_offset+3 > ui->lb_list->width()) {
           _tip_cur_point.setX(5);
           _tip_cur_point.setY(_tip_cur_point.y() + textHeight + 15);
       }
       auto next_point = _tip_cur_point;
        AddTipLabel(lb, _tip_cur_point, next_point, textWidth,textHeight);
       _tip_cur_point = next_point;
       int diff_height = next_point.y() + textHeight + tip_offset - ui->lb_list->height();
       ui->lb_list->setFixedHeight(next_point.y() + textHeight + tip_offset);
       lb->SetCurState(ClickLbState::Selected);
       ui->scrollAreaWidgetContents->setFixedHeight(ui->scrollAreaWidgetContents->height()+ diff_height );

}

void ApplyFriend::SlotApplySure()
{
   qDebug()<<"Slot Apply Sure called" ;
   QJsonObject jsonObj;
   auto uid=UserMgr::GetInstance()->GetUid();
   jsonObj["uid"]=uid;
   auto name=ui->name_ed->text();
   if(name.isEmpty()){
       name=ui->name_ed->placeholderText();
   }
   jsonObj["applyname"]=name;
   auto backname=ui->back_ed->text();
   if(!backname.isEmpty()){
       backname=ui->back_ed->placeholderText();
   }
   jsonObj["backname"]=backname;
   jsonObj["touid"]=_searchInfo->_uid;

   QJsonDocument doc(jsonObj);
   QByteArray jsonData=doc.toJson(QJsonDocument::Compact);

   //发送tcp请求给chatserver
   emit TcpMgr::GetInstance()->sig_send_data(ReqId::ID_ADD_FRIEND_REQ,jsonData);

   this->hide();
   this->deleteLater();
}

void ApplyFriend::SlotApplyCancel()
{
    qDebug() << "Slot Apply Cancel";
    this->hide();
    this->deleteLater();
}

















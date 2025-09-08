#include "applyfrienditem.h"
#include "ui_applyfrienditem.h"

ApplyFriendItem::ApplyFriendItem(QWidget *parent) :
    ListItemBase(parent),_added(false),
    ui(new Ui::ApplyFriendItem)
{
    ui->setupUi(this);
    SetItemType(ListItemType::APPLY_FRIEND_ITEM);
    ui->add_pb->SetState("normal","hover","press");
    ui->add_pb->hide();
    connect(ui->add_pb,&QPushButton::clicked,this,[this](){
       emit sig_auth_friend(_apply_info);
    });
}

ApplyFriendItem::~ApplyFriendItem()
{
    delete ui;
}

void ApplyFriendItem::SetInfo(std::shared_ptr<ApplyInfo> apply_info)
{
    _apply_info=apply_info;
    //加载头像
    QPixmap pixmap(_apply_info->_icon);

   ui->icon_label->setPixmap(pixmap.scaled(ui->icon_label->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
   ui->icon_label->setScaledContents(true);

   ui->user_name_label->setText(_apply_info->_name);
   ui->user_chat_label->setText(_apply_info->_desc);
}

void ApplyFriendItem::showAddPb(bool bshow)
{
    if(bshow){
        ui->add_pb->show();
        ui->already_add_label->hide();
        _added=false;
    }
    else {
        ui->add_pb->hide();
        ui->already_add_label->show();
        _added=true;
    }
}

QSize ApplyFriendItem::sizeHint() const
{
    return QSize(250,80);
}

int ApplyFriendItem::GetUid()
{
    return _apply_info->_uid;
}

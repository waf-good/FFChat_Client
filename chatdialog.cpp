#include "chatdialog.h"
#include "ui_chatdialog.h"
#include <QAction>
#include <QRandomGenerator>
#include "chatuserwid.h"
#include "loadingdialog.h"
#include "tcpmgr.h"
#include "usermgr.h"

ChatDialog::ChatDialog(QWidget *parent) :
    QDialog(parent),_mode(ChatUIMode::ChatMode),_state(ChatUIMode::ChatMode),
    _b_loading(false),ui(new Ui::ChatDialog)
{
    ui->setupUi(this);
    ui->add_pb->SetState("normal","hover","press");
    ui->search_edit->setMaxLength(10);
    //默认情况下隐藏搜索列表
    ShowSearch(false);
    //使用QAction为搜索栏添加搜索图标
    QAction *searchAction=new QAction(ui->search_edit);
    searchAction->setIcon(QIcon(":/res/search.png"));
    ui->search_edit->addAction(searchAction,QLineEdit::LeadingPosition);

    ui->search_edit->setClearButtonEnabled(true);//设置搜索栏有清空按钮
    ui->search_edit->setPlaceholderText("搜索");//设置搜索栏未输入文字前有提示搜索的默认提示

    //搜索栏为空时不显示搜索列表
    connect(ui->search_edit,&QLineEdit::textChanged,this,[=](const QString& text){
        if(text.isEmpty()){
            ShowSearch(false);
        }
    });

    connect(ui->chat_user_list,&ChatUserList::sig_loading_ChatUserList,this,&ChatDialog::slot_loading_ChatUserList);

    AddChatUserList();

    QPixmap pixmap(":/res/head_1.jpg");
    QPixmap scaledPixmap=pixmap.scaled(ui->side_head_label->size(),Qt::KeepAspectRatio);
    ui->side_head_label->setPixmap(pixmap);
    ui->side_head_label->setScaledContents(true);



    ui->side_chat_wid->SetState("normal","hover","pressed","selected_normal","selected_hover","selected_press");
    ui->side_friend_wid->SetState("normal","hover","pressed","selected_normal","selected_hover","selected_press");

    AddstateWidGroup(ui->side_chat_wid);
    AddstateWidGroup(ui->side_friend_wid);

    connect(ui->side_chat_wid,&StateWidget::clicked,this,&ChatDialog::slot_side_chat);
    connect(ui->side_friend_wid,&StateWidget::clicked,this,&ChatDialog::slot_side_friend);


    //连接搜索框输入变化槽函数
    connect(ui->search_edit,&QLineEdit::textChanged,this,&ChatDialog::slot_searchText_changed);

    //检测鼠标点击位置来判断是否要清空搜索框
    this->installEventFilter(this);

    //设置初始时聊天界面选中状态
    ui->side_chat_wid->SetSelected(true);

    //为searchlist设置search_edit
    ui->search_list->SetSearchEdit(ui->search_edit);

    //连接申请添加好友信号
    connect(TcpMgr::GetInstance().get(),&TcpMgr::sig_friend_apply,this,&ChatDialog::slot_apply_friend);
}

ChatDialog::~ChatDialog()
{
    delete ui;
}



//测试
//std::vector<QString>  strs ={"hello world !",
//                             "nice to meet u",
//                             "New year，new life",
//                            "You have to love yourself",
//                            "My love is written in the wind ever since the whole world is you"};
//std::vector<QString> heads = {
//    ":/res/head_1.jpg",
//    ":/res/head_2.jpg",
//    ":/res/head_3.jpg",
//    ":/res/head_4.jpg",
//    ":/res/head_5.jpg"
//};
//std::vector<QString> names = {
//    "llfc",
//    "zack",
//    "golang",
//    "cpp",
//    "java",
//    "nodejs",
//    "python",
//    "rust"
//};






void ChatDialog::AddChatUserList()
{
    for(int i = 0; i < 13; i++){
           int randomValue = QRandomGenerator::global()->bounded(100); // 生成0到99之间的随机整数
           int str_i = randomValue%strs.size();
           int head_i = randomValue%heads.size();
           int name_i = randomValue%names.size();
           auto *chat_user_wid = new ChatUserWid();
           chat_user_wid->SetInfo(names[name_i], heads[head_i], strs[str_i]);
           QListWidgetItem *item = new QListWidgetItem;
           //qDebug()<<"chat_user_wid sizeHint is " << chat_user_wid->sizeHint();
           item->setSizeHint(chat_user_wid->sizeHint());
           ui->chat_user_list->addItem(item);
           ui->chat_user_list->setItemWidget(item, chat_user_wid);
    }
}

void ChatDialog::ClearWidState(StateWidget *stateWid)
{
    for(auto& w:_stateWid_list){
        if(w==stateWid){
            continue;
        }
        w->ClearState();
    }
}

bool ChatDialog::eventFilter(QObject *watched, QEvent *event)
{
    if(event->type()==QEvent::MouseButtonPress){
        QMouseEvent* mouseEvent=static_cast<QMouseEvent*>(event);
        handleGlobalMousePress(mouseEvent);
    }

    return QDialog::eventFilter(watched,event);
}

void ChatDialog::handleGlobalMousePress(QMouseEvent *event)
{
    //实现点击位置的判断和处理逻辑
    //先判断是否处于搜索模式，如果不处于搜索模式直接退出
    if(_mode!=ChatUIMode::SearchMode){
        return;
    }
    //将鼠标点击位置转换为搜索列表坐标系的位置
    QPoint posInSearchList=ui->search_list->mapFromGlobal(event->globalPos());
    //判断点击位置是否在搜索列表的范围内
    if(!ui->search_list->rect().contains(posInSearchList)){
            //不在搜索列表中点击则清空搜索框
            ui->search_edit->clear();
            ShowSearch(false);
    }
}

void ChatDialog::ShowSearch(bool bSearch)
{
    if(bSearch){
        ui->chat_user_list->hide();
        ui->con_user_list->hide();
        ui->search_list->show();
        _mode=ChatUIMode::SearchMode;
    }
    else if(_state==ChatUIMode::ChatMode){
        ui->chat_user_list->show();
        ui->con_user_list->hide();
        ui->search_list->hide();
        _mode=ChatUIMode::ChatMode;
    }
    else if (_state==ChatUIMode::ContactMode) {
        ui->chat_user_list->hide();
        ui->con_user_list->show();
        ui->search_list->hide();
        _mode=ChatUIMode::ContactMode;
    }

}

void ChatDialog::AddstateWidGroup(StateWidget *stateWid)
{
    _stateWid_list.push_back(stateWid);
}

void ChatDialog::slot_loading_ChatUserList()
{
    if(_b_loading){
        return;
    }
    _b_loading=true;
    LoadingDialog* loadingDialog=new LoadingDialog(this);
    loadingDialog->setModal(true);
    loadingDialog->show();
    qDebug()<<"adding new data to chatuserList......";
    AddChatUserList();
    //加载完成后关闭加载对话框
    loadingDialog->deleteLater();
    _b_loading=false;
}

void ChatDialog::slot_side_chat()
{
    qDebug()<<"side_chat clicked";
    ClearWidState(ui->side_chat_wid);
    ui->stackedWidget->setCurrentWidget(ui->chat_page);
    _state=ChatUIMode::ChatMode;
    ShowSearch(false);
}

void ChatDialog::slot_side_friend()
{
    qDebug()<<"side_friend clicked";
    ClearWidState(ui->side_friend_wid);
    ui->stackedWidget->setCurrentWidget(ui->friend_apply_page);
    _state=ChatUIMode::ContactMode;
    ShowSearch(false);
}

void ChatDialog::slot_searchText_changed(const QString &str)
{
    if(!str.isEmpty()){
        ShowSearch(true);
    }
}

void ChatDialog::slot_apply_friend(std::shared_ptr<AddFriendApply> apply)
{
    qDebug() << "receive apply friend slot, applyuid is " << apply->_from_uid << " name is "
            << apply->_name << " desc is " << apply->_desc;
    bool b_already = UserMgr::GetInstance()->AlreadyApply(apply->_from_uid);
      if(b_already){
           return;
      }
     UserMgr::GetInstance()->AddApplyList(std::make_shared<ApplyInfo>(apply));
     ui->side_friend_wid->ShowRedPoint(true);
     ui->con_user_list->ShowRedPoint(true);
     ui->friend_apply_page->AddNewApply(apply);
}

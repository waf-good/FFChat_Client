#include "findsuccessdlg.h"
#include "ui_findsuccessdlg.h"
#include <QDir>
#include "applyfriend.h"

FindSuccessDlg::FindSuccessDlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FindSuccessDlg)
{
    ui->setupUi(this);
    _parent=parent;
    this->setWindowTitle("添加");
    //隐藏对话框标题栏
    this->setWindowFlags(windowFlags()|Qt::FramelessWindowHint);
    //获取当前应用程序的路径
    QString app_path=QCoreApplication::applicationDirPath();
    QString pix_path=QDir::toNativeSeparators(app_path+QDir::separator()+"static"+QDir::separator()+"head_1.jpg");
    QPixmap head_pix=(pix_path);
    head_pix=head_pix.scaled(ui->head_label->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
    ui->head_label->setPixmap(head_pix);
    ui->addFriend_pb->SetState("normal","hover","press");
    this->setModal(true);


}

FindSuccessDlg::~FindSuccessDlg()
{
    delete ui;
}

void FindSuccessDlg::SetSearchInfo(std::shared_ptr<SearchInfo> searchInfo)
{
    ui->name_label->setText(searchInfo->_name);
    _searchInfo=searchInfo;
}

void FindSuccessDlg::on_addFriend_pb_clicked()
{
    //添加好友界面弹出
    this->hide();
    //弹出加好友界面
    auto applyFriend=new ApplyFriend(_parent);
    applyFriend->SetSearchInfo(_searchInfo);
    applyFriend->setModal(true);
    applyFriend->show();
}

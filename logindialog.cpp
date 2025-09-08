#include "logindialog.h"
#include "ui_logindialog.h"
#include <QDebug>
#include <QPainter>
#include <QPainterPath>
#include "httpmgr.h"
#include "tcpmgr.h"

LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
    this->setCursor(Qt::ArrowCursor);
    connect(ui->register_PushButton,&QPushButton::clicked,this,&LoginDialog::switchRegister);

    ui->forget_label->SetState("normal","hover","","selected","selected_hover","");
    ui->pass_visible->SetState("unvisible","unvisible_hover","","visible","visible_hover","");
    connect(ui->pass_visible,&ClickedLabel::clicked,this,[this]{
       auto state=ui->pass_visible->GetCurState();
       if(state==ClickLbState::Normal){
           ui->password_edit->setEchoMode(QLineEdit::Password);
       }
       else {
           ui->password_edit->setEchoMode(QLineEdit::Normal);
       }
    });
    connect(ui->email_edit,&QLineEdit::editingFinished,this,[this]{
       checkEmailValid();
    });
    connect(ui->password_edit,&QLineEdit::editingFinished,this,[this]{
       checkPwdValid();
    });

    connect(ui->forget_label,&ClickedLabel::clicked,this,&LoginDialog::slot_forget_pwd);

    initHead();
    initHttpHandlers();
    //连接登录回包信号
    connect(HttpMgr::GetInstance().get(),&HttpMgr::sig_login_mod_finish,this,&LoginDialog::slot_login_mod_finish);
    //连接tcp连接请求的信号和槽函数
    connect(this,&LoginDialog::sig_connect_tcp,TcpMgr::GetInstance().get(),&TcpMgr::slot_tcp_connect);
    //连接tcp管理者发出的连接成功信号
    connect(TcpMgr::GetInstance().get(),&TcpMgr::sig_con_success,this,&LoginDialog::slot_tcp_con_finish);
    //连接tcp管理者发出的登录失败信号
}

LoginDialog::~LoginDialog()
{
    qDebug()<<"destruct LoginDlg";
    delete ui;
}

bool LoginDialog::checkEmailValid()
{
    //验证邮箱的地址正则表达式
    auto email = ui->email_edit->text();
    // 邮箱地址的正则表达式
    QRegularExpression regex(R"((\w+)(\.|_)?(\w*)@(\w+)(\.(\w+))+)");
    bool match = regex.match(email).hasMatch(); // 执行正则表达式匹配
    if(!match){
        //提示邮箱不正确
        AddTipErr(TipErr::TIP_EMAIL_ERR,tr("邮箱地址不正确"));
        return false;
    }
    DelTipErr(TipErr::TIP_EMAIL_ERR);
    return true;
}

bool LoginDialog::checkPwdValid()
{
    auto pass=ui->password_edit->text();
    if(pass.length()<6 || pass.length()>15){
        //提示长度不正确
        AddTipErr(TipErr::TIP_PWD_ERR,tr("密码长度应为6-15位"));
        return false;
    }
    // 创建一个正则表达式对象，按照上述密码要求
    // 这个正则表达式解释：
    // ^[a-zA-Z0-9!@#$%^&*]{6,15}$ 密码长度至少6，可以是字母、数字和特定的特殊字符
    QRegularExpression regExp("^[a-zA-Z0-9!@#$%^&*.]{6,15}$");
    bool match=regExp.match(pass).hasMatch();
    if(!match){
        //提示字符非法
        AddTipErr(TipErr::TIP_PWD_ERR,tr("不能包含非法字符"));
        return false;
    }
    DelTipErr(TipErr::TIP_PWD_ERR);

    return true;
}

void LoginDialog::AddTipErr(TipErr te, QString tips)
{
    _tip_errs[te]=tips;
    showTip(tips,false);
}

void LoginDialog::DelTipErr(TipErr te)
{
    _tip_errs.remove(te);
    if(_tip_errs.empty()){
        ui->err_tip->clear();
        return;
    }
    showTip(_tip_errs.first(),false);
}

void LoginDialog::showTip(QString str, bool b_ok)
{
    if(b_ok){
        ui->err_tip->setProperty("state","normal");
    }
    else {
        ui->err_tip->setProperty("state","err");
    }
    repolish(ui->err_tip);
    ui->err_tip->setText(str);
}

void LoginDialog::enableBtn(bool enabled)
{
    ui->login_PushButton->setEnabled(enabled);
    ui->register_PushButton->setEnabled(enabled);
}

void LoginDialog::initHttpHandlers()
{
    //注册获取登录回包的逻辑
    _handlers.insert(ReqId::ID_LOGIN_USER,[this](QJsonObject jsonObj){
       int error=jsonObj["error"].toInt();
       if(error!=ErrorCodes::SUCCESS){
           showTip(tr("参数错误"),false);
           enableBtn(true);
           return;
       }
       auto email=jsonObj["email"].toString();

       //发送信号通知tcpMgr发送长连接
       ServerInfo si;
       si.Uid=jsonObj["uid"].toInt();
       si.Host=jsonObj["host"].toString();
       si.Port=jsonObj["port"].toString();
       si.Token=jsonObj["token"].toString();

       _uid=si.Uid;
       _token=si.Token;
       qDebug()<<"email:"<<email<<" uid:"<<si.Uid<<" host:"<<si.Host<<
                 " port:"<<si.Port<<" token:"<<si.Token;
       emit sig_connect_tcp(si);

    });
}

void LoginDialog::initHead()
{
    //加载图片
    QPixmap originalPixmap(":/res/head_1.jpg");
    //设置图片自动缩放
    qDebug()<<originalPixmap.size()<<ui->head_label->size();
    originalPixmap=originalPixmap.scaled(ui->head_label->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
    //创建一个和原始图片相同大小的QPixmap，用于绘制圆角图片
    QPixmap roundedPixmap(originalPixmap.size());
    roundedPixmap.fill(Qt::transparent);//用透明色填充

    QPainter painter(&roundedPixmap);
    painter.setRenderHint(QPainter::Antialiasing);//设置抗锯齿，使圆角更平滑
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    //使用QPainterPath设置圆角
    QPainterPath path;
    path.addRoundedRect(0,0,originalPixmap.width(),originalPixmap.height(),10,10);
    painter.setClipPath(path);
    //将图片绘制到roundedPixmap上
    painter.drawPixmap(0,0,originalPixmap);
    //设置绘制好的圆角图片到Label上
    ui->head_label->setPixmap(roundedPixmap);
}

void LoginDialog::slot_forget_pwd()
{
    qDebug()<<"slot forget pwd";
    emit switchReset();
}

void LoginDialog::slot_login_mod_finish(ReqId id, QString res, ErrorCodes err)
{
    if(err!=ErrorCodes::SUCCESS){
        showTip(tr("网络请求错误"),false);
        return;
    }
    //解析Json字符串，res需转化为QByteArray
    QJsonDocument jsonDoc=QJsonDocument::fromJson(res.toUtf8());
    //json解析错误
    if(jsonDoc.isNull()){
        showTip(tr("json解析错误"),false);
        return;
    }
    //json解析错误
    if(!jsonDoc.isObject()){
        showTip(tr("json解析错误"),false);
        return;
    }

    //调用相对应的逻辑，根据id回调
    _handlers[id](jsonDoc.object());
    return;
}

void LoginDialog::slot_tcp_con_finish(bool bsuccess)
{
    if(bsuccess){  //client和server连接成功后再发送登录请求
        showTip(tr("聊天服务器连接成功，正在登录......"),true);
        QJsonObject jsonObj;
        jsonObj["uid"]=_uid;
        jsonObj["token"]=_token;
        QJsonDocument doc(jsonObj);
        QByteArray json=doc.toJson(QJsonDocument::Indented);
        //发送tcp请求给chat server
        emit TcpMgr::GetInstance()->sig_send_data(ReqId::ID_CHAT_LOGIN,json);
    }
    else{
        showTip(tr("网络异常"),false);
        enableBtn(true);
    }
}

void LoginDialog::slot_login_failed(int)
{

}





void LoginDialog::on_login_PushButton_clicked()
{
    qDebug()<<"login bth clicked";
    if(checkEmailValid()==false){
        return;
    }
    if(checkPwdValid()==false){
        return;
    }
    this->enableBtn(false);
    auto email=ui->email_edit->text();
    auto pwd=ui->password_edit->text();
    //发送http请求登录
   QJsonObject json_obj;
   json_obj["email"]=email;
   json_obj["passwd"]=xorString(pwd);
   HttpMgr::GetInstance()->PostHttpReq(QUrl(gate_url_prefix+"/user_login"),json_obj,ReqId::ID_LOGIN_USER,Modules::LOGINMOD);


}














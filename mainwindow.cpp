#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "tcpmgr.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    _login_dlg=new LoginDialog(this);
    this->setCentralWidget(_login_dlg);//将登录页面设置为主窗口
    _login_dlg->setWindowFlags(Qt::CustomizeWindowHint|Qt::FramelessWindowHint);
    //创建和注册消息连接
    connect(_login_dlg,&LoginDialog::switchRegister,this,&MainWindow::SlotSwitchReg);
    //连接登录界面忘记密码信号
    connect(_login_dlg,&LoginDialog::switchReset,this,&MainWindow::SlotSwitchReset);
    //连接创建聊天界面信号
    connect(TcpMgr::GetInstance().get(),&TcpMgr::sig_switch_chatdlg,this,&MainWindow::SlotSwitchChat);

    //emit TcpMgr::GetInstance()->sig_switch_chatdlg();

}

MainWindow::~MainWindow()
{
    delete ui;
//    if(_login_dlg){
//        delete _login_dlg;
//        _login_dlg=nullptr;
//    }
//    if(_reg_dlg){
//        delete _reg_dlg;
//        _reg_dlg=nullptr;
//    }
}

void MainWindow::SlotSwitchReg()
{
    _reg_dlg=new RegisterDialog(this);
    _reg_dlg->setWindowFlags(Qt::CustomizeWindowHint|Qt::FramelessWindowHint);

    //连接注册界面返回登录信号
    connect(_reg_dlg,&RegisterDialog::sigSwitchLogin,this,&MainWindow::SlotSwitchLogin);

    this->setCentralWidget(_reg_dlg);
    if(!_login_dlg->isHidden()){
        _login_dlg->hide();
    }
    if(_reg_dlg->isHidden()){
        _reg_dlg->show();
    }
}

void MainWindow::SlotSwitchLogin()
{
    _login_dlg=new LoginDialog(this);
    this->setCentralWidget(_login_dlg);//将登录页面设置为主窗口
    _login_dlg->setWindowFlags(Qt::CustomizeWindowHint|Qt::FramelessWindowHint);

    _reg_dlg->hide();
    _login_dlg->show();
    //创建和注册消息连接
    connect(_login_dlg,&LoginDialog::switchRegister,this,&MainWindow::SlotSwitchReg);
    //连接登录界面忘记密码信号
    connect(_login_dlg,&LoginDialog::switchReset,this,&MainWindow::SlotSwitchReset);


}

void MainWindow::SlotSwitchReset()
{
    //创建忘记密码界面，并且设置为主界面的中心部件
    _reset_dlg=new ResetDialog(this);
    _reset_dlg->setWindowFlags(Qt::CustomizeWindowHint|Qt::FramelessWindowHint);
    this->setCentralWidget(_reset_dlg);

    _login_dlg->hide();
    _reset_dlg->show();

    //注册返回登录信号和槽函数
    connect(_reset_dlg,&ResetDialog::switchLogin,this,&MainWindow::SlotSwitchLoginFromReset);
}

void MainWindow::SlotSwitchLoginFromReset()
{
    _login_dlg=new LoginDialog(this);
    this->setCentralWidget(_login_dlg);
    _login_dlg->setWindowFlags(Qt::CustomizeWindowHint|Qt::FramelessWindowHint);

    _reset_dlg->hide();
    _login_dlg->show();
    //创建和注册消息连接
    connect(_login_dlg,&LoginDialog::switchRegister,this,&MainWindow::SlotSwitchReg);
    //连接登录界面忘记密码信号
    connect(_login_dlg,&LoginDialog::switchReset,this,&MainWindow::SlotSwitchReset);


}

void MainWindow::SlotSwitchChat()
{
    _chat_dlg=new ChatDialog(this);
    this->setCentralWidget(_chat_dlg);
    _chat_dlg->setWindowFlags(Qt::CustomizeWindowHint|Qt::FramelessWindowHint);

    _login_dlg->hide();
    _chat_dlg->show();

}


#include "tcpmgr.h"
#include <QJsonDocument>
#include <QJsonObject>
#include "usermgr.h"

TcpMgr::~TcpMgr()
{

}

TcpMgr::TcpMgr():_host(""),_port(0),_b_recv_pending(false),_message_id(0),_message_len(0)
{

    //连接成功
    connect(&_socket,&QTcpSocket::connected,this,[&]{
        qDebug()<<"success connected server";
        //连接服务器成功后发出信号
        emit sig_con_success(true);
    });

    //连接服务器过程中出现异常情况
    connect(&_socket,static_cast<void(QTcpSocket::*)(QTcpSocket::SocketError)>(&QTcpSocket::error),this,[&](QTcpSocket::SocketError socketError){
        qDebug()<<"Error:"<<_socket.errorString();
        switch(socketError){
            case QTcpSocket::ConnectionRefusedError:
                qDebug()<<"Connection Refused";
                emit sig_con_success(false);
                break;
            case QTcpSocket::RemoteHostClosedError:
                qDebug()<<"Remote Host Closed";
                emit sig_con_success(false);
                break;
            case QTcpSocket::HostNotFoundError:
                qDebug()<<"Host Not Found";
                emit sig_con_success(false);
                break;
            case QTcpSocket::SocketTimeoutError:
                qDebug()<<"Socket Timeout";
                break;
            case QTcpSocket::NetworkError:
                qDebug()<<"Network Error";
                emit sig_con_success(false);
                break;
            default:
                qDebug()<<"Other Error";
                emit sig_con_success(false);
                break;
        }
    });

    //断开连接
    connect(&_socket,&QTcpSocket::disconnected,this,[&]{
       qDebug()<<"Disconnected from server";
    });

    connect(&_socket,&QTcpSocket::readyRead,this,[&]{
        //当有数据可读时，把数据读出放到——buffer中
       _buffer.append(_socket.readAll());
       QDataStream stream(&_buffer,QIODevice::ReadOnly);
       stream.setVersion(QDataStream::Qt_5_0);

       forever{
           if(!_b_recv_pending){    //头部id和length未解析
               //先解析头部
               if(_buffer.size()<static_cast<int>(sizeof(quint16)*2)){
                   return;//头部信息不够，等收全
               }
               //预读消息id和消息长度，但不从缓冲区中移除
               stream>>_message_id>>_message_len;
               //将buffer的前四个字节移除
               _buffer=_buffer.mid(sizeof(quint16)*2);
               //输出读取的消息id和消息长度
               qDebug()<<"message id:"<<_message_id<<" , message length:"<<_message_len;
           }

           //buffer中剩余长度是否满足消息体长度，不满足则继续等待
           if(_buffer.size()<_message_len){
               _b_recv_pending=true;
               return;
           }
           _b_recv_pending=false;
           //读取消息体
           QByteArray messageBody=_buffer.mid(0,_message_len);
           qDebug()<<"receive body is:"<<messageBody;
           _buffer=_buffer.mid(_message_len);
            handleMsg(ReqId(_message_id),_message_len,messageBody);
       }
    });
    //注册发送消息
    connect(this,&TcpMgr::sig_send_data,this,&TcpMgr::slot_send_data);
    //注册消息
    initHandlers();
}

void TcpMgr::initHandlers()
{
    _handlers.insert(ReqId::ID_CHAT_LOGIN_RSP,[this](ReqId id,int len,QByteArray data){
        Q_UNUSED(len);
        qDebug()<<"handle id is:"<<id;
        qDebug()<<"handle data is:"<<data;
        //将QByteArray转化成QJsonDocument
        QJsonDocument jsonDoc=QJsonDocument::fromJson(data);
        //检查转化是否成功
        if(jsonDoc.isNull()){
            qDebug()<<"Failed to create QJsonDocument";
            return;
        }
        QJsonObject jsonObj=jsonDoc.object();
        if(!jsonObj.contains("error")){
            int err=ErrorCodes::ERR_JSON;
            qDebug()<<"Login Failed,err is Json Parse err:"<<err;
            emit sig_login_failed(err);
            return;
        }
        int err=jsonObj["error"].toInt();
        if(err!=ErrorCodes::SUCCESS){
            qDebug()<<"Login Failed,err is Json Parse err:"<<err;
            emit sig_login_failed(err);
            return;
        }
        auto uid = jsonObj["uid"].toInt();
        auto name = jsonObj["name"].toString();
        auto nick = jsonObj["nick"].toString();
        auto icon = jsonObj["icon"].toString();
        auto sex = jsonObj["sex"].toInt();
        auto desc = jsonObj["desc"].toString();
        auto user_info = std::make_shared<UserInfo>(uid, name, nick, icon, sex,"",desc);

        UserMgr::GetInstance()->SetUserInfo(user_info);
        UserMgr::GetInstance()->SetToken(jsonObj["token"].toString());
        if(jsonObj.contains("apply_list")){
                    UserMgr::GetInstance()->AppendApplyList(jsonObj["apply_list"].toArray());
                }
        emit sig_switch_chatdlg();
    });

    _handlers.insert(ID_SEARCH_USER_RSP,[this](ReqId id ,int len,QByteArray data){
        Q_UNUSED(len);
        qDebug()<<"handle id is:"<<id;
        qDebug()<<"handle data is:"<<data;
        //将QByteArray转化成QJsonDocument
        QJsonDocument jsonDoc=QJsonDocument::fromJson(data);
        //检查转化是否成功
        if(jsonDoc.isNull()){
            qDebug()<<"Failed to create QJsonDocument";
            return;
        }

        QJsonObject jsonObj=jsonDoc.object();
        if(!jsonObj.contains("error")){
            int err=ErrorCodes::ERR_JSON;
            qDebug()<<"Search User Failed,err is Json Parse err:"<<err;
            emit sig_user_search(nullptr);
            return;
        }

        int err=jsonObj["error"].toInt();
        if(err!=ErrorCodes::SUCCESS){
            qDebug()<<"Search User Failed,err is Json Parse err:"<<err;
            emit sig_user_search(nullptr);
            return;
        }

        auto search_info=std::make_shared<SearchInfo>(jsonObj["uid"].toInt(),jsonObj["name"].toString(),
                jsonObj["nick"].toString(),jsonObj["desc"].toString(),jsonObj["sex"].toInt(),
                jsonObj["icon"].toString());
        emit sig_user_search(search_info);
    });

    _handlers.insert(ID_ADD_FRIEND_RSP,[this](ReqId id ,int len,QByteArray data){
        Q_UNUSED(len);
        qDebug()<<"handle id is:"<<id;
        qDebug()<<"handle data is:"<<data;
        //将QByteArray转化成QJsonDocument
        QJsonDocument jsonDoc=QJsonDocument::fromJson(data);
        //检查转化是否成功
        if(jsonDoc.isNull()){
            qDebug()<<"Failed to create QJsonDocument";
            return;
        }

        QJsonObject jsonObj=jsonDoc.object();
        if(!jsonObj.contains("error")){
            int err=ErrorCodes::ERR_JSON;
            qDebug()<<"Add Friend Rsp Failed,err is Json Parse err:"<<err;
            return;
        }

        int err=jsonObj["error"].toInt();
        if(err!=ErrorCodes::SUCCESS){
            qDebug()<<"Add Friend Rsp Failed,err is Json Parse err:"<<err;
            return;
        }
        qDebug()<<"Add Friend Rsp Success";
    });

    _handlers.insert(ID_NOTIFY_ADD_FRIEND_REQ,[this](ReqId id ,int len,QByteArray data){
        Q_UNUSED(len);
        qDebug()<<"handle id is:"<<id;
        qDebug()<<"handle data is:"<<data;
        //将QByteArray转化成QJsonDocument
        QJsonDocument jsonDoc=QJsonDocument::fromJson(data);
        //检查转化是否成功
        if(jsonDoc.isNull()){
            qDebug()<<"Failed to create QJsonDocument";
            return;
        }

        QJsonObject jsonObj=jsonDoc.object();
        if(!jsonObj.contains("error")){
            int err=ErrorCodes::ERR_JSON;
            qDebug()<<"ID_NOTIFY_ADD_FRIEND_REQ Failed,err is Json Parse err:"<<err;
            return;
        }

        int err=jsonObj["error"].toInt();
        if(err!=ErrorCodes::SUCCESS){
            qDebug()<<"ID_NOTIFY_ADD_FRIEND_REQ Failed,err is Json Parse err:"<<err;
            return;
        }

        int from_uid=jsonObj["applyuid"].toInt();
        QString name=jsonObj["name"].toString();
        QString desc=jsonObj["desc"].toString();
        QString icon=jsonObj["icon"].toString();
        QString nick=jsonObj["nick"].toString();
        int sex=jsonObj["sex"].toInt();

        auto apply_info=std::make_shared<AddFriendApply>(from_uid,name,desc,icon,nick,sex);

        emit sig_friend_apply(apply_info);

        qDebug()<<"ID_NOTIFY_ADD_FRIEND_REQ Success";
    });
}

void TcpMgr::handleMsg(ReqId id, int len, QByteArray data)
{
    auto find_iter=_handlers.find(id);
    if(find_iter==_handlers.end()){
        qDebug()<<"handleMsg not find id:"<<id;
        return;
    }
    find_iter.value()(id,len,data);
}

void TcpMgr::slot_tcp_connect(ServerInfo si)
{
    qDebug()<<"receive tcp connect signal";
    qDebug()<<"Connecting to server";
    _host=si.Host;
    _port=static_cast<uint16_t>(si.Port.toUInt());
    _socket.connectToHost(_host,_port);
}

void TcpMgr::slot_send_data(ReqId reqId, QByteArray data)
{
    uint16_t id=reqId;
    quint16 dataLen=static_cast<quint16>(data.size());
    QByteArray block;
    QDataStream out(&block,QIODevice::WriteOnly);
    //设置数据流使用网络字节序
    out.setByteOrder(QDataStream::BigEndian);
    //写入id和length
    out<<id<<dataLen;
    block.append(data);
    //发送数据
    _socket.write(block);

}

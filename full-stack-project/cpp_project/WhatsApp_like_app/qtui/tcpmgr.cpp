#include "tcpmgr.h"
#include "usermgr.h"
#include <QAbstractSocket>
#include <QJsonDocument>
#include "userdata.h"
#include <QJsonArray>
#include <QThread>


TcpMgr::TcpMgr() {
    RegisterMetaType();
    initHandlers();
    //slot_init();
    // connect(&_socket,&QTcpSocket::connected,this,[this](){
    //     emit this->sig_con_success(true);
    // });
    // connect(&_socket,&QTcpSocket::readyRead,[&](){
    //     _buffer.append(_socket.readAll());
    //     QDataStream stream(&_buffer,QIODevice::ReadOnly);
    //     stream.setVersion(QDataStream::Qt_5_0);
    //     forever{
    //         if(!_b_recv_pending){
    //             if(_buffer.size()<static_cast<int>(sizeof(quint16)*2)){
    //                 return;
    //             }
    //             stream>>_message_id>>_message_len;
    //             _buffer=_buffer.mid(static_cast<int>(sizeof(quint16)*2));
    //             qDebug()<<"Message id is "<<_message_id<<" .Length is "<<_message_len;
    //         }

    //         if(_buffer.size()<_message_len){
    //             _b_recv_pending=true;
    //             return;
    //         }
    //         _b_recv_pending=false;
    //         QByteArray message=_buffer.mid(0,_message_len);
    //         qDebug()<<"Receive message body is "<<message;
    //         _buffer=_buffer.mid(_message_len);
    //         HandleMessage(ReqId(_message_id),_message_len,message);
    //     }
    // });

    // QObject::connect(&_socket, QOverload<QAbstractSocket::SocketError>::of(&QTcpSocket::errorOccurred), [&](QAbstractSocket::SocketError socketError) {
    //        Q_UNUSED(socketError)
    //       qDebug() << "Socket Error:" << _socket.errorString();
    //     });

    // connect(&_socket , &QTcpSocket::disconnected,[this](){
    //     qDebug()<<"Socket disconnected";
    // });
    // connect(this,&TcpMgr::sig_send_data,this,&TcpMgr::slot_send_data);
    // initHandlers();

}

void TcpMgr::initHandlers()
{
    _handlers.insert(ReqId::ID_CHAT_LOGIN_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Login failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }
        qDebug()<<"Log in successful";
        auto uid = jsonObj["uid"].toInt();
        auto name = jsonObj["name"].toString();
        auto nick = jsonObj["nick"].toString();
        auto icon = jsonObj["icon"].toString();
        auto sex = jsonObj["sex"].toInt();
        auto desc = jsonObj["desc"].toString();
        auto user_info = std::make_shared<UserInfo>(uid, name, nick, desc, sex,"","");
        UserMgr::getInstance()->SetUserInfo(user_info);
        UserMgr::getInstance()->SetToken(jsonObj["token"].toString());

        if(jsonObj.contains("applylist")){
            UserMgr::getInstance()->AppendApplyList(jsonObj["applylist"].toArray());
        }

        if(jsonObj.contains("friend_list")){
            UserMgr::getInstance()->AppendFriendList(jsonObj["friend_list"].toArray());
        }

        emit sig_switch_chat_dlg();
    });

    _handlers.insert(ReqId::ID_NOTIFY_OFF_LINE_REQ,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Nofity message failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }


        auto uid=jsonObj["uid"];
        auto content=jsonObj["content"];
        QString reason = jsonObj.value("reason").toString(
            tr("Your account was logged in from another device.")
            );
        emit sig_offline(reason);
    });

    _handlers.insert(ReqId::ID_SEARCH_USER_RSP, [this](ReqId id, quint16 len, QByteArray message) {
        Q_UNUSED(len);
        QJsonDocument jsonDoc = QJsonDocument::fromJson(message);
        if (jsonDoc.isNull() || !jsonDoc.isObject()) {
            emit sig_user_search(nullptr);
            return;
        }

        QJsonObject jsonObj = jsonDoc.object();
        if (jsonObj["error"].toInt() != static_cast<int>(ErrorCode::SUCCESS)) {
            emit sig_user_search(nullptr);
            return;
        }

        // 明确提取为强类型变量，防止 ASCII 转换
        int uid = jsonObj["uid"].toVariant().toInt();
        QString name = jsonObj["name"].toString();
        QString nick = jsonObj["nick"].toString();
        QString desc = jsonObj["desc"].toString();
        int sex = jsonObj["sex"].toVariant().toInt();
        QString icon = jsonObj["icon"].toString();

        // 按统一顺序传入：(uid, name, nick, desc, sex, icon)
        auto search_info = std::make_shared<SearchInfo>(uid, name, nick, desc, sex, icon);
        qDebug() << "After create SearchInfo UID:"
                 << search_info->_uid;
        emit sig_user_search(search_info);
    });

    _handlers.insert(ReqId::ID_ADD_FRIEND_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Json object is null , return error";
            return;
        }
        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Add Friend failed. Error is "<<static_cast<int>(error);
            //emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            //emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }

        qDebug()<<"Add friend req success";

    });

    _handlers.insert(ReqId::ID_NOTIFY_ADD_FRIEND_REQ,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Json object is null , return error";
            return;
        }
        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Notify add Friend failed. Error is "<<static_cast<int>(error);
            //emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            //emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }

        QString name=jsonObj["name"].toString();
        int uid=jsonObj["applyuid"].toInt();
        QString icon=jsonObj["icon"].toString();
        QString desc=jsonObj["desc"].toString();
        int sex=jsonObj["sex"].toInt();
        QString nick=jsonObj["nick"].toString();
        std::shared_ptr<AddFriendApply> req_user=std::make_shared<AddFriendApply>(uid,name,desc,icon,nick,sex);
        qDebug() << "🔔 Friend Apply Received from UID:" << req_user->_from_uid << ", Name:" << name;
        //UserMgr::getInstance()->AddFriend(req_user);
        // 3. 发射信号通知 UI 层
        emit sig_friend_apply(req_user);

        qDebug() << "✅ Notify Add friend req success";

    });

    _handlers.insert(ReqId::ID_NOTIFY_AUTH_FRIEND_REQ,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Notify auth friend failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }
        qDebug()<<"Authen friend successful";
        auto from_uid = jsonObj["fromuid"].toInt();
        auto name = jsonObj["name"].toString();
        auto nick = jsonObj["nick"].toString();
        auto icon = jsonObj["icon"].toString();
        auto sex = jsonObj["sex"].toInt();
        auto thread_id=jsonObj["thread_id"].toInt();
        auto authInfo=std::make_shared<AuthInfo>(from_uid,name,nick,icon,sex,thread_id);

        if (jsonObj.contains("chat_datas") && jsonObj["chat_datas"].isArray()) {
            QJsonArray chatArray = jsonObj["chat_datas"].toArray();
            for (const auto& itemVal : chatArray) {
                QJsonObject chatObj = itemVal.toObject();
                int msg_id      = chatObj["msg_id"].toInt();
                int sender_id   = chatObj["sender"].toInt();
                QString content = chatObj["msg_content"].toString();
                int status      = chatObj.contains("status") ? chatObj["status"].toInt() : 1;
                QString timeStr = QTime::currentTime().toString("hh:mm AP");

                auto msg = std::make_shared<TextChatData>(
                    msg_id,
                    thread_id,
                    ChatFormType::PRIVATE,
                    content,
                    sender_id,
                    status,
                    timeStr
                    );
                authInfo->_chat_datas.push_back(msg);
            }
        }

        UserMgr::getInstance()->AddFriend(authInfo);
        emit sig_add_auth_friend(authInfo);
        qDebug()<<"Auth info for user friend id:"<<authInfo->_uid<<"received a reply\n";
    });

    _handlers.insert(ReqId::ID_AUTH_FRIEND_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Auth friend failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }
        qDebug()<<"Authen friend successful";
        auto uid = jsonObj["uid"].toInt();
        auto name = jsonObj["name"].toString();
        auto nick = jsonObj["nickname"].toString();
        auto icon = jsonObj["icon"].toString();
        auto sex = jsonObj["sex"].toInt();
        auto thread_id=jsonObj["thread_id"].toInt();
        auto authInfo=std::make_shared<AuthRsp>(uid,name,nick,icon,sex,thread_id);

        if (jsonObj.contains("chat_datas") && jsonObj["chat_datas"].isArray()) {
            QJsonArray chatArray = jsonObj["chat_datas"].toArray();
            for (const auto& itemVal : chatArray) {
                QJsonObject chatObj = itemVal.toObject();
                int msg_id      = chatObj["msg_id"].toInt();
                int sender_id   = chatObj["sender"].toInt();
                QString content = chatObj["msg_content"].toString();
                int status      = chatObj.contains("status") ? chatObj["status"].toInt() : 1;

                QString timeStr = QTime::currentTime().toString("hh:mm AP");

                // 构造多态消息对象存入 authInfo->_chat_datas
                auto msg = std::make_shared<TextChatData>(
                    msg_id,
                    thread_id,
                    ChatFormType::PRIVATE,
                    content,
                    sender_id,
                    status,
                    timeStr
                    );
                authInfo->_chat_datas.push_back(msg);
            }
        }

        UserMgr::getInstance()->AddFriend(authInfo);
        emit sig_auth_rsp(authInfo);

        qDebug()<<"Auth friend success";
    });

    _handlers.insert(ReqId::ID_LOAD_CHAT_MSG_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Load chat msg failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }

        int to_uid = jsonObj["to_uid"].toInt(); // 对应聊天好友的 UID
        int thread_id = jsonObj.contains("thread_id")
                            ? jsonObj["thread_id"].toInt()
                            : UserMgr::getInstance()->GetFriendThreadId(to_uid);
        int next_last_msg_id = jsonObj["last_msg_id"].toInt(); // 服务器返回下一次拉取的起始 msg_id
        QJsonArray msgArray = jsonObj["chat_datas"].toArray();
        std::vector<std::shared_ptr<ChatDataBase>> historyList;
        historyList.reserve(msgArray.size());
        for(const auto& item:msgArray){
            QJsonObject mObj=item.toObject();
            int msg_id      = mObj["msg_id"].toInt();
            int sender_id   = mObj.contains("sender") ? mObj["sender"].toInt() : mObj["from_uid"].toInt();
            int type    = mObj["type"].toInt();
            QString content = mObj["msg_content"].toString();
            QString created_at = mObj["created_at"].toString();
            QString updated_at=mObj["updated_at"].toString();
            int status=mObj["status"].toInt();
            if (created_at.isEmpty()) {
                created_at = QTime::currentTime().toString("hh:mm AP");
            }

            if(type==static_cast<int>(ChatMsgType::FILE)){
                QString filename = mObj["filename"].toString();
                qint64 filesz    = mObj["filesz"].toVariant().toLongLong();
                QString token    = mObj["token"].toString();
                QString md5      = mObj["md5"].toString();

                if (filename.isEmpty() && content.startsWith('{')) {
                    QJsonDocument subDoc = QJsonDocument::fromJson(content.toUtf8());
                    if (!subDoc.isNull() && subDoc.isObject()) {
                        QJsonObject subObj = subDoc.object();
                        filename = subObj["filename"].toString();
                        filesz   = subObj["filesz"].toVariant().toLongLong();
                        token    = subObj["token"].toString();
                        md5      = subObj["md5"].toString();
                    }
                }

                if(filename.isEmpty())filename=content;
                auto filedata=std::make_shared<FileChatData>(msg_id,thread_id,ChatFormType::PRIVATE
                                                               ,filename, filesz, token, md5, sender_id, 1, created_at);
                historyList.push_back(filedata);
            }
            else{
                if(created_at!=updated_at && !updated_at.isEmpty()){
                    created_at=updated_at;
                }
                auto text_data=std::make_shared<TextChatData>(msg_id, thread_id, ChatFormType::PRIVATE, content, sender_id, 1, created_at);
                historyList.push_back(text_data);
            }
        }

        emit sig_load_history_finish(thread_id, historyList, next_last_msg_id);


    });

    _handlers.insert(ReqId::ID_TEXT_CHAT_MSG_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Chat msg failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();

        QString uniqueID=jsonObj["unique_id"].isString()?jsonObj["unique_id"].toString()
                                                           : QString::number(jsonObj["unique_id"].toInt());
        int real_msg_id=jsonObj["msg_id"].toInt();
        int thread_id=jsonObj["thread_id"].toInt();

        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_text_chat_msg_fail(uniqueID);
            return;
        }

        emit sig_text_chat_msg_rsp(uniqueID,real_msg_id,thread_id);

        qDebug()<<"Chat message sent successfully";


    });

    _handlers.insert(ReqId::ID_NOTIFY_TEXT_CHAT_MSG_REQ,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Nofity message failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }

        int from_uid = jsonObj["from_uid"].toInt();
        int to_uid   = jsonObj["to_uid"].toInt();

        // 仅接收目标是当前登录用户的消息（群聊时可扩展忽略此检查）
        if (UserMgr::getInstance()->GetUid() != to_uid) {
            return;
        }

        int thread_id   = jsonObj.contains("thread_id")
                            ? jsonObj["thread_id"].toInt()
                            : UserMgr::getInstance()->GetFriendThreadId(from_uid);
        QString defaultTime=jsonObj["time"].toString();
        if (defaultTime.isEmpty()) {
            defaultTime = QTime::currentTime().toString("hh:mm AP");
        }

        QString type    = jsonObj["type"].toString("text");
        QString content = jsonObj["content"].toString();
        QString timeStr = jsonObj["time"].toString();
        if (timeStr.isEmpty()) {
            timeStr = QTime::currentTime().toString("hh:mm AP");
        }


        QJsonArray msgArray;
        if (jsonObj.contains("text_array") && jsonObj["text_array"].isArray()) {
            msgArray = jsonObj["text_array"].toArray();
        } else if (jsonObj.contains("text") && jsonObj["text"].isArray()) {
            msgArray = jsonObj["text"].toArray();
        } else {
            // 兼容单条扁平包
            msgArray.append(jsonObj);
        }

        for (const auto& itemVal : msgArray) {
            QJsonObject itemObj = itemVal.toObject();
            int msg_id = itemObj["msg_id"].toInt();
            //QString type = itemObj["type"].toString("text");
            QString content = itemObj["content"].toString();
            QString timeStr = itemObj.contains("time") ? itemObj["time"].toString() : defaultTime;

            std::shared_ptr<ChatDataBase> chat_msg = nullptr;
            bool isFile = false;
            if (itemObj["type"].isDouble()) {
                isFile = (itemObj["type"].toInt() == static_cast<int>(ChatMsgType::FILE));
            } else {
                isFile = (itemObj["type"].toString().toLower() == "file");
            }

            if (isFile) {
                QString filename = itemObj["filename"].toString();
                qint64 filesz    = itemObj["filesz"].toVariant().toLongLong();
                QString token    = itemObj["token"].toString();
                QString md5      = itemObj["md5"].toString();

                // 若外层没有独立字段，解析 content 内包含的 JSON 字符串
                if (filename.isEmpty() && content.startsWith('{')) {
                    QJsonDocument subDoc = QJsonDocument::fromJson(content.toUtf8());
                    if (!subDoc.isNull() && subDoc.isObject()) {
                        QJsonObject subObj = subDoc.object();
                        filename = subObj["filename"].toString();
                        filesz   = subObj["filesz"].toVariant().toLongLong();
                        token    = subObj["token"].toString();
                        md5      = subObj["md5"].toString();
                    }
                }
                if (filename.isEmpty()) filename = content;

                chat_msg = std::make_shared<FileChatData>(
                    msg_id, thread_id, ChatFormType::PRIVATE, filename, filesz, token, md5, from_uid, 1, timeStr
                    );
            } else {
                chat_msg = std::make_shared<TextChatData>(
                    msg_id, thread_id, ChatFormType::PRIVATE, content, from_uid, 1, timeStr
                    );
            }

            // 以基类多态指针发射信号
            if (chat_msg) {
                emit sig_text_chat_msg(chat_msg);
            }
        }
    });

    _handlers.insert(ReqId::ID_SEND_FILE_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Nofity message failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }

        int from_uid=jsonObj["from_uid"].toInt();
        int to_uid=jsonObj["to_uid"].toInt();
        auto file=FileToken::fromJson(jsonObj);
        auto filemsg=std::make_shared<FileToken>(file);

        emit sig_upload_file(filemsg);
    });

    _handlers.insert(ReqId::ID_DOWNLOAD_FILE_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Nofity message failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }


        auto file=FileToken::fromJson(jsonObj);
        auto filemsg=std::make_shared<FileToken>(file);

        emit sig_download_file_rsp(filemsg);
    });

    _handlers.insert(ReqId::ID_HEARTBEAT_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Login failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get In HeartBeat";
            return;
        }



        cout<<"Receive heartbeat message response";
    });

    _handlers.insert(ReqId::ID_LOAD_CHAT_THREAD_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Nofity message failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }


        auto threads=jsonObj["threads"].toArray();
        vector<std::shared_ptr<ChatThreadInfo>> chat;
        for(const QJsonValue& t:threads){
            auto thread=std::make_shared<ChatThreadInfo>();
            thread->_thread_id=t["thread_id"].toInt();
            thread->_type=t["type"].toString();
            thread->_user1_id=t["uid_1"].toInt();
            thread->_user2_id=t["uid_2"].toInt();
            chat.push_back(thread);
        }

        bool next_page=jsonObj["load_more"].toBool();
        int next_id=jsonObj["last_thread_id"].toInt();

        emit sig_load_chat_thread(next_page,next_id,chat);
    });

    _handlers.insert(ReqId::ID_CREATE_PRIVATE_CHAT_RSP,[this](ReqId id,quint16 len,QByteArray message){
        Q_UNUSED(len);
        qDebug()<<"Handle id is "<<static_cast<int>(id)<<" and data is "<<message;
        QJsonDocument jsonDoc=QJsonDocument::fromJson(message);
        QJsonObject jsonObj=jsonDoc.object();
        if(jsonDoc.isNull()){
            qDebug()<<"Error in Reading Messsage";
            emit sig_login_failed(ErrorCode::Err_JSON);
            return;
        }


        if(!jsonObj.contains("error")){
            ErrorCode error=ErrorCode::Err_JSON;
            qDebug()<<"Nofity message failed. Error is "<<static_cast<int>(error);
            emit sig_login_failed(error);
            return ;
        }
        int error=jsonObj["error"].toInt();
        if(static_cast<ErrorCode>(error)!=ErrorCode::SUCCESS){
            qDebug()<<"Error message Get";
            emit sig_login_failed(static_cast<ErrorCode>(error));
            return;
        }

        int user1_id=jsonObj["uid"].toInt();
        int user2_id=jsonObj["other_uid"].toInt();
        int thread_id=jsonObj["thread_id"].toInt();

        emit sig_create_private_chat(user1_id,user2_id,thread_id);
    });



}

void TcpMgr::HandleMessage(ReqId id, int len, QByteArray data)
{
    auto find_iter=_handlers.find(id);
    if(find_iter==_handlers.end()){
        qDebug()<<"Error in finding handlers id "<<static_cast<int>(id);
        return;
    }
    find_iter.value()(id,len,data);

}

void TcpMgr::RegisterMetaType()
{
    qRegisterMetaType<ReqId>("ReqId");
    qRegisterMetaType<Serverinfo>("Serverinfo");
    qRegisterMetaType<FileToken>("FileToken");
    qRegisterMetaType<ChatThreadInfo>("ChatThreadInfo");
    qRegisterMetaType<SearchInfo>("SearchInfo");
    qRegisterMetaType<AuthInfo>("AuthInfo");
    qRegisterMetaType<AuthRsp>("AuthRsp");
    qRegisterMetaType<FriendInfo>("FriendInfo");
    qRegisterMetaType<UserInfo>("UserInfo");
    qRegisterMetaType<AddFriendApply>("AddFriendApply");
    qRegisterMetaType<ApplyInfo>("ApplyInfo");

    // ----------------------------------------------------
    // 2. std::shared_ptr 智能指针注册 (跨线程安全传输)
    // ----------------------------------------------------
    qRegisterMetaType<std::shared_ptr<SearchInfo>>("std::shared_ptr<SearchInfo>");
    qRegisterMetaType<std::shared_ptr<AuthInfo>>("std::shared_ptr<AuthInfo>");
    qRegisterMetaType<std::shared_ptr<AuthRsp>>("std::shared_ptr<AuthRsp>");
    qRegisterMetaType<std::shared_ptr<FriendInfo>>("std::shared_ptr<FriendInfo>");
    qRegisterMetaType<std::shared_ptr<UserInfo>>("std::shared_ptr<UserInfo>");
    qRegisterMetaType<std::shared_ptr<AddFriendApply>>("std::shared_ptr<AddFriendApply>");
    qRegisterMetaType<std::shared_ptr<ApplyInfo>>("std::shared_ptr<ApplyInfo>");

    // 消息基类与派生类指针
    qRegisterMetaType<std::shared_ptr<ChatDataBase>>("std::shared_ptr<ChatDataBase>");
    qRegisterMetaType<std::shared_ptr<TextChatData>>("std::shared_ptr<TextChatData>");
    qRegisterMetaType<std::shared_ptr<FileChatData>>("std::shared_ptr<FileChatData>");
    qRegisterMetaType<std::shared_ptr<ChatThreadData>>("std::shared_ptr<ChatThreadData>");

    // ----------------------------------------------------
    // 3. 容器类型注册 (批量消息/列表拉取)
    // ----------------------------------------------------
    qRegisterMetaType<std::vector<std::shared_ptr<TextChatData>>>("std::vector<std::shared_ptr<TextChatData>>");
    qRegisterMetaType<std::vector<std::shared_ptr<ChatThreadInfo>>>("std::vector<std::shared_ptr<ChatThreadInfo>>");
    qRegisterMetaType<std::vector<std::shared_ptr<ChatDataBase>>>("std::vector<std::shared_ptr<ChatDataBase>>");
}

void TcpMgr::CloseConnection()
{
    if (_socket) {
        if (_socket->isOpen()) {
            _socket->close();
        }
        _socket->deleteLater();
        _socket = nullptr;
    }

}

std::vector<std::shared_ptr<ApplyInfo> > TcpMgr::GetApplyList()
{
    return _apply_list;
}

void TcpMgr::slot_tcp_connect(Serverinfo si) {
    _host = si.host;
    _port = static_cast<uint16_t>(si.port.toUInt());

    if (_socket) {
        if (_socket->state() == QAbstractSocket::ConnectedState) {
            _socket->disconnectFromHost();
        }
        _socket->connectToHost(_host, _port);
    }
}

void TcpMgr::slot_send_data(ReqId Reqid, QByteArray databytes) {
    if (!_socket || _socket->state() != QAbstractSocket::ConnectedState) {
        qWarning() << "Socket is null or not connected, data packet dropped!";
        return;
    }

    quint16 id = static_cast<quint16>(Reqid);
    quint16 len = static_cast<quint16>(databytes.size());

    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out.setByteOrder(QDataStream::BigEndian);


    out << id << len;
    block.append(databytes);

    if(_sending){
        _send_queue.enqueue(block);
        return;
    }

    _current_block=block;
    _bytes_sent=0;
    _sending=true;

    qint64 written=_socket->write(block);
    qDebug() << "TcpMgr send data size:" << _current_block.size()
             << ", initial write() returned:" << written;
}

TcpMgr::~TcpMgr(){
    qDebug()<<"TCPMGR destruct";
}

void TcpMgr::slot_init()
{
    // 必须在 slot_init (子线程中) 创建 QTcpSocket，确保 Socket 的 owner 是子线程！
    if (!_socket) {
        _socket = new QTcpSocket(this);

        connect(_socket, &QTcpSocket::readyRead, this, &TcpMgr::slot_ready_read);
        connect(_socket, &QTcpSocket::disconnected, this, &TcpMgr::slot_disconnected);

        connect(_socket,&QTcpSocket::bytesWritten,this,&TcpMgr::slot_byte_written);
        connect(_socket, &QTcpSocket::connected, this, [this]() {
            qDebug() << "TCP Server Connected successfully in thread:" << QThread::currentThread();
            emit sig_con_success(true);
        });
    }
}

void TcpMgr::slot_ready_read() {
    if (!_socket) return;

    // 1. 读取所有已有字节追加到本地缓冲区
    _buffer.append(_socket->readAll());

    // 2. 循环拆包处理粘包
    while (true) {
        // (1) 若不在等待半包状态，尝试解析 4 字节的包头 (ReqId + Length)
        if (!_b_recv_pending) {
            if (_buffer.size() < static_cast<int>(sizeof(quint16) * 2)) {
                return; // 字节不足以组成包头，退出等待下一次 readyRead
            }

            QDataStream stream(&_buffer, QIODevice::ReadOnly);
            stream.setByteOrder(QDataStream::BigEndian);

            // 读取包头信息
            stream >> _message_id >> _message_len;

            // 切除已被读取的 4 字节包头
            _buffer = _buffer.mid(static_cast<int>(sizeof(quint16) * 2));
        }

        // (2) 检查剩余缓冲区是否足够容纳完整的包体 Body
        if (_buffer.size() < _message_len) {
            _b_recv_pending = true; // 标记处于等待剩余 Body 数据的半包状态
            return;
        }

        // (3) 已成功收集到完整包体，恢复标志并提取 Body
        _b_recv_pending = false;
        QByteArray message = _buffer.left(_message_len);

        // 剪掉已提取的 Body 字节
        _buffer = _buffer.mid(_message_len);

        // (4) 派发数据包给业务 Handler 响应
        HandleMessage(static_cast<ReqId>(_message_id), _message_len, message);
    }
}

void TcpMgr::slot_disconnected() {
    qWarning() << "TCP Server disconnected from thread:" << QThread::currentThread();

    // 清空未处理完的缓冲区与半包标志
    _buffer.clear();
    _b_recv_pending = false;

    _send_queue.clear();
    _sending=false;
    _bytes_sent=0;
    _current_block.clear();

    // 发射断线信号，让 UI 线程弹窗或切回登录页面
    emit sig_offline(tr("Connection with server was lost."));
}

void TcpMgr::slot_byte_written(qint64 bytes)
{
    if(!_sending)return;

    _bytes_sent+=bytes;

    if(_bytes_sent< _current_block.size()){
        qint64 written=_socket->write(_current_block.mid(_bytes_sent));\
            return;
    }

    if(!_send_queue.isEmpty()){
        _current_block=_send_queue.dequeue();
        _bytes_sent=0;
        _sending=true;
        _socket->write(_current_block);
    }
    else{
        _current_block.clear();
        _bytes_sent=0;
        _sending=false;
    }


}

TcpThread::TcpThread()
{
    _tcp_thread=new QThread();
    auto tcp_mgr = TcpMgr::getInstance();

    // 2. 将 Worker 移入工作线程
    tcp_mgr->moveToThread(_tcp_thread);

    // 3. 线程启动时，在子线程中触发 TcpMgr 的初始化 (如 connectToHost, 创建 QTcpSocket)
    QObject::connect(_tcp_thread, &QThread::started, tcp_mgr.get(), &TcpMgr::slot_init);

    // 4. 线程结束时，自动优雅清理资源
    QObject::connect(_tcp_thread, &QThread::finished, _tcp_thread, &QObject::deleteLater);

    // 5. 启动事件循环
    _tcp_thread->start();
}

TcpThread::~TcpThread(){
    _tcp_thread->quit();
    _tcp_thread->wait();
}

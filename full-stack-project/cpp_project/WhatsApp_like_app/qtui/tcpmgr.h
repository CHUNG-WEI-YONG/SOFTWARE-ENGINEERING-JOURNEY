#ifndef TCPMGR_H
#define TCPMGR_H
#include "global.h"
#include <QTcpSocket>
#include "singleton.h"
#include <functional>
#include <QObject>
#include "userdata.h"
#include <vector>
#include "authfriend.h"
#include <QQueue>

class TcpThread: public std::enable_shared_from_this<TcpThread>{
public:
    TcpThread();
    ~TcpThread();

private:
    QThread *_tcp_thread;
};

class TcpMgr:public QObject , public Singleton<TcpMgr>, public std::enable_shared_from_this<TcpMgr>
{
    Q_OBJECT
public:
    ~TcpMgr();
    std::vector<std::shared_ptr<ApplyInfo>> GetApplyList();
    void CloseConnection();
private:
    TcpMgr();
    friend Singleton<TcpMgr>;
    void initHandlers();
    void HandleMessage(ReqId d,int len,QByteArray data);
    void RegisterMetaType();
    QTcpSocket *_socket{nullptr};
    QString _host;
    uint16_t _port;
    QByteArray _buffer;
    bool _b_recv_pending;
    quint16 _message_id;
    quint16 _message_len;
    QMap<ReqId,std::function<void(ReqId d,int len,QByteArray data)>>_handlers;
    std::vector<std::shared_ptr<ApplyInfo>> _apply_list;
    QQueue<QByteArray> _send_queue;
    //正在发送的包
    QByteArray  _current_block;
    //当前已发送的字节数
    qint64        _bytes_sent;
    //是否正在发送
    bool _sending;


public slots:
    void slot_tcp_connect(Serverinfo);
    void slot_send_data(ReqId id, QByteArray data);
    void slot_init();
    void slot_ready_read();
    void slot_disconnected();
    void slot_byte_written(qint64 byte);

signals:
    void sig_con_success(bool bsuccess=true);
    void sig_send_data(ReqId id ,QByteArray data);
    void sig_switch_chat_dlg();
    void login_failed(int);
    void sig_login_failed(ErrorCode err);
    void sig_user_search(std::shared_ptr<SearchInfo> );
    void sig_add_auth_friend(std::shared_ptr<AuthInfo>);
    void sig_auth_rsp(std::shared_ptr<AuthRsp>);
    void sig_friend_apply(std::shared_ptr<AddFriendApply>);
    void sig_load_history_finish(int thread_id,const std::vector<std::shared_ptr<ChatDataBase>>& historyList,int next_last_msg_id);
    void sig_text_chat_msg(std::shared_ptr<ChatDataBase>);
    void sig_upload_file(std::shared_ptr<FileToken>);
    void sig_download_file_rsp(std::shared_ptr<FileToken>);
    void sig_offline(const QString& content);
    void sig_load_chat_thread(bool next_page,int last_thread_id,std::vector<std::shared_ptr<ChatThreadInfo>> chat);
    void sig_create_private_chat(int user1_id,int user2_id,int thread_id);
    void sig_text_chat_msg_rsp(QString uniqueID,int real_msg_id,int thread_id);
    void sig_text_chat_msg_fail(QString uniqueId);


};

#endif // TCPMGR_H

#ifndef CHATSERVICE_H
#define CHATSERVICE_H

#include <muduo/net/TcpConnection.h>
#include <unordered_map>
#include <functional>
#include "json.hpp"

using json = nlohmann::json;
using namespace muduo;
using namespace muduo::net;

/*回调函数类型  
const TcpConnectionPtr&：客户端的连接对象
json&：客户端发送的消息数据
Timestamp：消息到达的时间
*/ 
using MsgHandler = std::function<void(const TcpConnectionPtr&, json&, Timestamp)>;

// 提供业务服务
class ChatService
{
public:
    static ChatService* instance();

    // 登录业务
    void loginHandler(const TcpConnectionPtr&, json&, Timestamp);
    // 注册业务
    void registerHandler(const TcpConnectionPtr&, json&, Timestamp);

    // 获取对应消息的处理器
    MsgHandler getHandler(int msgid);

private:
    // 单例模式
    ChatService();
    ChatService(const ChatService&) = delete;
    ChatService& operator=(const ChatService&) = delete;

    // 存储消息id和其对应的业务处理方法
    std::unordered_map<int, MsgHandler> _msgHandlerMap;
};

#endif
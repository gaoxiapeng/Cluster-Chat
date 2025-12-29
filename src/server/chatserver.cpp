#include "chatserver.hpp"
#include "chatservice.hpp"
#include "json.hpp"
#include <functional>
#include <string>
#include <iostream>

using namespace std;
using namespace placeholders;
using json = nlohmann::json;

ChatServer::ChatServer(EventLoop* loop,
    const InetAddress& listenAddr,
    const string& nameArg)
    : _server(loop, listenAddr, nameArg), _loop(loop)
{
    // 绑定连接事件的回调
    _server.setConnectionCallback(std::bind(&ChatServer::onConnection, this, _1));
    // 绑定读写事件的回调
    _server.setMessageCallback(std::bind(&ChatServer::onMessage, this, _1, _2, _3));
    // I/O线程+工作线程池
    _server.setThreadNum(4);
}

void ChatServer::start()
{
    _server.start();
}

void ChatServer::onConnection(const TcpConnectionPtr &conn) 
{
    if(!conn->connected()) {
        conn->shutdown();
    }
}

void ChatServer::onMessage(const TcpConnectionPtr &conn,
                            Buffer *buffer,
                            Timestamp time)
{
    string buf = buffer->retrieveAllAsString();
    // 数据反序列化
    json js = json::parse(buf);

    // 解耦网络模块和业务模块
    // js["msgid"].get<int>()：将msgid转成int
    auto msgHandler = ChatService::instance()->getHandler(js["msgid"].get<int>());
    // 执行相应业务处理
    msgHandler(conn, js, time);
}
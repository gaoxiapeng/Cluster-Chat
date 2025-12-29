#ifndef CHATSERVER_H
#define CHATSERVER_H

#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<functional>
#include<string>

using namespace muduo::net;
using namespace muduo;

// 利用muduo提供网络服务
class ChatServer
{
public:
    ChatServer(EventLoop* loop,
            const InetAddress& listenAddr,
            const string& nameArg);

    void start();

private:
    void onConnection(const TcpConnectionPtr&);

    void onMessage(const TcpConnectionPtr&,
                            Buffer*,
                            Timestamp);

    TcpServer _server;
    EventLoop* _loop;
};

#endif
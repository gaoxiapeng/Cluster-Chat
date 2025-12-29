/*
moduo网络库给用户提供了两个主要的类
TcpServer：用于编写服务器程序
TcpClient：用于编写客户端程序

网络I/O代码
业务代码：用户的连接和断开， 用户的可读写
*/

#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<functional>
#include<iostream>
#include<string>
using namespace std;

/*基于muduo网络库开发服务器
1、组合TcpServer对象
2、创建EventLoop事件循环对象的指针 也就是epoll
3、明确TcpServer构造函数需要什么参数，输出ChatServer构造函数
4、注册处理连接和读写的回调函数
5、设置合适的服务端线程数量，muduo库会自己分配I/O线程和worker线程
*/
class ChatServer
{
public:
    ChatServer(muduo::net::EventLoop* loop,  // 事件循环
            const muduo::net::InetAddress& listenAddr,  // IP+port
            const string& nameArg)    // 服务器名称
        :_server(loop, listenAddr, nameArg) ,_loop(loop)
    {
        // 给服务器注册用户连接的创建和断开回调
        _server.setConnectionCallback(bind(&ChatServer::onConnection, this, std::placeholders::_1));

        // 给服务器注册用户读写事件回调
        _server.setMessageCallback(bind(&ChatServer::onMessage, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    
        // 设置服务器端的线程数量  1个I/O线程，三个worker线程 
        _server.setThreadNum(4);
    }

    // 开启事件循环
    void start() {
        _server.start();
    }

private:
    // 专门处理用户的连接和断开  
    void onConnection(const muduo::net::TcpConnectionPtr &conn) {
        if(conn->connected()) {
            cout<<conn->peerAddress().toIpPort() << "->" <<conn->localAddress().toIpPort() << "online" << endl;
        }
        else {
            cout<<conn->peerAddress().toIpPort() << "->" <<conn->localAddress().toIpPort() << "offline" << endl;
            conn->shutdown();   // close(fd)
            //c_loop->quit();
        }
    }
    // 专门处理用户的读写事件
    void onMessage(const muduo::net::TcpConnectionPtr &conn, // 连接
                             muduo::net::Buffer *buffer,       // 缓冲区
                             muduo::Timestamp time)          // 接收到数据的时间信息
    {
        string buf = buffer->retrieveAllAsString();
        cout<<"recv data:"<< buf << "time: " << time.toString() <<endl;
        conn->send(buf);
    }

    muduo::net::TcpServer _server;  // #1
    muduo::net::EventLoop *_loop;   // #2 指向事件循环对象的指针
};

int main() {
    muduo::net::EventLoop loop;
    muduo::net::InetAddress addr("127.0.0.1", 6000);
    ChatServer server(&loop, addr, "ChatServer");

    server.start();
    loop.loop();    // epoll_wait以阻塞方式等待新用户连接，已连接用户的读写事件

    return 0;
}
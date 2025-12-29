#include "chatservice.hpp"
#include "public.hpp"
#include <muduo/base/Logging.h>
#include <string>
#include <vector>

using namespace std;
using namespace placeholders;

ChatService::ChatService()
{
    // 对各类消息处理方法的注册
    _msgHandlerMap.insert({LOGIN_MSG, std::bind(&ChatService::loginHandler, this, _1, _2, _3)});
    _msgHandlerMap.insert({REGISTER_MSG, std::bind(&ChatService::registerHandler, this, _1, _2, _3)});
}

// 单例模式实现
ChatService* ChatService::instance()
{
    static ChatService service;
    return &service;
}

// 获取对应消息的处理器
MsgHandler ChatService::getHandler(int msgid)
{
    // 找不到对应处理器
    auto it = _msgHandlerMap.find(msgid);
    if(it == _msgHandlerMap.end())
    {
        return [=](const TcpConnectionPtr &conn, json &js, Timestamp) {
            LOG_ERROR << "msgid= " << msgid << "can not find";
        };
    }
    else 
    {
        return _msgHandlerMap[msgid];
    }
}

// ORM框架：业务层操作对象，数据层封装了数据库所有操作

// 登录业务
void ChatService::loginHandler(const TcpConnectionPtr&, json&, Timestamp)
{
    LOG_INFO << "do login service";
}
// 注册业务
void ChatService::registerHandler(const TcpConnectionPtr&, json&, Timestamp)
{
    LOG_INFO << "do register service";
}


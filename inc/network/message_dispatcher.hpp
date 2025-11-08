#pragma once

#include <functional>
#include <unordered_map>
#include <string>
#include "message.hpp"

namespace FEITENG
{
    // 避免循环依赖
    class Session;
    using SessionPtr = std::shared_ptr<Session>;

    class MessageDispatcher
    {
    public:
        using Handler = std::function<void(SessionPtr, const Message&)>;

        void registerHandler(const std::string& cmd, Handler handler)
        {
            handlers[cmd] = std::move(handler);
        }

        void dispatch(SessionPtr session, const Message& msg)
        {
            if(!msg.getData().contains("cmd"))
            {
                // TODO: 处理无法解析的数据
                return;
            }
            std::string cmd = msg.getData()["cmd"].get<std::string>();
            auto it = handlers.find(cmd);
            if(it != handlers.end())
            {
                it->second(std::move(session), msg);
            }
        }

    private:
        std::unordered_map<std::string, Handler> handlers;
    };
} // namespace FEITENG

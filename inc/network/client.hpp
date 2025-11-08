#pragma once

#include "asio.hpp"
#include "session.hpp"
#include "message.hpp"
#include "message_dispatcher.hpp"

namespace FEITENG
{
    class Client
    {
    public:
        Client(asio::io_context& io_ctx, const std::string& host, short port):
            io_context(io_ctx),
            host(host),
            port(port)
        { }

        void connect()
        {
            asio::ip::tcp::resolver resolver(io_context);
            auto endpoints = resolver.resolve(host, std::to_string(port));
            asio::ip::tcp::socket socket(io_context);
            asio::connect(socket, endpoints);

            session_ptr = std::make_shared<Session>(std::move(socket), dispatcher);
            session_ptr->start();
        }

        void sendMessage(const Message& msg)
        {
            if(session_ptr)
            {
                session_ptr->sendMessage(msg);
            }
        }

        void registerHandler(const std::string& cmd, MessageDispatcher::Handler handler)
        {
            dispatcher.registerHandler(cmd, std::move(handler));
        }

    private:
        asio::io_context& io_context;
        std::string host;
        short port;
        Session::Ptr session_ptr;
        MessageDispatcher dispatcher;
    };
} // namespace FEITENG

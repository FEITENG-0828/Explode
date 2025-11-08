#pragma once

#include "asio.hpp"
#include "room_manager.hpp"
#include "session.hpp"
#include "message.hpp"
#include "message_dispatcher.hpp"

namespace FEITENG
{
    class Server
    {
    public:
        Server(asio::io_context& io_ctx, short port):
            io_context(io_ctx),
            acceptor(io_ctx, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
        { }

        void start()
        {
            doAccept();
        }

        void registerHandler(const std::string& cmd, MessageDispatcher::Handler handler)
        {
            dispatcher.registerHandler(cmd, std::move(handler));
        }

        RoomManager& getRoomManager()
        {
            return room_manager;
        }

    private:
        asio::io_context& io_context;
        asio::ip::tcp::acceptor acceptor;
        RoomManager room_manager;
        MessageDispatcher dispatcher;

        void doAccept()
        {
            acceptor.async_accept(
                [this](std::error_code ec, asio::ip::tcp::socket socket)
                {
                    if(!ec)
                    {
                        auto session_ptr = std::make_shared<Session>(std::move(socket), dispatcher);
                        session_ptr->start();
                    }
                    doAccept();
                });
        }
    };
} // namespace FEITENG

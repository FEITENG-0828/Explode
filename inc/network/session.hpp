#pragma once

#include <deque>
#include <functional>
#include <memory>
#include <string>
#include "asio.hpp"
#include "message.hpp"
#include "message_dispatcher.hpp"

namespace FEITENG
{
    class Session: public std::enable_shared_from_this<Session>
    {
    public:
        using Ptr = std::shared_ptr<Session>;

        Session(asio::ip::tcp::socket socket, MessageDispatcher& dispatcher):
            socket(std::move(socket)),
            dispatcher(dispatcher)
        { }

        void start()
        {
            doRead();
        }

        void sendMessage(const Message& msg)
        {
            auto self = shared_from_this();
            asio::post(socket.get_executor(),
                [self, msg_str = msg.toStr()]() mutable
                {
                    bool write_in_progress = !self->write_queue.empty();
                    self->write_queue.push_back(std::move(msg_str));
                    if(!write_in_progress)
                    {
                        self->doWrite();
                    }
                });
        }

    private:
        asio::ip::tcp::socket socket;
        std::string read_buffer;
        std::deque<std::string> write_queue;
        MessageDispatcher& dispatcher;

        void doRead()
        {
            auto self = shared_from_this();
            asio::async_read_until(socket, asio::dynamic_buffer(read_buffer), '\n',
                [self](std::error_code ec, std::size_t bytes_transferred)
                {
                    if(ec)
                    {
                        // TODO: 处理连接断开
                        return;
                    }

                    std::size_t pos = 0;
                    while((pos = self->read_buffer.find('\n')) != std::string::npos)
                    {
                        std::string line = self->read_buffer.substr(0, pos);
                        self->read_buffer.erase(0, pos + 1);

                        if(!line.empty())
                        {
                            Message msg = Message::fromStr(line);
                            self->dispatcher.dispatch(self, msg);
                        }
                    }

                    self->doRead();
                });
        }

        void doWrite()
        {
            auto self = shared_from_this();
            asio::async_write(socket, asio::buffer(write_queue.front()),
                [self](std::error_code ec, std::size_t /*bytes_transferred*/)
                {
                    if(ec)
                    {
                        // TODO: 处理连接断开
                        return;
                    }
                    self->write_queue.pop_front();
                    if(!self->write_queue.empty())
                    {
                        self->doWrite();
                    }
                });
        }
    };
} // namespace FEITENG

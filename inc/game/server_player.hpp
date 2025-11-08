#pragma once

#include <memory>
#include "session.hpp"

namespace FEITENG
{
    class ServerPlayer
    {
    public:
        using Ptr = std::shared_ptr<ServerPlayer>;

        enum class State
        {
            ALIVE,
            SPECTATOR
        };

        ServerPlayer(Session::Ptr session_ptr, const Json& info):
            session_ptr(std::move(session_ptr)),
            state(State::SPECTATOR),
            name(info["name"].get<std::string>()),
            color(info["color"].get<std::string>())
        { }

        void sendMsg(const Message& msg)
        {
            if(session_ptr)
            {
                session_ptr->sendMessage(msg);
            }
        }

        State getState() const
        {
            return state;
        }

        void setState(State new_state)
        {
            state = new_state;
        }

        bool isAlive() const
        {
            return state == State::ALIVE;
        }

        const std::string& getName() const
        {
            return name;
        }

        const std::string& getColor() const
        {
            return color;
        }

        Json encodeInfo() const
        {
            return {
                {  "name",  name },
                { "color", color }
            };
        }

    private:
        Session::Ptr session_ptr;
        State state;
        std::string name;
        std::string color;
    };
} // namespace FEITENG

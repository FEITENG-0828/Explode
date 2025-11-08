#pragma once

#include <memory>
#include <string>
#include <unordered_set>
#include "session.hpp"

namespace FEITENG
{
    class Room
    {
    public:
        using Ptr = std::shared_ptr<Room>;

        explicit Room(std::string name): name(std::move(name))
        { }

        void addSession(Session::Ptr session_ptr)
        {
            sessions.insert(std::move(session_ptr));
        }

        void removeSession(Session::Ptr session_ptr)
        {
            sessions.erase(session_ptr);
        }

        void broadcastMessage(const Message& msg)
        {
            for(auto& s: sessions)
            {
                s->sendMessage(msg);
            }
        }

        std::size_t getSessionCount() const
        {
            return sessions.size();
        }

    private:
        std::string name;
        std::unordered_set<Session::Ptr> sessions;
    };
} // namespace FEITENG

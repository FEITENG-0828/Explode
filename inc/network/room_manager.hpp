#pragma once

#include <string>
#include <unordered_map>
#include <memory>
#include "room.hpp"

namespace FEITENG
{
    class RoomManager
    {
    public:
        Room::Ptr createRoom(const std::string& room_name)
        {
            auto room_ptr = std::make_shared<Room>(room_name);
            rooms[room_name] = room_ptr;
            return room_ptr;
        }

        Room::Ptr getRoom(const std::string& room_name)
        {
            auto it = rooms.find(room_name);
            if(it != rooms.end())
            {
                return it->second;
            }
            return nullptr;
        }

        void removeSessionFromRoom(Session::Ptr session_ptr)
        {
            for(auto it = rooms.begin(); it != rooms.end();)
            {
                it->second->removeSession(session_ptr);
                if(it->second->getSessionCount() == 0)
                {
                    it = rooms.erase(it);
                }
                else
                {
                    ++it;
                }
            }
        }

    private:
        std::unordered_map<std::string, Room::Ptr> rooms;
    };
} // namespace FEITENG

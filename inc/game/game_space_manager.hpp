#pragma once

#include <utility>
#include "room_manager.hpp"
#include "server_player.hpp"
#include "game_space.hpp"

namespace FEITENG
{
    class GameSpaceManager
    {
    public:
        static GameSpaceManager& getInstance()
        {
            static GameSpaceManager instance;
            return instance;
        }

        void setRoomManager(RoomManager& rm)
        {
            rooms_ptr = &rm;
        }

        std::pair<GameSpace::Ptr, ServerPlayer::Ptr> createGameSpace(
            FEITENG::Session::Ptr s, const std::string& room_name, const Json& player_info)
        {
            auto player_ptr = std::make_shared<ServerPlayer>(s, player_info);
            auto space_ptr = std::make_shared<GameSpace>(player_ptr);
            game_spaces[room_name] = space_ptr;

            auto room_ptr = rooms_ptr->createRoom(room_name);
            room_ptr->addSession(s);

            return { space_ptr, player_ptr };
        }

        GameSpace::Ptr getGameSpace(const std::string& room_name)
        {
            auto it = game_spaces.find(room_name);
            if(it != game_spaces.end())
            {
                return it->second;
            }
            return nullptr;
        }

    private:
        RoomManager* rooms_ptr = nullptr;
        std::unordered_map<std::string, GameSpace::Ptr> game_spaces;

        GameSpaceManager() = default;
        ~GameSpaceManager() = default;

        GameSpaceManager(const GameSpaceManager&) = delete;
        GameSpaceManager(GameSpaceManager&&) = delete;
        GameSpaceManager& operator=(const GameSpaceManager&) = delete;
        GameSpaceManager& operator=(GameSpaceManager&&) = delete;
    };
} // namespace FEITENG

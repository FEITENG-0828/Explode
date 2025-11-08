#pragma once

#include <unordered_set>
#include "json.hpp"
#include "console_render.hpp"

namespace FEITENG
{
    class GameClient
    {
    private:
        struct PlayerInfo
        {
            std::string name;
            std::string color;

            bool operator==(const PlayerInfo& other) const
            {
                return name == other.name && color == other.color;
            }

            struct Hash
            {
                std::size_t operator()(const PlayerInfo& pi) const
                {
                    std::size_t h1 = std::hash<std::string>{}(pi.name);
                    std::size_t h2 = std::hash<std::string>{}(pi.color);
                    return h1 ^ (h2 << 1);
                }
            };

            static PlayerInfo fromJson(const Json& info)
            {
                return PlayerInfo{ info["name"].get<std::string>(), info["color"].get<std::string>() };
            }

            Json toJson() const
            {
                return {
                    {  "name",  name },
                    { "color", color }
                };
            }
        };

    public:
        const std::string& getSelfName() const
        {
            return self_info.name;
        }

        void setSelfName(const std::string& name)
        {
            self_info.name = name;
        }

        void setSelfColor(const std::string& color)
        {
            self_info.color = color;
        }

        const std::string& getRoom() const
        {
            return room_name;
        }

        void setRoom(const std::string& name)
        {
            room_name = name;
        }

        void setBoardSize(short r, short c)
        {
            rows = r;
            columns = c;
        }

        Json encodeSelfInfo() const
        {
            return self_info.toJson();
        }

        void addPlayerInfo(const Json& info)
        {
            player_info_set.insert(PlayerInfo::fromJson(info));
        }

        void printChooseColorPrompt() const
        {
            ConsoleRender::printChooseColorPrompt();
        }

        void printPlayer(const std::string& name, bool enable_you) const
        {
            if(enable_you && name == self_info.name)
            {
                ConsoleRender::printPlayer("You", self_info.color);
            }
            else
            {
                auto it = std::find_if(player_info_set.begin(),
                    player_info_set.end(),
                    [&name](const PlayerInfo& pi)
                    {
                        return pi.name == name;
                    });
                if(it != player_info_set.end())
                {
                    ConsoleRender::printPlayer(it->name, it->color);
                }
                else
                {
                    std::cout << name;
                }
            }
        }

        void printBoard(const Json& board_json) const
        {
            static std::unordered_map<std::string, std::string> color_map = [this]()
            {
                std::unordered_map<std::string, std::string> map;
                map[""] = "gray";
                for(const auto& info: player_info_set)
                {
                    map[info.name] = info.color;
                }
                return map;
            }();

            std::cout << "Current board:" << std::endl;
            for(const auto& row: board_json)
            {
                for(const auto& block: row)
                {
                    ConsoleRender::printBlock(color_map[block["owner"].get<std::string>()],
                        block["filled_slots"].get<short>(),
                        block["max_slots"].get<short>());
                }
                std::cout << std::endl;
            }
        }

        std::pair<short, short> getPlayerInput() const
        {
            std::cout << "It's your turn! Enter your move (row column): ";
            short row, column;
            std::cin >> row >> column;
            while(row < 1 || row > rows || column < 1 || column > columns)
            {
                std::cout << "Invalid move. Please enter again (row column): ";
                std::cin >> row >> column;
            }
            return { row - 1, column - 1 };
        }

    private:
        std::string room_name;
        short rows, columns;
        PlayerInfo self_info;
        std::unordered_set<PlayerInfo, PlayerInfo::Hash> player_info_set;
    };
} // namespace FEITENG

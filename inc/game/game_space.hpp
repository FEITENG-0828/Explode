#pragma once

#include "board.hpp"

namespace FEITENG
{
    class GameSpace
    {
    public:
        using Ptr = std::shared_ptr<GameSpace>;

        explicit GameSpace(ServerPlayer::Ptr ptr): owner_ptr(std::move(ptr)), round(1)
        {
            addPlayer(owner_ptr);
        }

        bool addPlayer(ServerPlayer::Ptr player_ptr)
        {
            return players.insert(player_ptr).second;
        }

        void broadcastMsg(const Message& msg)
        {
            for(auto& player_ptr: players)
            {
                player_ptr->sendMsg(msg);
            }
        }

        void broadcastMsgExcept(const Message& msg, PlayerSet except_players)
        {
            for(auto& player_ptr: players)
            {
                if(except_players.find(player_ptr) == except_players.end())
                {
                    player_ptr->sendMsg(msg);
                }
            }
        }

        Json encodeAllPlayerInfo() const
        {
            Json json = Json::array();
            for(const auto& player_ptr: players)
            {
                json.push_back(player_ptr->encodeInfo());
            }
            return json;
        }

        void startGame(short rows, short columns)
        {
            board = Board(rows, columns);
            for(auto& player_ptr: players)
            {
                player_ptr->setState(ServerPlayer::State::ALIVE);
            }
            broadcastMsg(Message({
                {     "cmd", "game_started" },
                {    "rows",           rows },
                { "columns",        columns }
            }));
            broadcastMsg(Message({
                {  "cmd",           "board" },
                { "data", encodeBoardView() }
            }));
            broadcastMsg(Message({
                {   "cmd", "round_info" },
                { "round",        round }
            }));
            current_player_it = players.begin();
            broadcastMsg(Message({
                { "cmd",                  "input_prompt" },
                { "who", (*current_player_it)->getName() }
            }));
        }

        void handleInput(short row, short column)
        {
            board.chargeBlock(*current_player_it, row, column);
            broadcastMsg(Message({
                {  "cmd",           "board" },
                { "data", encodeBoardView() }
            }));
            while(board.explodeOnce())
            {
                auto [winner_ptr, new_spectators] = board.checkPlayerStates(players);
                broadcastMsg(Message({
                    {  "cmd",           "board" },
                    { "data", encodeBoardView() }
                }));
                for(auto& spectator_ptr: new_spectators)
                {
                    // FIXME: 有时会把存活玩家广播出去
                    broadcastMsg(Message({
                        { "cmd",      "player_eliminated" },
                        { "who", spectator_ptr->getName() }
                    }));
                }
                if(winner_ptr)
                {
                    broadcastMsg(Message({
                        {    "cmd",          "game_ended" },
                        { "winner", winner_ptr->getName() }
                    }));
                    return;
                }
            }

            do
            {
                ++current_player_it;
            } while(current_player_it != players.end() && !(*current_player_it)->isAlive());
            if(current_player_it == players.end())
            {
                current_player_it = players.begin();
                ++round;
                broadcastMsg(Message({
                    {   "cmd", "round_info" },
                    { "round",        round }
                }));
            }
            broadcastMsg(Message({
                { "cmd",                  "input_prompt" },
                { "who", (*current_player_it)->getName() }
            }));
        }

    private:
        ServerPlayer::Ptr owner_ptr;
        PlayerSet players;
        Board board;
        PlayerSet::iterator current_player_it;
        int round;

        Json encodeBoardView()
        {
            Json board_json = Json::array();
            auto board_view = board.getView();
            for(short r = 0; r < board_view.size(); ++r)
            {
                Json row_json = Json::array();
                for(short c = 0; c < board_view[r].size(); ++c)
                {
                    const auto& block_view = board_view[r][c];
                    row_json.push_back({
                        {        "owner",   block_view.owner_name },
                        { "filled_slots", block_view.filled_slots },
                        {    "max_slots",    block_view.max_slots }
                    });
                }
                board_json.push_back(row_json);
            }
            return board_json;
        }
    };
} // namespace FEITENG

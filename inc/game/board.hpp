#pragma once

#include "block.hpp"

namespace FEITENG
{
    using PlayerSet = std::unordered_set<ServerPlayer::Ptr>;

    class Board
    {
    public:
        using View = std::vector<std::vector<Block::View>>;

        Board(): Board(3, 3)
        { }

        Board(short rows, short columns): rows(rows), columns(columns)
        {
            board.resize(rows, std::vector<Block::Ptr>(columns));

            forEachBlock(
                [this](Block::Ptr& block_ptr, short row, short column)
                {
                    int neighbour_cnt = 0;
                    if(row > 0)
                    {
                        ++neighbour_cnt;
                    }
                    if(row < this->rows - 1)
                    {
                        ++neighbour_cnt;
                    }
                    if(column > 0)
                    {
                        ++neighbour_cnt;
                    }
                    if(column < this->columns - 1)
                    {
                        ++neighbour_cnt;
                    }

                    block_ptr = std::make_shared<Block>(neighbour_cnt);
                });

            forEachBlock(
                [this](Block::Ptr& block_ptr, short row, short column)
                {
                    if(row > 0)
                    {
                        block_ptr->addNeighbour(this->board[row - 1][column]);
                    }
                    if(row < this->rows - 1)
                    {
                        block_ptr->addNeighbour(this->board[row + 1][column]);
                    }
                    if(column > 0)
                    {
                        block_ptr->addNeighbour(this->board[row][column - 1]);
                    }
                    if(column < this->columns - 1)
                    {
                        block_ptr->addNeighbour(this->board[row][column + 1]);
                    }
                });
        }

        bool chargeBlock(ServerPlayer::Ptr player_ptr, short row, short column)
        {
            bool success = false;
            if(row >= 0 && row < rows && column >= 0 && column < columns)
            {
                success = board[row][column]->chargeByOperation(player_ptr);
            }
            return success;
        }

        bool explodeOnce()
        {
            bool success = false;
            forEachBlock(
                [&success](Block::Ptr& block_ptr, short, short)
                {
                    success |= block_ptr->explode();
                });
            forEachBlock(
                [](Block::Ptr& block_ptr, short, short)
                {
                    block_ptr->carryOutSchedule();
                });
            return success;
        }

        std::pair<ServerPlayer::Ptr, PlayerSet> checkPlayerStates(const PlayerSet& players)
        {
            PlayerSet previous_alive_players;
            for(auto& player_ptr: players)
            {
                if(player_ptr->isAlive())
                {
                    previous_alive_players.insert(player_ptr);
                }
            }

            PlayerSet current_alive_players;
            forEachBlock(
                [&current_alive_players](const Block::Ptr& block_ptr, short, short)
                {
                    auto owner_ptr = block_ptr->getOwner();
                    if(owner_ptr)
                    {
                        current_alive_players.insert(owner_ptr);
                    }
                });

            PlayerSet new_spectators;
            std::set_difference(previous_alive_players.begin(),
                previous_alive_players.end(),
                current_alive_players.begin(),
                current_alive_players.end(),
                std::inserter(new_spectators, new_spectators.end()));
            for(auto& spectator_ptr: new_spectators)
            {
                spectator_ptr->setState(ServerPlayer::State::SPECTATOR);
            }

            if(current_alive_players.size() == 1)
            {
                return { *current_alive_players.begin(), new_spectators };
            }
            else
            {
                return { nullptr, new_spectators };
            }
        }

        View getView() const
        {
            View view;
            view.resize(rows, std::vector<Block::View>(columns));
            forEachBlock(
                [&view](const Block::Ptr& block_ptr, short row, short column)
                {
                    view[row][column] = block_ptr->getView();
                });
            return view;
        }

    private:
        short rows, columns;
        std::vector<std::vector<Block::Ptr>> board;

        template<typename Func> void forEachBlock(Func&& func) const
        {
            for(short i = 0; i < rows; ++i)
            {
                for(short j = 0; j < columns; ++j)
                {
                    func(board[i][j], i, j);
                }
            }
        }

        template<typename Func> void forEachBlock(Func&& func)
        {
            for(short i = 0; i < rows; ++i)
            {
                for(short j = 0; j < columns; ++j)
                {
                    func(board[i][j], i, j);
                }
            }
        }
    };
} // namespace FEITENG

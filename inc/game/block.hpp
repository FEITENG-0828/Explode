#pragma once

#include <vector>
#include "server_player.hpp"

namespace FEITENG
{
    class Block
    {
    public:
        using Ptr = std::shared_ptr<Block>;

        struct View
        {
            std::string owner_name;
            short filled_slots, max_slots;
        };

        explicit Block(short max_slots): filled_slots(0), max_slots(max_slots), scheduled_charges(0)
        { }

        void addNeighbour(Block::Ptr neighbour_ptr)
        {
            if(neighbour_ptr)
            {
                neighbours.push_back(std::move(neighbour_ptr));
            }
        }

        bool areSlotsFull() const
        {
            return filled_slots >= max_slots;
        }

        ServerPlayer::Ptr getOwner() const
        {
            return owner_ptr;
        }

        bool chargeByOperation(ServerPlayer::Ptr player_ptr)
        {
            bool success = false;
            if(owner_ptr == nullptr || owner_ptr == player_ptr)
            {
                owner_ptr = std::move(player_ptr);
                if(!areSlotsFull())
                {
                    ++filled_slots;
                    success = true;
                }
            }
            return success;
        }

        bool explode()
        {
            bool success = false;
            if(areSlotsFull())
            {
                filled_slots = 0;
                for(auto& neighbour: neighbours)
                {
                    neighbour->addScheduledCharge(owner_ptr);
                }
                owner_ptr = nullptr;
                success = true;
            }
            return success;
        }

        void carryOutSchedule()
        {
            for(int i = 1; i <= scheduled_charges; ++i)
            {
                chargeByExplosion(cached_new_owner_ptr);
            }
            scheduled_charges = 0;
        }

        View getView() const
        {
            View view;
            if(owner_ptr)
            {
                view.owner_name = owner_ptr->getName();
            }
            else
            {
                view.owner_name = "";
            }
            view.filled_slots = filled_slots;
            view.max_slots = max_slots;
            return view;
        }

    private:
        ServerPlayer::Ptr owner_ptr, cached_new_owner_ptr;
        short filled_slots, max_slots;
        std::vector<Block::Ptr> neighbours;
        short scheduled_charges;

        void addScheduledCharge(ServerPlayer::Ptr new_owner_ptr)
        {
            cached_new_owner_ptr = std::move(new_owner_ptr);
            ++scheduled_charges;
        }

        void chargeByExplosion(ServerPlayer::Ptr new_owner_ptr)
        {
            owner_ptr = std::move(new_owner_ptr);
            ++filled_slots;
        }
    };
} // namespace FEITENG

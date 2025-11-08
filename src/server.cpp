#include <iostream>
#include "asio.hpp"
#include "server.hpp"
#include "game_space_manager.hpp"

int main()
{
    try
    {
        int port;
        std::cout << "Server port: ";
        std::cin >> port;

        asio::io_context io;
        FEITENG::Server server(io, port);

        FEITENG::GameSpaceManager& spaces = FEITENG::GameSpaceManager::getInstance();
        spaces.setRoomManager(server.getRoomManager());

        server.registerHandler("create_room",
            [&spaces](FEITENG::Session::Ptr s, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("room_name") || !data.contains("player_info"))
                {
                    return;
                }
                std::string room_name = data["room_name"].get<std::string>();
                FEITENG::Json player_info = data["player_info"];

                auto [space_ptr, player_ptr] = spaces.createGameSpace(s, room_name, player_info);
                player_ptr->sendMsg(FEITENG::Message({
                    { "cmd", "room_created" }
                }));
                space_ptr->broadcastMsg(FEITENG::Message({
                    {         "cmd", "room_joined" },
                    { "player_info",   player_info }
                }));
                std::cout << "Room " << room_name << " created by " << player_ptr->getName() << std::endl;
            });

        server.registerHandler("join_room",
            [&spaces](FEITENG::Session::Ptr s, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("room_name") || !data.contains("player_info"))
                {
                    return;
                }
                std::string room_name = data["room_name"].get<std::string>();
                FEITENG::Json player_info = data["player_info"];

                auto space_ptr = spaces.getGameSpace(room_name);
                if(!space_ptr)
                {
                    return;
                }
                auto player_ptr = std::make_shared<FEITENG::ServerPlayer>(s, player_info);
                space_ptr->addPlayer(player_ptr);
                space_ptr->broadcastMsg(FEITENG::Message({
                    {         "cmd", "room_joined" },
                    { "player_info",   player_info }
                }));
                player_ptr->sendMsg(FEITENG::Message({
                    {  "cmd",               "sync_player_info" },
                    { "data", space_ptr->encodeAllPlayerInfo() }
                }));
                std::cout << player_ptr->getName() << " joined room " << room_name << std::endl;
            });

        server.registerHandler("start_game",
            [&spaces](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                // clang-format off
                if(!data.contains("player_name") || !data.contains("room_name") ||
                    !data.contains("rows") || !data.contains("columns"))
                // clang-format on
                {
                    return;
                }
                std::string player_name = data["player_name"].get<std::string>();
                std::string room_name = data["room_name"].get<std::string>();
                short rows = data["rows"].get<short>();
                short columns = data["columns"].get<short>();

                auto space_ptr = spaces.getGameSpace(room_name);
                if(!space_ptr)
                {
                    return;
                }
                space_ptr->startGame(rows, columns);
                // clang-format off
                std::cout << "Game started in room " << room_name
                    << " with size " << rows << "*" << columns << std::endl;
                // clang-format on
            });

        server.registerHandler("charge",
            [&spaces](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                // clang-format off
                if(!data.contains("player_name") || !data.contains("room_name") ||
                    !data.contains("row") || !data.contains("column"))
                // clang-format on
                {
                    return;
                }
                std::string player_name = data["player_name"].get<std::string>();
                std::string room_name = data["room_name"].get<std::string>();
                short row = data["row"].get<short>();
                short column = data["column"].get<short>();

                auto space_ptr = spaces.getGameSpace(room_name);
                if(!space_ptr)
                {
                    return;
                }
                space_ptr->handleInput(row, column);
                // clang-format off
                std::cout << player_name << " made a move in room " << room_name
                    << ": (" << row << ", " << column << ")" << std::endl;
                // clang-format on
            });

        server.start();
        std::cout << "Server started on port " << port << std::endl;

        std::thread t(
            [&io]()
            {
                io.run();
            });
        t.join();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    int a;
    std::cin >> a;
    return 0;
}

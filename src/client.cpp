#include <iostream>
#include "asio.hpp"
#include "client.hpp"
#include "game_client.hpp"

int main()
{
    try
    {
        FEITENG::GameClient game_client;

        std::string self_name, self_color;
        std::cout << "Enter your name: \n";
        std::cin >> self_name;
        game_client.setSelfName(self_name);
        std::cout << "Choose your color: \n";
        game_client.printChooseColorPrompt();
        std::cout << std::endl;
        std::cin >> self_color;
        game_client.setSelfColor(self_color);

        std::string ip;
        int port;
        std::cout << "Host ip: ";
        std::cin >> ip;
        std::cout << "Host port: ";
        std::cin >> port;
        asio::io_context io;
        FEITENG::Client client(io, ip, port);

        client.registerHandler("room_created",
            [&io, &game_client](FEITENG::Session::Ptr s, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                std::cout << "Room created successfully." << std::endl;
                std::cout << "Enter S when you are ready to start the game." << std::endl;

                std::thread(
                    [s, &io, &game_client]()
                    {
                        char start;
                        std::cin >> start;
                        if(start == 'S' || start == 's')
                        {
                            short rows, columns;
                            std::cout << "Enter map size (rows columns): ";
                            std::cin >> rows >> columns;
                            game_client.setBoardSize(rows, columns);

                            asio::post(io,
                                [s, rows, columns, &game_client]()
                                {
                                    s->sendMessage(FEITENG::Message({
                                        {         "cmd",              "start_game" },
                                        { "player_name", game_client.getSelfName() },
                                        {   "room_name",     game_client.getRoom() },
                                        {        "rows",                      rows },
                                        {     "columns",                   columns }
                                    }));
                                });
                        }
                    })
                    .detach();
            });

        client.registerHandler("room_joined",
            [&game_client](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("player_info"))
                {
                    return;
                }
                FEITENG::Json player_info = data["player_info"];

                game_client.addPlayerInfo(player_info);
                game_client.printPlayer(player_info["name"].get<std::string>(), true);
                std::cout << " joined the room." << std::endl;
            });

        client.registerHandler("sync_player_info",
            [&game_client](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("data"))
                {
                    return;
                }
                FEITENG::Json json = data["data"];

                for(const auto& player_json: json)
                {
                    game_client.addPlayerInfo(player_json);
                }
            });

        client.registerHandler("game_started",
            [&game_client](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("rows") || !data.contains("columns"))
                {
                    return;
                }
                game_client.setBoardSize(data["rows"].get<short>(), data["columns"].get<short>());

                std::cout << "Game started!" << std::endl;
            });

        client.registerHandler("board",
            [&game_client](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("data"))
                {
                    return;
                }
                FEITENG::Json board_json = data["data"];

                game_client.printBoard(board_json);
            });

        client.registerHandler("round_info",
            [](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("round"))
                {
                    return;
                }
                int round = data["round"].get<int>();

                std::cout << "Round " << round << " begins." << std::endl;
            });

        client.registerHandler("input_prompt",
            [&game_client](FEITENG::Session::Ptr s, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("who"))
                {
                    return;
                }
                std::string who = data["who"].get<std::string>();

                if(who == game_client.getSelfName())
                {
                    auto [row, column] = game_client.getPlayerInput();
                    s->sendMessage(FEITENG::Message({
                        {         "cmd",                  "charge" },
                        { "player_name", game_client.getSelfName() },
                        {   "room_name",     game_client.getRoom() },
                        {         "row",                       row },
                        {      "column",                    column }
                    }));
                }
                else
                {
                    std::cout << "Waiting for ";
                    game_client.printPlayer(who, false);
                    std::cout << "'s operation..." << std::endl;
                }
            });

        client.registerHandler("player_eliminated",
            [&game_client](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("who"))
                {
                    return;
                }
                std::string who = data["who"].get<std::string>();

                game_client.printPlayer(who, true);
                std::cout << " have been eliminated." << std::endl;
            });

        client.registerHandler("game_ended",
            [&game_client](FEITENG::Session::Ptr, const FEITENG::Message& msg)
            {
                // std::clog << "Received message: " << msg.getData().dump() << std::endl;
                FEITENG::Json data = msg.getData();
                if(!data.contains("winner"))
                {
                    return;
                }
                std::string winner = data["winner"].get<std::string>();

                std::cout << "Game ended! Winner: ";
                game_client.printPlayer(winner, false);
            });

        std::cout << "Connecting to server..." << std::endl;
        client.connect();
        std::cout << "Successfully connected to server!" << std::endl;

        char choice;
        std::cout << "Create or join room? (C/J): ";
        std::cin >> choice;
        std::string room_name;
        std::cout << "Room name: ";
        std::cin >> room_name;
        game_client.setRoom(room_name);

        if(choice == 'C' || choice == 'c')
        {
            client.sendMessage(FEITENG::Message({
                {         "cmd",                "create_room" },
                {   "room_name",                    room_name },
                { "player_info", game_client.encodeSelfInfo() }
            }));
        }
        else if(choice == 'J' || choice == 'j')
        {
            client.sendMessage(FEITENG::Message({
                {         "cmd",                  "join_room" },
                {   "room_name",                    room_name },
                { "player_info", game_client.encodeSelfInfo() }
            }));
        }

        io.run();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    int a;
    std::cin >> a;
    return 0;
}

// FIXME: 玩家乱序操作

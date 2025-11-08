#pragma once

#include <iostream>
#include "rang.hpp"

namespace FEITENG
{
    class ConsoleRender
    {
    public:
        static void printChooseColorPrompt()
        {
            using namespace rang;
            std::cout << bg::green << fg::gray << style::bold << " green " << style::reset << " ";
            std::cout << bg::red << fg::gray << style::bold << " red " << style::reset << " ";
            std::cout << bg::yellow << fg::gray << style::bold << " yellow " << style::reset << " ";
            std::cout << bg::blue << fg::gray << style::bold << " blue " << style::reset << " ";
            std::cout << bg::magenta << fg::gray << style::bold << " magenta " << style::reset << " ";
            std::cout << bg::cyan << fg::gray << style::bold << " cyan " << style::reset;
        }

        static void printPlayer(const std::string& name, const std::string& color)
        {
            using namespace rang;
            std::cout << setFg(color) << style::bold << name << style::reset;
        }

        static void printBlock(const std::string& color, short filled_slots, short max_slots)
        {
            using namespace rang;
            std::cout << setBg(color) << style::bold << ' ' << filled_slots << '/' << max_slots << ' ' << style::reset;
        }

    private:
        static rang::fg setFg(const std::string& color)
        {
            using namespace rang;
            if(color == "green")
            {
                return fg::green;
            }
            else if(color == "red")
            {
                return fg::red;
            }
            else if(color == "yellow")
            {
                return fg::yellow;
            }
            else if(color == "blue")
            {
                return fg::blue;
            }
            else if(color == "magenta")
            {
                return fg::magenta;
            }
            else if(color == "cyan")
            {
                return fg::cyan;
            }
            else if(color == "gray")
            {
                return fg::gray;
            }
            else
            {
                return fg::reset;
            }
        }

        static rang::bg setBg(const std::string& color)
        {
            using namespace rang;
            if(color == "green")
            {
                return bg::green;
            }
            else if(color == "red")
            {
                return bg::red;
            }
            else if(color == "yellow")
            {
                return bg::yellow;
            }
            else if(color == "blue")
            {
                return bg::blue;
            }
            else if(color == "magenta")
            {
                return bg::magenta;
            }
            else if(color == "cyan")
            {
                return bg::cyan;
            }
            else if(color == "gray")
            {
                return bg::gray;
            }
            else
            {
                return bg::reset;
            }
        }
    };
} // namespace FEITENG

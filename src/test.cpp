#include <iostream>
#include "rang.hpp"

int main()
{
    using namespace rang;

    // Display color selection menu
    std::cout << style::bold << fg::yellow << "Choose your favorite color (enter number):" << style::reset << std::endl;
    std::cout << std::endl;

    // Display color blocks horizontally with gray numbers
    std::cout << bg::red << fg::gray << style::bold << "  1  " << style::reset << "  ";
    std::cout << bg::green << fg::gray << style::bold << "  2  " << style::reset << "  ";
    std::cout << bg::blue << fg::gray << style::bold << "  3  " << style::reset << "  ";
    std::cout << bg::yellow << fg::gray << style::bold << "  4  " << style::reset << "  ";
    std::cout << bg::cyan << fg::gray << style::bold << "  5  " << style::reset << "  ";
    std::cout << bg::magenta << fg::gray << style::bold << "  6  " << style::reset << std::endl;

    std::cout << "  Red  "
              << "  Green  "
              << "  Blue  "
              << "  Yellow  "
              << "  Cyan  "
              << "  Magenta  " << std::endl;
    std::cout << std::endl;

    // Get user choice
    int choice;
    std::cout << "Enter your choice (1-6): ";
    std::cin >> choice;

    // Set the selected color for subsequent output
    auto selectedColor = fg::reset;
    switch(choice)
    {
        case 1:
            selectedColor = fg::red;
            break;
        case 2:
            selectedColor = fg::green;
            break;
        case 3:
            selectedColor = fg::blue;
            break;
        case 4:
            selectedColor = fg::yellow;
            break;
        case 5:
            selectedColor = fg::cyan;
            break;
        case 6:
            selectedColor = fg::magenta;
            break;
        default:
            selectedColor = fg::gray;
    }

    // Clear screen and show confirmation
    std::cout << style::reset << "\033[2J\033[1;1H";
    std::cout << style::bold << fg::green << "Color selected!" << style::reset << std::endl;
    std::cout << std::endl;

    // Use the selected color for subsequent output
    std::cout << selectedColor << style::bold << "=== Your Output in Selected Color ===" << style::reset << std::endl;
    std::cout << selectedColor << "This text is displayed in your chosen color." << style::reset << std::endl;
    std::cout << selectedColor << "All subsequent output will use this color until reset." << style::reset << std::endl;
    std::cout << selectedColor << "Thank you for using this color selection program!" << style::reset << std::endl;

    return 0;
}

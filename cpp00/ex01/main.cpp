#include "PhoneBook.hpp"
#include <iostream>
#include <string>

int main()
{
    PhoneBook book;
    std::string command;

    while (true)
    {
        std::cout << "Enter command (ADD, SEARCH, EXIT): ";
        if (!std::getline(std::cin, command))
            break;
        if (command == "EXIT")
            break;
        if (command == "ADD")
        {
            if (!book.addContact())
                break;
        }
        else if (command == "SEARCH")
        {
            if (!book.searchContacts())
                break;
        }
    }
    return 0;
}

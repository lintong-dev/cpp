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
        std::getline(std::cin, command);
        if (std::cin.fail())
            break;
        if (command == "EXIT")
            break;
        if (command == "ADD")
            book.addContact();
        else if (command == "SEARCH")
            book.searchContacts();
        if (std::cin.fail())
            break;
    }
    return 0;
}

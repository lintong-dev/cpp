#include "PhoneBook.hpp"
#include <iomanip>
#include <iostream>

static bool readField(const std::string &prompt, std::string &value)
{
    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, value))
            return false;
        if (value.find_first_not_of(" \t\r\n\v\f") != std::string::npos)
            return true;
        std::cout << "This field cannot be empty." << std::endl;
    }
}

static std::string formatColumn(std::string value)
{
    if (value.length() > 10)
        return value.substr(0, 9) + ".";
    return value;
}

PhoneBook::PhoneBook()
{
    contactCount = 0;
    nextIndex = 0;
}

bool PhoneBook::addContact()
{
    std::string first;
    std::string last;
    std::string nick;
    std::string phone;
    std::string secret;

    if (!readField("First name: ", first))
        return false;
    if (!readField("Last name: ", last))
        return false;
    if (!readField("Nickname: ", nick))
        return false;
    if (!readField("Phone number: ", phone))
        return false;
    if (!readField("Darkest secret: ", secret))
        return false;

    contacts[nextIndex].setInfo(first, last, nick, phone, secret);
    if (contactCount < 8)
        contactCount++;
    nextIndex++;
    if (nextIndex == 8)
        nextIndex = 0;
    std::cout << "Contact added." << std::endl;
    return true;
}

bool PhoneBook::searchContacts() const
{
    if (contactCount == 0)
    {
        std::cout << "The phonebook is empty." << std::endl;
        return true;
    }

    std::cout << std::right
        << std::setw(10) << "Index" << "|"
        << std::setw(10) << "First name" << "|"
        << std::setw(10) << "Last name" << "|"
        << std::setw(10) << "Nickname" << std::endl;

    int i = 0;
    while (i < contactCount)
    {
        std::cout << std::setw(10) << i + 1 << "|"
            << std::setw(10) << formatColumn(contacts[i].getFirstName()) << "|"
            << std::setw(10) << formatColumn(contacts[i].getLastName()) << "|"
            << std::setw(10) << formatColumn(contacts[i].getNickname())
            << std::endl;
        i++;
    }

    std::string input;
    std::cout << "Enter contact index: ";
    if (!std::getline(std::cin, input))
        return false;
    if (input.length() != 1 || input[0] < '1'
        || input[0] >= '1' + contactCount)
    {
        std::cout << "Invalid index." << std::endl;
        return true;
    }

    int index = input[0] - '1';
    std::cout << "First name: " << contacts[index].getFirstName() << std::endl;
    std::cout << "Last name: " << contacts[index].getLastName() << std::endl;
    std::cout << "Nickname: " << contacts[index].getNickname() << std::endl;
    std::cout << "Phone number: " << contacts[index].getPhoneNumber() << std::endl;
    std::cout << "Darkest secret: " << contacts[index].getDarkestSecret()
        << std::endl;
    return true;
}

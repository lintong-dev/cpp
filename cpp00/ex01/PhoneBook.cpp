/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PhoneBook.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltong <ltong@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:58:53 by ltong             #+#    #+#             */
/*   Updated: 2026/11/27 21:58:54 by ltong            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PhoneBook.hpp"
#include <iomanip>
#include <iostream>

static void readField(const std::string &prompt, std::string &value)
{
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (std::cin.fail())
            return;
        if (value.find_first_not_of(" \t\r\n\v\f") != std::string::npos)
            return;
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

void PhoneBook::addContact()
{
    std::string first;
    std::string last;
    std::string nick;
    std::string phone;
    std::string secret;

    readField("First name: ", first);
    if (std::cin.fail())
        return;
    readField("Last name: ", last);
    if (std::cin.fail())
        return;
    readField("Nickname: ", nick);
    if (std::cin.fail())
        return;
    readField("Phone number: ", phone);
    if (std::cin.fail())
        return;
    readField("Darkest secret: ", secret);
    if (std::cin.fail())
        return;

    contacts[nextIndex].setInfo(first, last, nick, phone, secret);
    if (contactCount < 8)
        contactCount++;
    nextIndex++;
    if (nextIndex == 8)
        nextIndex = 0;
    std::cout << "Contact added." << std::endl;
}

void PhoneBook::searchContacts() const
{
    if (contactCount == 0)
    {
        std::cout << "The phonebook is empty." << std::endl;
        return;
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
    std::getline(std::cin, input);
    if (std::cin.fail())
        return;
    if (input.length() != 1 || input[0] < '1'
        || input[0] >= '1' + contactCount)
    {
        std::cout << "Invalid index." << std::endl;
        return;
    }

    int index = input[0] - '1';
    std::cout << "First name: " << contacts[index].getFirstName() << std::endl;
    std::cout << "Last name: " << contacts[index].getLastName() << std::endl;
    std::cout << "Nickname: " << contacts[index].getNickname() << std::endl;
    std::cout << "Phone number: " << contacts[index].getPhoneNumber() << std::endl;
    std::cout << "Darkest secret: " << contacts[index].getDarkestSecret()
        << std::endl;
}

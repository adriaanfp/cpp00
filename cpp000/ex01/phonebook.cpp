#include "phonebook.hpp"
#include <iostream>
#include <iomanip> 
#include <cstdlib>

PhoneBook::PhoneBook() {
    this->_count = 0;
    this->_nextIndex = 0;
}

PhoneBook::~PhoneBook() {
}

std::string formatString(std::string str) {
    if (str.length() > 10)
        return (str.substr(0, 9) + ".");
    return (str);
}

void PhoneBook::searchcontact(void) const {
    std::string input;

    std::cout << "|" << std::setw(10) << "Index" << "|";
    std::cout << std::setw(10) << "First Name" << "|";
    std::cout << std::setw(10) << "Last Name" << "|";
    std::cout << std::setw(10) << "Nickname" << "|" << std::endl;

   for (int i = 0; i < this->_count; i++) {
        std::cout << "|" << std::setw(10) << i << "|";
        std::cout << std::setw(10) << formatString(this->_contacts[i].getFirstName()) << "|";
        std::cout << std::setw(10) << formatString(this->_contacts[i].getLastName()) << "|";
        std::cout << std::setw(10) << formatString(this->_contacts[i].getNickname()) << "|" << std::endl;
    }

    std::cout << "Enter index: ";
    if (!std::getline(std::cin, input))
        return ;

    bool isNumber = true;
    for (size_t k = 0; k < input.length(); k++) {
        if (!std::isdigit(input[k])) {
            isNumber = false;
            break;
        }
    }
    int index = -1;
    if (isNumber)
        index = atoi(input.c_str());

    if (index < 0 || index >= this->_count || (index == 0 && input != "0")) {
        std::cout << "Invalid index." << std::endl;
    } else {
        std::cout << "First Name: " << this->_contacts[index].getFirstName() << std::endl;
        std::cout << "Last Name: " << this->_contacts[index].getLastName() << std::endl;
        std::cout << "Nickname: " << this->_contacts[index].getNickname() << std::endl;
        std::cout << "Phone Number: " << this->_contacts[index].getPhoneNumber() << std::endl;
        std::cout << "Darkest Secret: " << this->_contacts[index].getDarkestSecret() << std::endl;
    }
}

void PhoneBook::addcontact() {
    std::string fields[5] = {
        "First Name", "Last Name", "Nickname", "Phone Number", "Darkest Secret"
    };
    std::string input;

    std::cout << "--- Adding New Contact (" << this->_nextIndex + 1 << "/8) ---" << std::endl;

    for (int i = 0; i < 5; i++) {
        while (true) {
            std::cout << fields[i] << ": ";
            if (!std::getline(std::cin, input))
                return ;
            bool valid = false;
            for (size_t k = 0; k < input.length(); k++) {
                if (!std::isspace(input[k])) {
                    valid = true;
                    break;
                }
            }
            if (!input.empty() && valid)
                break ;
            std::cout << "Error: Field cannot be empty or just spaces." << std::endl;
        }
        if (i == 0) this->_contacts[this->_nextIndex].setFirstName(input);
        else if (i == 1) this->_contacts[this->_nextIndex].setLastName(input);
        else if (i == 2) this->_contacts[this->_nextIndex].setNickname(input);
        else if (i == 3) this->_contacts[this->_nextIndex].setPhoneNumber(input);
        else if (i == 4) this->_contacts[this->_nextIndex].setDarkestSecret(input);
    }

    this->_nextIndex = (this->_nextIndex + 1) % 8;
    
    if (this->_count < 8)
        this->_count++;
    
    std::cout << "Contact added successfully!" << std::endl;
}
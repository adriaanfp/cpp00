#include "phonebook.hpp"

int main() {
    PhoneBook miAgenda;
    std::string command;
    
    while (true) {
        std::cout << "Introduce un comando (ADD, SEARCH, EXIT): ";
        if (!std::getline(std::cin, command))
            break;
        if (command == "ADD")
            miAgenda.addcontact();
        else if (command == "SEARCH")
            miAgenda.searchcontact();
        else if (command == "EXIT")
            break;
    }
    return 0;
}

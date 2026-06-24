#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "contact.hpp"
#include <iostream>

class PhoneBook {
    private:
        Contact _contacts[8];
        int     _count;
        int     _nextIndex;

    public:
        PhoneBook();
        ~PhoneBook();
        void    addcontact();
        void    searchcontact() const;
};

#endif
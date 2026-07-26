#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <optional>
#include "Contact.h"

class ContactsManager
{
    std::vector<Contact> saved_contacts;

    public:

    enum class SortingType 
    {
        FirstName = 1,
        LastName,
        INVALID = -1
    };

    void addContactFromUserInput();
    void displayContacts(SortingType userChoice);

};


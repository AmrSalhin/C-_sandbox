#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <optional>
#include "Contact.h"

class ContactsManager
{
    public:
    enum class SortingType 
    {
        FirstName = 1,
        LastName,
        INVALID = -1
    };
    
    void addContactFromUserInput();
    void displayContacts(SortingType userChoice);
    void displayCompanyContacts(const std::string& companyName);
    void displayGroupContacts(const Group& group);
    void displayContactsFirstNameAndPrimaryNumber();
    void filterByName(std::string name);
    void displayCountsByCompanyAndGroup() const;
    
    private:
    std::vector<Contact> saved_contacts;
    void sortContacts(std::vector<Contact>& input,SortingType userChoice);
};


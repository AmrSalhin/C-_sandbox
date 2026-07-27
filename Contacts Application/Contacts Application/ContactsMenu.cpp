#include "ContactsMenu.h"
#include"HelperFunctions.h"
#include <iostream>

template<typename EnumType>
static EnumType parseMenuInput(std::string userInput, std::initializer_list<std::pair<std::string,EnumType>> options,
                        EnumType defaultInvalid)
{
    std::string cleanedInput;
    cleanedInput = trim(userInput);
    if(cleanedInput.empty() || (!isNumeric(cleanedInput)))
    {
        return defaultInvalid;
    }
    for(const auto& [key, enumVal] : options)
    {
        if (key == cleanedInput)
        {
            return enumVal;
        }
        
    }
    return defaultInvalid;
    
}

void ContactsMenu::display_all_contacts_handler(void)
{
    std::string userInput; 
    std::cout << "\n===============================\n"
                  << " 1. Sort By First Name\n"
                  << " 2. Sort By Last Name\n"
                  << "===============================\n"
                  << "Enter choice: ";
    std::getline(std::cin, userInput);
    switch (parseMenuInput(userInput, {{"1", ContactsManager::SortingType::FirstName},
         {"2", ContactsManager::SortingType::LastName}},
     ContactsManager::SortingType::INVALID))
    {
    case ContactsManager::SortingType::FirstName:
        contactBook.displayContacts(ContactsManager::SortingType::FirstName);
        break;
    
    case ContactsManager::SortingType::LastName:
        contactBook.displayContacts(ContactsManager::SortingType::LastName);
        break;

    default:
        break;
    }
}

void ContactsMenu::searchContactHandler(void)
{
    std::string name;
    std::cout << "Enter Name: ";
    std::getline(std::cin, name);
    contactBook.filterByName(name);
}

void ContactsMenu::displayByGroupHanlder(void)
{
    std::cout << "\nSelect Group to Display:\n"
              << "1. Friends\n"
              << "2. Family\n"
              << "3. Coworker\n"
              << "4. Acquaintance\n"
              << "Choice: ";

    std::string input;
    std::getline(std::cin, input);

    // Reuse your generic parseMenuInput template!
    Group selectedGroup = parseMenuInput<Group>(input, {
        {"1", Group::Friends},
        {"2", Group::Family},
        {"3", Group::Coworker},
        {"4", Group::Acquaintance}
    }, Group::INVALID);

    if (selectedGroup == Group::INVALID) {
        std::cout << "Invalid group selection!\n";
    } else {
        contactBook.displayGroupContacts(selectedGroup);
    }
}

void ContactsMenu::run(void)
{
    std::string userInput;
    std::string company; 
    MenuOption userChoice;
    bool exit = false;
    while (!exit)
    {
        std::cout << "\n===============================\n"
                  << " 1. Add New Contact\n"
                  << " 2. Display All Contacts\n"
                  << " 3. Display Contacts First Name & primary Phone\n"
                  << " 4. Display Contacts in Company\n"
                  << " 5. Display Contacts in Group\n"
                  << " 6. Search Contact\n"
                  << " 7. Count Number of Contacts in Group or Company\n"
                  << " 0. Exit\n"
                  << "===============================\n"
                  << "Enter choice: ";
        std::getline(std::cin, userInput);
        userChoice = parseMenuInput(userInput, {
    {"0", MenuOption::EXIT},
    {"1", MenuOption::ADD_CONTACT},
    {"2", MenuOption::DISPLAY_ALL_CONTACTS},
    {"3", MenuOption::DISPLAY_FIRST_NAME_AND_PRIMARY_PHONE},
    {"4", MenuOption::DISPLAY_COMPANY_CONTACTS},
    {"5", MenuOption::DISPLAY_GROUP_CONTACTS},
    {"6", MenuOption::SEARCH_CONTACT},
    {"7", MenuOption::DISPLAY_COUNTS_OF_CONTACTS_IN_GROUP_COMPANY}
    }, MenuOption::INVALID);

        switch (userChoice)
        {
        case MenuOption::ADD_CONTACT:
            contactBook.addContactFromUserInput();
            break;

        case MenuOption::DISPLAY_ALL_CONTACTS:
            std::cout << "DISPLAY_ALL_CONTACTS" << std::endl;
            display_all_contacts_handler();
            break;

        case MenuOption::DISPLAY_FIRST_NAME_AND_PRIMARY_PHONE:
            contactBook.displayContactsFirstNameAndPrimaryNumber();
            break;

        case MenuOption::DISPLAY_COMPANY_CONTACTS:
            std::cout << "Enter Company Name: ";
            std::getline(std::cin, company);
            contactBook.displayCompanyContacts(company);
            break;

        case MenuOption::DISPLAY_GROUP_CONTACTS:
            displayByGroupHanlder();
            break;

        case MenuOption::SEARCH_CONTACT:
            searchContactHandler();
            break;

        case MenuOption::DISPLAY_COUNTS_OF_CONTACTS_IN_GROUP_COMPANY:
            contactBook.displayCountsByCompanyAndGroup();
            break;
        case MenuOption::EXIT:
            std::cout << "Exit GoodBye.";
            exit = true;
            break;
        default:
            std::cout << "Invalid Input" << std::endl;
            break;
        }
    }
}

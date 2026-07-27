#pragma once
#include "ContactsManager.h"
class ContactsMenu
{
    ContactsManager contactBook;

    void display_all_contacts_handler(void);
    void searchContactHandler(void);
    void displayByGroupHanlder(void);

    public:
    void run(void);
};

/*
Display all contacts sorted by first or last name (provide an option that users can choose)
Display only first name with primary number
Display contacts from the same company only
Display contacts based on group type
Allow contact search by first or last name
Display count of contacts by company and group.
*/
enum class MenuOption
{
    INVALID = -1,
    EXIT,
    ADD_CONTACT,
    DISPLAY_ALL_CONTACTS,
    DISPLAY_FIRST_NAME_AND_PRIMARY_PHONE,
    DISPLAY_COMPANY_CONTACTS,
    DISPLAY_GROUP_CONTACTS,
    SEARCH_CONTACT,
    DISPLAY_COUNTS_OF_CONTACTS_IN_GROUP_COMPANY
};



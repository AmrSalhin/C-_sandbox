#include <iostream>
#include <optional>
#include <map>
#include<iomanip>
#include "ContactsManager.h"
#include "HelperFunctions.h"



static std::optional<std::string> askForInputOrCancel(const std::string& fieldName, bool& outCancelled) {
    outCancelled = false;
    std::string input;

        std::cout << "Enter " << fieldName << " [Optional, press Enter to skip or '0' to cancel]: ";
        std::getline(std::cin, input);
        
        input = trim(input); // Clean whitespace

        // Cancel signal
        if (input == "0") {
            outCancelled = true;
            return std::nullopt;
        }

        // Skipped by user
        if (input.empty()) {
            return std::nullopt; // Means "no value provided"
        }
        return input;
}

void ContactsManager::sortContacts(std::vector<Contact>& input, SortingType userChoice)
{
    std::sort(input.begin(), input.end(), [userChoice](Contact& a, Contact& b)
    {
        switch (userChoice)
        {
        case SortingType::FirstName:
            
            if (equalsIgnoreCase(a.first_name, b.first_name))
            {
                return compareIgnoreCase(a.last_name, b.last_name);
            }
            return compareIgnoreCase(a.first_name, b.first_name);
            break;

        case SortingType::LastName:
            if (equalsIgnoreCase(a.last_name, b.last_name))
            {
                return compareIgnoreCase(a.first_name, b.first_name);
            }
            return compareIgnoreCase(a.last_name, b.last_name);
            break;

        default:
            return false;
            break;
        }
    });
}

void ContactsManager::addContactFromUserInput()
{

    std::cout << "\n===============================\n";
    std::cout << "       ADD NEW CONTACT         \n";
    std::cout << "===============================\n";

    // 1. Get First Name
    auto firstName = askForInputOrCancel("First Name");
    if (!firstName.has_value()) return;

    // 2. Get Last Name
    auto lastName = askForInputOrCancel("Last Name");
    if (!lastName.has_value()) return;

    // 3. Get Primary Number
    std::string number;
    while (true)
    {
        auto primaryNumber = askForInputOrCancel("Primary number");
        if (!primaryNumber.has_value()) return;
        if (isNumeric(primaryNumber.value()))
        {
            number = primaryNumber.value();
            break;
        }
        std::cout << "Error: Phone number must contain digits only! Try again." << std::endl;
    }

    // 4. Get secondry Number (optional)
    bool canceled = false;
    std::string secNum;
    while (true)
    {
        auto secondaryNumber = askForInputOrCancel("secondary number", canceled);
        if (canceled) return;
        if (!secondaryNumber.has_value()) 
        {
            break; 
        }
        if (isNumeric(secondaryNumber.value()))
        {
            secNum = secondaryNumber.value_or("");
            break;
        }
        std::cout << "Error: Phone number must contain digits only! Try again." << std::endl;
    }

    // 5. Get Email Address
    auto email = askForInputOrCancel("Email Address");
    if (!email.has_value()) return;

    // 6. Get Address
    canceled =false;
    auto address = askForInputOrCancel("Address", canceled).value_or("");
    if (canceled) return;

    // 7. Get Company
    canceled =false;
    auto company = askForInputOrCancel("Company", canceled).value_or("");
    if (canceled) return;

    // 8. Get Group
    Group contactGroup;
    while (true)
    {
        auto inputGroup = askForInputOrCancel("press the number for the right group\n1. Friends\n2. Family\n3. Coworker\n4. Acquaintance");
        if (!inputGroup.has_value()) return;

        std::string choiceStr = inputGroup.value();
        if (choiceStr == "1") {
            contactGroup = Group::Friends;
            break;
        } else if (choiceStr == "2") {
            contactGroup = Group::Family;
            break;
        } else if (choiceStr == "3") {
            contactGroup = Group::Coworker;
            break;
        } else if (choiceStr == "4") {
            contactGroup = Group::Acquaintance;
            break;
        }

        std::cout << "Error: Wrong Group number." << std::endl;
    }
    saved_contacts.emplace_back(firstName.value(), lastName.value(), number, secNum, email.value(), address,
    company, contactGroup);
}

void ContactsManager::displayContacts(SortingType userChoice)
{
    sortContacts(saved_contacts ,userChoice);
    for (const auto contact : saved_contacts)
    {
        contact.print();
    }
    
}

void ContactsManager::displayCompanyContacts(const std::string& companyName)
{
    if (companyName.empty())
    {
        std::cout << "Error: Company name cannot be empty.\n";
        return;
    }
    std::string cleanedCompanyName = trim(companyName);
    bool found = false;
    std::vector<Contact> result;

    std::cout << "\n========================================\n";
    std::cout << " Contacts at: " << cleanedCompanyName << "\n";
    std::cout << "========================================\n";
    for (const auto& contact : saved_contacts)
    {
        // Skip contacts with no company listed
        if (contact.company.empty()) {
            continue;
        }

        // Case-insensitive comparison
        if (equalsIgnoreCase(contact.company, cleanedCompanyName))
        {
            
            result.push_back(contact);
            found = true;
        }
    }

    if (!found) 
    {
        std::cout << "No contacts found working at \"" << cleanedCompanyName << "\".\n";
    }
    else
    {
        sortContacts(result ,SortingType::FirstName);
        for (const auto contact : result)
        {
            contact.print();
        }
    }
}

void ContactsManager::displayGroupContacts(const Group& group)
{
    bool foundAny = false;
    int matchCount = 0;

    std::cout << "\n========================================\n";
    std::cout << " Contacts in Group: " << Contact::groupToString(group) << "\n";
    std::cout << "========================================\n";

    for (const auto& contact : saved_contacts) {
        if (contact.group == group) {
            contact.print(); // Uses your existing Contact::print() method
            foundAny = true;
            matchCount++;
        }
    }

    if (!foundAny) {
        std::cout << "No contacts found in group \"" 
                  << Contact::groupToString(group) << "\".\n";
    } else {
        std::cout << "\nTotal found: " << matchCount << " contact(s).\n";
    }
}

void ContactsManager::displayContactsFirstNameAndPrimaryNumber()
{
    sortContacts(saved_contacts ,SortingType::FirstName);
    for (const auto contact : saved_contacts)
    {
        std::cout << " First Name:     " << contact.first_name <<"\n";
        std::cout << " Primary Phone:  " << contact.primary_phone_number << "\n";
    }
}

void ContactsManager::filterByName(std::string name)
{
    bool found = false;
    sortContacts(saved_contacts ,SortingType::FirstName);
    for (const auto contact : saved_contacts)
    {
        if (equalsIgnoreCase(contact.first_name, name) || equalsIgnoreCase(contact.last_name, name))
        {
            contact.print();
            found = true;
        }
        
    }
    
    if (!found)
    {
        std::cout << "No contacts found with this name \"" << "\n";
    }
    
}

void ContactsManager::displayCountsByCompanyAndGroup() const 
{
    if (saved_contacts.empty()) {
        std::cout << "\nNo contacts available in the book.\n";
        return;
    }

    std::map<std::string, int> companyCounts;
    std::map<Group, int> groupCounts;

    // Tally counts in a single pass
    for (const auto& contact : saved_contacts) {
        // Group tally
        groupCounts[contact.group]++;

        // Company tally (if non-empty)
        if (!contact.company.empty()) {
            companyCounts[toLower(contact.company)]++;
        } else {
            companyCounts["[No Company]"]++;
        }
    }

    // --- 1. Display Counts by Group ---
    std::cout << "\n========================================\n";
    std::cout << "          CONTACT COUNTS BY GROUP       \n";
    std::cout << "========================================\n";
    for (const auto& [group, count] : groupCounts) {
        std::cout << " " << std::left << std::setw(20) 
                  << Contact::groupToString(group) << ": " << count << "\n";
    }

    // --- 2. Display Counts by Company ---
    std::cout << "\n========================================\n";
    std::cout << "         CONTACT COUNTS BY COMPANY      \n";
    std::cout << "========================================\n";
    for (const auto& [companyName, count] : companyCounts) {
        std::cout << " " << std::left << std::setw(20) 
                  << companyName << ": " << count << "\n";
    }
    std::cout << "========================================\n";
}

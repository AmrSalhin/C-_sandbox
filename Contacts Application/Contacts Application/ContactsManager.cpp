#include <iostream>
#include <optional>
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

    std::sort(saved_contacts.begin(), saved_contacts.end(), [userChoice](Contact& a, Contact& b)
    {
        switch (userChoice)
        {
        case SortingType::FirstName:
            
            if (a.first_name == b.first_name)
            {
                return compareIgnoreCase(a.last_name, b.last_name);
            }
            return compareIgnoreCase(a.first_name, b.first_name);
            break;

        case SortingType::LastName:
            if (a.last_name == b.last_name)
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
    for (const auto contact : saved_contacts)
    {
        contact.print();
    }
    
}

#include"HelperFunctions.h"
#include<iostream>
#include<algorithm>
#include<string>

std::string trim(const std::string& str) 
{
    // 1. Find first character that is NOT a whitespace
    const size_t first = str.find_first_not_of(" \t\r\n\v\f");
    
    // If the entire string is whitespace or empty, return empty string
    if (first == std::string::npos) {
        return "";
    }

    // 2. Find last character that is NOT a whitespace
    const size_t last = str.find_last_not_of(" \t\r\n\v\f");

    // 3. Substring takes (starting_index, length_of_substring)
    // Length is: (last - first + 1)
    return str.substr(first, (last - first + 1));
}

std::string toLower(std::string name)
{
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c)
    {
        return std::tolower(c);
    });
    return name;
}

bool equalsIgnoreCase(const std::string& name1, const std::string& name2)
{
    return toLower(name1) == toLower(name2);
}

bool compareIgnoreCase(const std::string& a, const std::string& b) {
    return std::lexicographical_compare(
        a.begin(), a.end(),
        b.begin(), b.end(),
        [](unsigned char c1, unsigned char c2) {
            return std::tolower(c1) < std::tolower(c2);
        }
    );
}

bool isNumeric(std::string number)
{
    if (number.empty())
        return false;
    return std::all_of(number.begin(), number.end(), [](unsigned char c)
    {
        return std::isdigit(c);        
    });
}

std::optional<std::string> askForInputOrCancel(std::string requierdData)
{
    std::string input;
    while (true)
    {
        std::cout << "Please Enter " << requierdData << " Or Enter 0 To Cancel: ";
        std::getline(std::cin, input);

        input = trim(input); // Clean whitespace
        
        if (input == "0")
        {
            std::cout << "Canceled!" << std::endl;
            return std::nullopt;
        }

        if (!input.empty())
        {
            return input;
        }

        std::cout << "Error: Field cannot be empty. Please try again.\n";
    }
    
}
#pragma once
#include<string>
#include<iostream>

enum class Group : char{Friends = 1, Family, Coworker, Acquaintance, INVALID};

struct Contact
{
    std::string first_name;
    std::string last_name;
    std::string primary_phone_number;
    std::string secondary_phone_number;
    std::string email_id;
    std::string address;
    std::string company;
    Group group;

    static std::string groupToString(Group g) {
        switch (g) {
            case Group::Friends:      return "Friends";
            case Group::Family:       return "Family";
            case Group::Coworker:     return "Coworker";
            case Group::Acquaintance: return "Acquaintance";
            default:                  return "None";
        }
    }

    // Single Contact Print Function
    void print() const {
        std::cout << "----------------------------------------\n";
        std::cout << " Name:           " << first_name << " " << last_name << "\n";
        std::cout << " Primary Phone:  " << primary_phone_number << "\n";

        // Print optional secondary phone only if provided
        if (!secondary_phone_number.empty()) {
            std::cout << " Sec. Phone:     " << secondary_phone_number << "\n";
        }

        std::cout << " Email:          " << email_id << "\n";

        // Print optional address only if provided
        if (!address.empty()) {
            std::cout << " Address:        " << address << "\n";
        }

        // Print optional company only if provided
        if (!company.empty()) {
            std::cout << " Company:        " << company << "\n";
        }

        std::cout << " Group:          " << groupToString(group) << "\n";
        std::cout << "----------------------------------------\n";
    }
};



#pragma once
#include<optional>
#include<string>

std::string trim(const std::string& str);

std::string toLower(std::string name);

bool equalsIgnoreCase(const std::string& name1, const std::string& name2);

bool compareIgnoreCase(const std::string& a, const std::string& b);

bool isNumeric(std::string number);

std::optional<std::string> askForInputOrCancel(std::string requierdData);
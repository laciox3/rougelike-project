#pragma once

#include <string>

class Item {
protected:
    std::string name_;
    std::string description_;

public:
    Item(std::string name, std::string description) : name_(name), description_(description) {}
    virtual ~Item() = default;

    std::string getName() const { return name_; }
    std::string getDescription() const { return description_; }
};
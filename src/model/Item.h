#pragma once
#include <string>
#include <nlohmann/json.hpp>

struct Item {
    int         id;
    std::string name;
    std::string category;
    double      value;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Item, id, name, category, value)

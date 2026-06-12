#pragma once
#include "../model/Item.h"
#include <vector>
#include <string>

class JsonLoader {
public:
    static std::vector<Item> load(const std::string& filePath);
};

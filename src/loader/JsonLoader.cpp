#include "JsonLoader.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::vector<Item> JsonLoader::load(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) return {};
    try {
        json j;
        file >> j;
        return j.at("items").get<std::vector<Item>>();
    } catch (...) {
        return {};
    }
}

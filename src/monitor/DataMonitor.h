#pragma once
#include "../model/Item.h"
#include <vector>
#include <string>

class DataMonitor {
public:
    explicit DataMonitor(const std::string& dataPath);
    void run();

private:
    void showMenu()             const;
    void handleDashboard();
    void handleLiveWatch();
    void handleCategoryFilter();
    void handleFindById();

    void printHeader(const std::string& title, const std::string& sub = "") const;
    void printSummary(const std::vector<Item>& items)       const;
    void printCategoryStats(const std::vector<Item>& items) const;
    void printItemTable(const std::vector<Item>& items)     const;

    std::string m_dataPath;
};

#include "DataMonitor.h"
#include "../loader/JsonLoader.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <algorithm>
#include <numeric>
#include <chrono>
#include <ctime>
#include <limits>
#define NOMINMAX
#include <windows.h>
#include <conio.h>

DataMonitor::DataMonitor(const std::string& dataPath) : m_dataPath(dataPath) {
    // 콘솔 코드 페이지를 UTF-8로 설정 (한글 깨짐 방지)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // ANSI 컬러 활성화 (Windows 10+)
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

static std::string timestamp() {
    auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    struct tm buf{};
    localtime_s(&buf, &now);
    char s[32];
    strftime(s, sizeof(s), "%Y-%m-%d %H:%M:%S", &buf);
    return s;
}

void DataMonitor::run() {
    bool running = true;
    while (running) {
        showMenu();
        int choice = 0;
        std::cout << "Select > ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (choice) {
            case 1: handleDashboard();       break;
            case 2: handleLiveWatch();       break;
            case 3: handleCategoryFilter();  break;
            case 4: handleFindById();        break;
            case 0: running = false;         break;
            default: std::cout << "\033[31m[ERR]\033[0m 잘못된 입력.\n"; break;
        }
    }
    std::cout << "\n  Bye.\n";
}

void DataMonitor::showMenu() const {
    std::cout << "\n\033[1;36m"
              << "╔══════════════════════════════════════╗\n"
              << "║       Data Monitor  Admin Tool       ║\n"
              << "╚══════════════════════════════════════╝"
              << "\033[0m\n"
              << "  1. Dashboard      (전체 현황)\n"
              << "  2. Live Watch     (자동 갱신 3초)\n"
              << "  3. Category Filter (카테고리 조회)\n"
              << "  4. Find by ID\n"
              << "  0. Exit\n";
}

void DataMonitor::printHeader(const std::string& title, const std::string& sub) const {
    std::cout << "\033[1;33m"
              << "══════════════════════════════════════════\n"
              << "  " << title;
    if (!sub.empty()) std::cout << "  |  " << sub;
    std::cout << "\n"
              << "══════════════════════════════════════════"
              << "\033[0m\n";
}

void DataMonitor::printSummary(const std::vector<Item>& items) const {
    if (items.empty()) {
        std::cout << "  \033[31m(데이터 없음)\033[0m\n";
        return;
    }
    std::map<std::string, std::vector<double>> catMap;
    for (const auto& it : items) catMap[it.category].push_back(it.value);

    auto [minIt, maxIt] = std::minmax_element(items.begin(), items.end(),
        [](const Item& a, const Item& b){ return a.value < b.value; });
    double total = std::accumulate(items.begin(), items.end(), 0.0,
        [](double s, const Item& i){ return s + i.value; });

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n  \033[1m[요약]\033[0m\n"
              << "  총 항목 수  : \033[32m" << items.size() << "\033[0m\n"
              << "  총 카테고리 : \033[32m" << catMap.size() << "\033[0m\n"
              << "  최고 가격   : \033[33m" << maxIt->value << "\033[0m  (" << maxIt->name << ")\n"
              << "  최저 가격   : \033[33m" << minIt->value << "\033[0m  (" << minIt->name << ")\n"
              << "  평균 가격   : \033[33m" << (total / items.size()) << "\033[0m\n";
}

void DataMonitor::printCategoryStats(const std::vector<Item>& items) const {
    std::map<std::string, std::vector<double>> catMap;
    for (const auto& it : items) catMap[it.category].push_back(it.value);

    std::cout << "\n  \033[1m[카테고리별 현황]\033[0m\n"
              << "  ┌──────────────┬───────┬──────────┐\n"
              << "  │  Category    │ Count │ Avg Val  │\n"
              << "  ├──────────────┼───────┼──────────┤\n";
    for (const auto& [cat, vals] : catMap) {
        double avg = std::accumulate(vals.begin(), vals.end(), 0.0) / vals.size();
        std::cout << "  │ " << std::left  << std::setw(12) << cat
                  << " │ " << std::right << std::setw(5)  << vals.size()
                  << " │ " << std::fixed << std::setprecision(2)
                  << std::setw(8) << avg << " │\n";
    }
    std::cout << "  └──────────────┴───────┴──────────┘\n";
}

void DataMonitor::printItemTable(const std::vector<Item>& items) const {
    std::cout << "\n  \033[1m[전체 목록]\033[0m\n"
              << "  ┌────┬──────────────┬──────────────┬──────────┐\n"
              << "  │ ID │     Name     │   Category   │  Value   │\n"
              << "  ├────┼──────────────┼──────────────┼──────────┤\n";
    for (const auto& it : items) {
        std::cout << "  │ " << std::right << std::setw(2) << it.id
                  << " │ " << std::left  << std::setw(12) << it.name
                  << " │ " << std::left  << std::setw(12) << it.category
                  << " │ " << std::right << std::fixed << std::setprecision(2)
                  << std::setw(8) << it.value << " │\n";
    }
    std::cout << "  └────┴──────────────┴──────────────┴──────────┘\n";
}

void DataMonitor::handleDashboard() {
    auto items = JsonLoader::load(m_dataPath);
    printHeader("Dashboard", timestamp());
    printSummary(items);
    printCategoryStats(items);
    printItemTable(items);
    std::cout << "\n  Enter 키로 메뉴로 복귀...";
    std::cin.get();
}

void DataMonitor::handleLiveWatch() {
    std::cout << "\n  [Live Watch] 3초마다 " << m_dataPath
              << " 을 재읽기합니다.\n"
              << "  items.json 수정 시 자동 반영됩니다.\n"
              << "  종료하려면 Q 입력\n\n"
              << "  Enter 키로 시작...";
    std::cin.get();

    while (true) {
        system("cls");
        auto items = JsonLoader::load(m_dataPath);
        printHeader("Live Watch", timestamp());
        printSummary(items);
        printCategoryStats(items);
        printItemTable(items);
        std::cout << "\n  \033[36m파일: " << m_dataPath
                  << " | 3초마다 갱신 | Q: 종료\033[0m\n";

        for (int i = 0; i < 30; ++i) {
            if (_kbhit()) {
                char c = static_cast<char>(_getch());
                if (c == 'q' || c == 'Q') return;
            }
            Sleep(100);
        }
    }
}

void DataMonitor::handleCategoryFilter() {
    auto items = JsonLoader::load(m_dataPath);
    std::map<std::string, int> catMap;
    for (const auto& it : items) catMap[it.category]++;

    std::cout << "\n  사용 가능한 카테고리:\n";
    for (const auto& [cat, cnt] : catMap)
        std::cout << "    - " << cat << " (" << cnt << "개)\n";

    std::cout << "  Category > ";
    std::string filter;
    std::getline(std::cin, filter);

    std::vector<Item> filtered;
    std::copy_if(items.begin(), items.end(), std::back_inserter(filtered),
        [&filter](const Item& it){ return it.category == filter; });

    printHeader("Category: " + filter, timestamp());
    if (filtered.empty())
        std::cout << "  \033[31m해당 카테고리 없음.\033[0m\n";
    else
        printItemTable(filtered);

    std::cout << "\n  Enter 키로 메뉴로 복귀...";
    std::cin.get();
}

void DataMonitor::handleFindById() {
    std::cout << "  Item ID > ";
    int id; std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    auto items = JsonLoader::load(m_dataPath);
    auto it = std::find_if(items.begin(), items.end(),
        [id](const Item& i){ return i.id == id; });

    printHeader("Find by ID: " + std::to_string(id), timestamp());
    if (it == items.end()) {
        std::cout << "  \033[31m[ERR] 항목 없음.\033[0m\n";
    } else {
        std::cout << std::fixed << std::setprecision(2)
                  << "  ID       : \033[32m" << it->id       << "\033[0m\n"
                  << "  Name     : \033[32m" << it->name     << "\033[0m\n"
                  << "  Category : \033[32m" << it->category << "\033[0m\n"
                  << "  Value    : \033[33m" << it->value    << "\033[0m\n";
    }
    std::cout << "\n  Enter 키로 메뉴로 복귀...";
    std::cin.get();
}

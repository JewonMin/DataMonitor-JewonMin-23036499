#include "monitor/DataMonitor.h"

int main() {
    DataMonitor monitor("data/items.json");
    monitor.run();
    return 0;
}

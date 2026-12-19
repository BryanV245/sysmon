#include <iostream>
#include "CpuMonitor.hpp"

int main() {
    std::cout << "Welcome to SysMon++!\n";
    std::cout << "Linux System Monitor v0.1.0\n\n";

    CpuMonitor cpuMonitor;

    cpuMonitor.RunUsageMonitor();

    return 0;
}


#include <iostream>
#include <thread>
#include <chrono>
#include "CpuMonitor.hpp"

int main() {
    CpuMonitor cpuMonitor;

    CpuStats previous = cpuMonitor.readStats();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    CpuStats current = cpuMonitor.readStats();

    double usage = cpuMonitor.calculateUsage(previous, current);

    std::cout << "CPU Usage: " << usage << "%\n";

    return 0;
}

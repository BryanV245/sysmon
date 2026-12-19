#include "CpuMonitor.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept> 
#include <string> 
#include <thread>
#include <chrono>
CpuStats CpuMonitor::readStats() const {
  std::ifstream file("/proc/stat");      //opens the linux CPU statistics file

  if (!file.is_open()) { 
    throw std::runtime_error("Failed to open /proc/stat");
  }


  std::string line;
  std::getline(file, line);              //reads the first line

  std::istringstream stream(line);       //parses the numbers

  std::string cpuLabel;
  CpuStats stats;

  stream >> cpuLabel
    >> stats.user
    >> stats.nice
    >> stats.system
    >> stats.idle
    >> stats.iowait
    >> stats.irq
    >> stats.softirq
    >> stats.steal;

  if (cpuLabel != "cpu" || stream.fail()) {
    throw std::runtime_error("Failed to parse CPU stats:");
  }

  return stats;
}

double CpuMonitor::calculateUsage( const CpuStats& previous, const CpuStats& current ) const {
 // CPU utilization calculation
  //
  // usage = (1 - (delta idle/ delta total)) x 100
  //
  // need to calculate pevious total CPU time
  //                   current total CPU time
  //                   previous idle CPU time
  //                   current idle CPU time
  //                   
    std::uint64_t previousTotal =
        previous.user +
        previous.nice +
        previous.system +
        previous.idle +
        previous.iowait +
        previous.irq +
        previous.softirq +
        previous.steal;

    std::uint64_t currentTotal =
        current.user +
        current.nice +
        current.system +
        current.idle +
        current.iowait +
        current.irq +
        current.softirq +
        current.steal;

  // actual calculation
  std::uint64_t delta_total = currentTotal - previousTotal;
  if (delta_total == 0) { return 0.0; } 
  std::uint64_t delta_idle = (current.idle - previous.idle) + (current.iowait- previous.iowait);

 return (1.0 - static_cast<double>(delta_idle) / delta_total) * 100.0;

}

void CpuMonitor::RunUsageMonitor() {
    CpuStats previous = readStats();

    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));

        CpuStats current = readStats();

        double usage = calculateUsage(previous, current);

        std::cout << "\rCPU Usage: " << usage << "%   " << std::flush;

        previous = current;
    }
}

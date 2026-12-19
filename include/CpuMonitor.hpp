#pragma once

#include <cstdint>

struct CpuStats {
    std::uint64_t user = 0;
    std::uint64_t nice = 0;
    std::uint64_t system = 0;
    std::uint64_t idle = 0;
    std::uint64_t iowait = 0;
    std::uint64_t irq = 0;
    std::uint64_t softirq = 0;
    std::uint64_t steal = 0;
};

class CpuMonitor {
public:
    CpuStats readStats() const;

    double calculateUsage( const CpuStats& previous, const CpuStats& current ) const;   

    void RunUsageMonitor();
};

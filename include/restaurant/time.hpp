#pragma once

#include <csignal>
#include <cstdint>
#include <ctime>

namespace sim_time {
// Shared clock for all the processes in the simulation
struct SimulationClock {
    // Start of the simulation
    timespec start;

    // Time of opening in minutes
    int open_minute;

    // How many miliseconds of real time does one minute in the simulation last
    int minute_ms;
};

// Get the current time
timespec now();

// Get the current time of the simulation in minutes
int current_minute(const SimulationClock &clock);

// Format the time in minutes of the simulation since midnight into a 24h
// format.
//
// 647 -> "10:47"
void format_time(int minutes_since_midnight, char *buf, size_t size);

// Sleep for a set amount of minutes of the simulation time
bool sleep_minutes(int64_t minutes, int64_t minute_ms,
                   const volatile sig_atomic_t *stop_flag = nullptr);
} // namespace sim_time

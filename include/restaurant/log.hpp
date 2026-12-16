#pragma once

#include "restaurant/time.hpp"
#include <string>

namespace logger {
enum class LEVEL {
    DEBUG,
    INFO,
    WARN,
    ERROR,
};

constexpr const char *to_string(LEVEL level) {
    switch (level) {
    case LEVEL::DEBUG:
        return "DEBUG";
    case LEVEL::INFO:
        return "INFO";
    case LEVEL::WARN:
        return "WARN";
    case LEVEL::ERROR:
        return "ERROR";
    }
    return "UNKNOWN";
}

// Initialize the logger once with the role of a process
void init(const std::string &role, const sim_time::SimulationClock *clock = nullptr);

// Formats the message with the provided log level and sends it to the
// logger in the following format:
//
// [time][level][role][pid]: message
void log(LEVEL level, const std::string &message);

// Formats the message with the debug level and sends it to the logger
void debug(const std::string &message);

// Formats the message with the info level and sends it to the logger
void info(const std::string &message);

// Formats the message with the warn level and sends it to the logger
void warn(const std::string &message);

// Formats the message with the error level and sends it to the logger
void error(const std::string &message);
} // namespace logger

#include "restaurant/log.hpp"
#include "restaurant/time.hpp"
#include <cerrno>
#include <climits>
#include <cstdio>
#include <unistd.h>

namespace {
std::string g_role = "NIEZNANY";
const sim_time::SimulationClock *g_sim_clock = nullptr;
} // namespace

namespace logger {
void init(const std::string &role, const sim_time::SimulationClock *clock) {
    g_role = role;
    g_sim_clock = clock;
}

void log(LEVEL level, const std::string &message) {
    char out[PIPE_BUF];

    char formatted_time[6] = "--:--";
    if (g_sim_clock != nullptr) {
        sim_time::format_time(sim_time::current_minute(*g_sim_clock), formatted_time,
                              sizeof(formatted_time));
    }

    // [time][level][role][pid]: message
    int len = std::snprintf(out, sizeof(out), "[%s][%s][%s][%d]: %s\n", formatted_time,
                            logger::to_string(level), g_role.c_str(), getpid(), message.c_str());

    if (len < 0)
        return;

    size_t to_write = static_cast<size_t>(len);
    if (to_write >= sizeof(out)) {
        out[sizeof(out) - 2] = '\n';
        to_write = sizeof(out) - 1;
    }

    ssize_t res;
    do {
        res = write(STDOUT_FILENO, out, to_write);
    } while (res < 0 && errno == EINTR);

    if (res < 0) {
        perror("Nie udało się zapisać logu");
    }
}

void debug(const std::string &message) { return log(LEVEL::DEBUG, message); }

void info(const std::string &message) { return log(LEVEL::INFO, message); }

void warn(const std::string &message) { return log(LEVEL::WARN, message); }

void error(const std::string &message) { return log(LEVEL::ERROR, message); }
} // namespace logger

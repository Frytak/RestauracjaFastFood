#include "restaurant/log.hpp"
#include <cerrno>
#include <climits>
#include <cstdio>
#include <unistd.h>

namespace {
std::string g_role = "NIEZNANY";
// TODO: pointer to the shared memory with the current time of the simulation
} // namespace

namespace logger {
void init(const std::string &role) { g_role = role; }

void log(LEVEL level, const std::string &message) {
    char out[PIPE_BUF];

    // [time][level][role][pid]: message
    int len = std::snprintf(out, sizeof(out), "[%s][%s][%s][%d]: %s\n",
                            "--:--", // TODO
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

#include "restaurant/time.hpp"
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <ctime>

namespace sim_time {
timespec now() {
    timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1) {
        perror("Nie udało się zebrać aktualnego czasu");
        return {0, 0};
    }

    return ts;
}

int current_minute(const SimulationClock &clock) {
    timespec time_now = now();
    int64_t diff_sec =
        static_cast<int64_t>(time_now.tv_sec) - static_cast<int64_t>(clock.start.tv_sec);
    int64_t diff_nsec =
        static_cast<int64_t>(time_now.tv_nsec) - static_cast<int64_t>(clock.start.tv_nsec);

    if (diff_nsec < 0) {
        diff_sec -= 1;
        diff_nsec += 1'000'000'000;
    }

    int64_t elapsed_ms = diff_sec * 1000 + diff_nsec / 1'000'000;

    if (elapsed_ms <= 0 || clock.minute_ms <= 0)
        return clock.open_minute;

    return clock.open_minute + static_cast<int>(elapsed_ms / clock.minute_ms);
}

void format_time(int minutes_since_midnight, char *buf, size_t size) {
    int hour = (minutes_since_midnight / 60) % 24;
    int minute = minutes_since_midnight % 60;
    snprintf(buf, size, "%02d:%02d", hour, minute);
}

bool sleep_minutes(int64_t minutes, int64_t minute_ms, const volatile sig_atomic_t *stop_flag) {
    if (minutes <= 0 || minute_ms <= 0)
        return true;

    int64_t ms = minutes * minute_ms;

    time_t sec = static_cast<time_t>(ms / 1000);
    long nsec = static_cast<long>((ms % 1000) * 1'000'000);

    timespec remaining;
    timespec sleep_time = {sec, nsec};

    while (true) {
        // Stop if there is any signal
        if (stop_flag != nullptr) {
            if (*stop_flag != 0) {
                return false;
            }
        }

        if (nanosleep(&sleep_time, &remaining) == -1) {
            if (errno == EINTR) {
                sleep_time = remaining;
                continue;
            }

            perror("Nie udało się uśpić na wyznaczoną ilość czasu");
            return false;
        } else {
            break;
        }
    }

    return true;
}
} // namespace sim_time

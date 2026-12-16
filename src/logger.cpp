#include <cerrno>
#include <climits>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>

namespace {
enum ExitCode : int {
    OK = 0,
    ERR_ARGS = 1,
    ERR_OPEN_FIFO = 2,
    ERR_CREAT_LOG = 3,
    ERR_READ_FIFO = 4,
    ERR_WRITE_LOG = 5,
    ERR_CLOSE_FIFO = 6,
    ERR_CLOSE_LOG = 7,
};
} // namespace

int main(int argc, char *argv[]) {
    if (argc != 3 || argv[1][0] == '\0' || argv[2][0] == '\0') {
        std::fprintf(stderr, "Uzycie: %s <sciezka_fifo> <sciezka_logu>\n", argv[0]);
        return ERR_ARGS;
    }

    const char *fifo_path = argv[1];
    const char *log_path = argv[2];

    // Open FIFO for reading (blocks until manager opens it for writing)
    int fifo_fd;
    do {
        fifo_fd = open(fifo_path, O_RDONLY);
    } while (fifo_fd == -1 && errno == EINTR);

    if (fifo_fd == -1) {
        perror("Nie udało się otworzyć FIFO do odczytu");
        return ERR_OPEN_FIFO;
    }

    // Create the log file with 0600 permissions
    int log_fd = creat(log_path, 0600);
    if (log_fd == -1) {
        perror("Nie udało się utworzyć pliku logu");
        close(fifo_fd);
        return ERR_CREAT_LOG;
    }

    char buf[PIPE_BUF];
    ExitCode exit_code = OK;

    while (true) {
        ssize_t n = read(fifo_fd, buf, sizeof(buf));
        if (n == 0)
            break; // All writers closed the FIFO
        if (n == -1) {
            if (errno == EINTR)
                continue;
            perror("Nie udało się odczytać z FIFO");
            exit_code = ERR_READ_FIFO;
            break;
        }

        // Loop to handle partial writes
        ssize_t written = 0;
        while (written < n) {
            ssize_t w = write(log_fd, buf + written, static_cast<size_t>(n - written));
            if (w < 0) {
                if (errno == EINTR)
                    continue;
                perror("Nie udało się zapisać do pliku logu");
                exit_code = ERR_WRITE_LOG;
                break;
            }
            written += w;
        }

        if (exit_code != OK)
            break;
    }

    // Close file descriptors
    if (close(fifo_fd) == -1) {
        perror("Nie udało się zamknąć FIFO");
        if (exit_code == OK)
            exit_code = ERR_CLOSE_FIFO;
    }
    if (close(log_fd) == -1) {
        perror("Nie udało się zamknąć pliku logu");
        if (exit_code == OK)
            exit_code = ERR_CLOSE_LOG;
    }

    return exit_code;
}

#define _POSIX_C_SOURCE 200809L

#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static int is_dash(const char *path)
{
    return path[0] == '-' && path[1] == '\0';
}

static int copy_contents(int input, int output, int truncate_output)
{
    struct stat source, destination;
    if (fstat(input, &source) == -1 || fstat(output, &destination) == -1) {
        return 1;
    }

    if (S_ISREG(destination.st_mode)) {
        // Check for two names for the same file before clearing it.
        if (source.st_dev == destination.st_dev &&
            source.st_ino == destination.st_ino) {
            return 0;
        }
        if (truncate_output && ftruncate(output, 0) == -1) {
            return 1;
        }
    }

    char buffer[BUFSIZ];
    ssize_t bytes_read;
    while ((bytes_read = read(input, buffer, sizeof(buffer))) > 0) {
        ssize_t written = 0;
        while (written < bytes_read) {
            ssize_t n = write(output, buffer + written, bytes_read - written);
            if (n <= 0) {
                return 1;
            }
            written += n;
        }
    }
    return bytes_read < 0;
}

static int copy_file(const char *from, const char *to)
{
    int input = is_dash(from) ? STDIN_FILENO : open(from, O_RDONLY);
    if (input == -1) {
        return 1;
    }

    int use_stdout = is_dash(to);
    int output = use_stdout ? STDOUT_FILENO : open(to, O_WRONLY | O_CREAT, 0666);
    int status = 1;
    if (output != -1) {
        status = copy_contents(input, output, !use_stdout);
        if (!use_stdout && close(output) == -1) {
            status = 1;
        }
    }
    if (!is_dash(from) && close(input) == -1) {
        status = 1;
    }
    return status;
}

int main(int argc, char *argv[])
{
    // Let write report a broken pipe so it follows the usual error path.
    if (argc != 3 || signal(SIGPIPE, SIG_IGN) == SIG_ERR ||
        copy_file(argv[1], argv[2]) != 0) {
        fprintf(stderr, "Error occurred\n");
        return 1;
    }
    return 0;
}

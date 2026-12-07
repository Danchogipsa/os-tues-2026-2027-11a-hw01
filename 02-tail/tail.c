
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int write_all(int fd, const void *buf, size_t count) {
    const char *p = buf;

    while (count > 0) {
        ssize_t n=write(fd, p, count);

        if (n<0) {
            if(errno == EINTR)
                continue;
            return -1;
        }

        if (n==0) {
            errno = EIO;
            return -1;
        }

        p += n;
        count -=n;
    }

    return 0;
}

void error_message(const char *name) {
    fprintf(stderr, "./tail: cannot open '%s' for reading: %s\n",
            name, strerror(errno));
}

void read_error(const char *name) {
    fprintf(stderr, "./tail: error reading '%s': %s\n",
            name, strerror(errno));
}

int process_file(const char *name) {
    int fd = open(name, O_RDONLY);

    if (fd<0) {
        error_message(name);
        return 0;
    }

    off_t end = lseek(fd, 0, SEEK_END);

    if (end <0) {
        read_error(name);
        close(fd);
        return 0;
    }

    off_t pos= end-1;
    off_t start=0;
    int count=0;
    char c;

    if (end >0) {
        if (lseek(fd, pos, SEEK_SET) < 0 || read(fd, &c, 1) != 1) {
            read_error(name);
            close(fd);
            return 0;
        }

        if (c == '\n')
            pos--;
    }

    while (pos >= 0 && count < 10) {
        if (lseek(fd, pos, SEEK_SET) < 0) {
            read_error(name);

          
            close(fd);
            return 0;
        }

        ssize_t n = read(fd, &c, 1);

        if (n < 0) {
            read_error(name);
            close(fd);
            return 0;
        }

        if (n==0)
            break;

        if (c =='\n') {
            count++;

            if (count ==10)
                start=pos + 1;
        }

        pos--;
    }

    if (lseek(fd, start, SEEK_SET)< 0) {
        read_error(name);
        close(fd);
        return 0;
    }

    char buffer[4096];
    ssize_t n;

    while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
        if (write_all(STDOUT_FILENO, buffer, n) < 0) {
            fprintf(stderr,
                    "./tail: error writing 'standart output': %s\n",
                    strerror(errno));
            close(fd);
            return -1;
        }
    }

    if (n < 0) {
        read_error(name);
        close(fd);
        return 0;
    }

    if (close(fd) < 0) {
        fprintf(stderr, "./tail: error closing '%s': %s\n",
                name, strerror(errno));
    }

    return 0;
}

int main(int argc, char const *argv[]) {
    if (argc < 2)
        return 0;

    for (int i = 1; i < argc; i++) {
        if (i > 1) {
            if (write_all(STDOUT_FILENO, "\n", 1) < 0) {
                fprintf(stderr,
                        "./tail: error writing 'standard output': %s\n",
                        strerror(errno));
                return 1;
            }
        }

        if (argc>2) {
            char header[4096];
            int len = snprintf(header, sizeof(header),
                               "==> %s <==\n", argv[i]);

            if (len < 0 || (size_t)len >= sizeof(header))
                continue;

            if (write_all(STDOUT_FILENO, header, len) < 0) {
                fprintf(stderr,
                  
                        "./tail: error writing 'standard output': %s\n",
                  
                        strerror(errno));
              
                return 1;
            }
        }

        if (process_file(argv[i]) < 0)
          
            return 1;
    }

    return 0;
}

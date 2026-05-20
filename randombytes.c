#include "randombytes.h"
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

void randombytes(uint8_t *out, size_t outlen) {
    int fd = open("/dev/urandom", O_RDONLY);
    size_t offset = 0;

    if (fd < 0) {
        abort();
    }

    while (offset < outlen) {
        ssize_t ret = read(fd, out + offset, outlen - offset);

        if (ret < 0) {
            if (errno == EINTR) {
                continue;
            }
            close(fd);
            abort();
        }
        if (ret == 0) {
            close(fd);
            abort();
        }
        offset += (size_t)ret;
    }

    close(fd);
}

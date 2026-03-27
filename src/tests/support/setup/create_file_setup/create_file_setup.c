#include <stdio.h>      // fprintf
#include <stdlib.h>     // exit, strdup
#include <string.h>     // strlen
#include <unistd.h>     // mkstemp, write, close
#include <errno.h>      // errno, strerror

#include "create_file_setup.h"

char* writeFileSetup(const unsigned char* content, size_t contentLength) {
    char filePath[] = "/tmp/testfileXXXXXX";
    int fd = mkstemp(filePath);
    if (fd == -1) {
        fprintf(stderr, "Failed to create temporary file: %s\n", strerror(errno));
        exit(1);
    }

    write(fd, content, contentLength);
    close(fd);

    return strdup(filePath);
}
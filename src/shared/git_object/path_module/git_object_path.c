#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "git_object_path.h"

GitObjectPath makeGitObjectPath(const char* hash) {
    GitObjectPath path;
    strncpy( path.dir, hash, sizeof(path.dir) - 1 );
    path.dir[sizeof(path.dir) - 1] = '\0'; // Null-terminate the directory string
    strncpy(path.file, hash + 2, sizeof(path.file) - 1);
    path.file[sizeof(path.file) - 1] = '\0'; // Null-terminate the file string
    return path;
}

ErrorCode getFullPath(GitObjectPath path, char** result) {

    const size_t len = snprintf(NULL, 0, ".git/objects/%s/%s", path.dir, path.file) + 1;
    *result = malloc(len);
    if (*result == NULL) {
        fprintf(stderr, "Failed to allocate memory for object path: %s\n", strerror(errno));
        return ERR_FAIL;
    }
    snprintf(*result, len, ".git/objects/%s/%s", path.dir, path.file);
    return ERR_OK;
}
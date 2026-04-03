#ifndef GIT_OBJECT_PATH_H
#define GIT_OBJECT_PATH_H

#include "../../errors.h"

typedef struct{
    char dir[3];
    char file[39];
} GitObjectPath;


GitObjectPath makeGitObjectPath(const char* hash);
ErrorCode getFullPath(GitObjectPath path, char** result);

#endif // GIT_OBJECT_PATH_H
#ifndef COMMAND_HASH_OBJECT_H
#define COMMAND_HASH_OBJECT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include "../../errors.h"
#include "../../../shared/git_object/path_module/git_object_path.h"
#include "../../string_builder/string_builder.h"

ErrorCode createBlobObject(const char* fileName, char** hashResult);

#endif // COMMAND_HASH_OBJECT_H
//
// Created by ruz on 3/27/26.
//

#ifndef CODECRAFTERS_GIT_HASH_OBJECT_H
#define CODECRAFTERS_GIT_HASH_OBJECT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include "../../shared/errors.h"
#include "../../shared/git_object/path_module/git_object_path.h"
#include "../../shared/string_builder/string_builder.h"

ErrorCode gitHashObject( const char** argv, StringBuilder* stdoutBuffer );

#endif //CODECRAFTERS_GIT_HASH_OBJECT_H
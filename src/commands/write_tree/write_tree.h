//
// Created by ruz on 3/26/26.
//

#ifndef CODECRAFTERS_GIT_WRITE_TREE_H
#define CODECRAFTERS_GIT_WRITE_TREE_H

#include "../../shared/errors.h"
#include "../../shared/string_builder/string_builder.h"

ErrorCode gitWriteTree( const char** argv, StringBuilder* stdoutBuffer);

#endif //CODECRAFTERS_GIT_WRITE_TREE_H
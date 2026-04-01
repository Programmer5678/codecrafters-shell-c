//
// Created by ruz on 3/25/26.
//

#ifndef CODECRAFTERS_GIT_EXTRACT_BLOB_HEADER_H
#define CODECRAFTERS_GIT_EXTRACT_BLOB_HEADER_H

#include "../../../../shared/errors.h"

#include "../../git_object_handler/git_object_handler.h"

ErrorCode extractObjectHeader(
    GitObjectHandler obj,
    unsigned char* compressed,
    unsigned long compressedLength,
    char** result, unsigned long* resultLength
);

#endif //CODECRAFTERS_GIT_EXTRACT_BLOB_HEADER_H
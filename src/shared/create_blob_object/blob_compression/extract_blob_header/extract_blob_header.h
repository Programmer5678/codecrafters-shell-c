//
// Created by ruz on 3/25/26.
//

#ifndef CODECRAFTERS_GIT_EXTRACT_BLOB_HEADER_H
#define CODECRAFTERS_GIT_EXTRACT_BLOB_HEADER_H

#include "../../../../shared/errors.h"

ErrorCode extractBlobHeader(
    unsigned char* compressed,
    unsigned long compressedLength,
    char** result,
    unsigned long* resultLength
);

#endif //CODECRAFTERS_GIT_EXTRACT_BLOB_HEADER_H
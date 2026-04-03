//
// Created by ruz on 3/23/26.
//

#ifndef CODECRAFTERS_GIT_COMPRESSION_H
#define CODECRAFTERS_GIT_COMPRESSION_H

#include "../../../shared/errors.h"
#include "../git_object_handler/git_object_handler.h"


ErrorCode gitObjectCompress(GitObjectHandler obj,
                            unsigned char* contents,
                            int contentsLength,
                            unsigned char** result, unsigned long* resultLength);

ErrorCode gitObjectDecompress(GitObjectHandler obj,
                              unsigned char* compressed,
                              unsigned long compressedLength,
                              unsigned char** result, unsigned long* resultLength);

#endif //CODECRAFTERS_GIT_COMPRESSION_H
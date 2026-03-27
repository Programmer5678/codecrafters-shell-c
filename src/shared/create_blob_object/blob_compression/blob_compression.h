//
// Created by ruz on 3/23/26.
//

#ifndef CODECRAFTERS_GIT_COMPRESSION_H
#define CODECRAFTERS_GIT_COMPRESSION_H

#include "../../../shared/errors.h"

ErrorCode blobCompress(unsigned char* contents,
                       int contentsLength,
                       unsigned char** result,
                       unsigned long* resultLength);

ErrorCode blobDecompress(unsigned char* compressed,
                         unsigned long compressedLength,
                         unsigned char** result,
                         unsigned long* resultLength);

#endif //CODECRAFTERS_GIT_COMPRESSION_H
//
// Created by ruz on 3/25/26.
//

#ifndef CODECRAFTERS_GIT_ZLIB_COMPRESSION_H
#define CODECRAFTERS_GIT_ZLIB_COMPRESSION_H

#include "../object_compression.h"
#include <stdlib.h>

ErrorCode compressed(unsigned char* contents, size_t contentsLength, unsigned char** result, unsigned long* resultLength);
ErrorCode decompress(unsigned char* compressed, unsigned long compressedLength, unsigned long decompressedLength, unsigned char** result);

#endif //CODECRAFTERS_GIT_ZLIB_COMPRESSION_H
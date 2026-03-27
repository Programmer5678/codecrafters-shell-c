//
// Created by ruz on 3/25/26.
//

#ifndef CODECRAFTERS_GIT_ZLIB_COMPRESSION_H
#define CODECRAFTERS_GIT_ZLIB_COMPRESSION_H

#include "../blob_compression.h"

ErrorCode compressed(char* contents, int contentsLength, char** result, unsigned long* resultLength);
ErrorCode decompress(char* compressed, unsigned long compressedLength, unsigned long decompressedLength, char** result);

#endif //CODECRAFTERS_GIT_ZLIB_COMPRESSION_H
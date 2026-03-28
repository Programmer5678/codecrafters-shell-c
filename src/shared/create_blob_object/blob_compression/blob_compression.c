//
// Created by ruz on 3/22/26.
//
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
#include "blob_compression.h"
#include "../blob_header/blob_header.h"

#include "../../../shared/print_bytes/print_bytes.h"
#include "compression_error/compression_error.h"
#include "extract_blob_header/extract_blob_header.h"




ErrorCode blobCompress(unsigned char* contents,
                       int contentsLength,
                       unsigned char** result,
                       unsigned long* resultLength)
{
    char* contentsWithHeader;
    int contentsWithHeaderLength;

    addHeader(contents,
                  contentsLength,
                  &contentsWithHeader,
                  &contentsWithHeaderLength, "blob");

    printBytes(contentsWithHeader, contentsWithHeaderLength);
    ErrorCode ret = compressed(contentsWithHeader,
                               contentsWithHeaderLength,
                               result,
                               resultLength);

    free(contentsWithHeader);
    return ret;
}





unsigned long strToNum(const char* str)
{
    return strtol(str, NULL, 10);
}

unsigned long getContentsLength(char* compressed)
{
    return strToNum(compressed + strlen("blob "));
}




ErrorCode blobDecompress(unsigned char* compressed,
                         unsigned long compressedLength,
                         unsigned char** result,
                         unsigned long* resultLength)
{
    char* header;
    unsigned long headerLength;
    ErrorCode err;

    err = extractBlobHeader(compressed, compressedLength,
                            &header, &headerLength);
    if (err != ERR_OK)
    {
        return err;
    }

    *resultLength = getContentsLength(header);

    const unsigned long totalLength = headerLength + 1 + *resultLength;

    char* contentsWithHeader;
    err = decompress(compressed, compressedLength,
                     totalLength, &contentsWithHeader);
    if (err != ERR_OK)
    {
        return err;
    }

    *result = malloc(*resultLength);
    if (!*result)
    {
        free(contentsWithHeader);
        return ERR_FAIL;
    }

    removeHeader(*resultLength, headerLength, contentsWithHeader, result);

    free(contentsWithHeader);
    return ERR_OK;
}




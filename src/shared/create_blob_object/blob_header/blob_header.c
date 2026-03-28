//
// Created by ruz on 3/25/26.
//



#include <stdio.h>
#include <string.h>
#include <zlib.h>

#include "blob_header.h"

#include <stdlib.h>

#include "../../../shared/errors.h"








void addHeader(const unsigned char* content, size_t contentLength, unsigned char** result,
                   size_t* resultLen, char* headerStr)
{
    const int UPPER_BOUND_NUM_DIGITS = 100;

    *result = malloc(
        strlen(headerStr) +
        strlen(" ") +
        UPPER_BOUND_NUM_DIGITS +
        contentLength
    );

    int headerLen = sprintf((char*)*result, "%s %zu", headerStr, contentLength);
    memcpy(*result + strlen( (char*)*result) + sizeof(""), content, contentLength);

    *resultLen = headerLen + contentLength + 1;
}


void removeHeader(unsigned long contentLength, unsigned long headerLength, char* bufferWithHeader, char** result)
{
    memcpy(*result,
           bufferWithHeader + headerLength + 1,
           contentLength);
}
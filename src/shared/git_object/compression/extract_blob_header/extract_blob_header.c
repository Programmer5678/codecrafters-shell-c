//
// Created by ruz on 3/25/26.
//

#include <stdio.h>
#include <string.h>
#include <zlib.h>
#include <stdlib.h>

#include "extract_blob_header.h"
#include "../compression_error/compression_error.h"



static ErrorCode inflateStreamBlobHeader(
    char* compressed,
    unsigned long compressedLength,
    char* outBuffer,
    unsigned long outBufferSize
)
{
    z_stream strm = {0};

    if (inflateInit(&strm) != Z_OK)
    {
        fprintf(stderr, "inflateInit failed\n");
        return ERR_FAIL;
    }

    strm.next_in = (Bytef*)compressed;
    strm.avail_in = compressedLength;

    strm.next_out = (Bytef*)outBuffer;
    strm.avail_out = outBufferSize;

    int rc = inflate(&strm, Z_NO_FLUSH);

    inflateEnd(&strm);

    if (rc != Z_OK && rc != Z_STREAM_END)
    {
        print_compress_error(rc);
        return ERR_FAIL;
    }

    return ERR_OK;
}

static bool headerTypeMatchesExpected(GitObjectHandler obj, const char* buf)
{
    return memcmp(buf, typeAsStr(obj.type), strlen(typeAsStr(obj.type)) ) == 0;
}

static ErrorCode errHeaderNotMatchExpected()
{
    fprintf(stderr, "Header type doesnt match expected\n");
    return ERR_FAIL;
}

static ErrorCode err_no_header_end()
{
    fprintf(stderr, "Couldnt find short header ending in null byte\n");
    return ERR_FAIL;
}

static ErrorCode calculateHeaderLength(
    char* buffer,
    unsigned long maxHeaderLength,
    unsigned long* resultLength
)
{
    unsigned char* headerEnd = memchr(buffer, 0x00, maxHeaderLength);

    if (headerEnd == NULL)
    {
        return err_no_header_end();
    }

    *resultLength = headerEnd - (unsigned char*)buffer;
    return ERR_OK;
}


ErrorCode extractObjectHeader(
    GitObjectHandler obj,
    unsigned char* compressed,
    unsigned long compressedLength,
    char** result, unsigned long* resultLength
)
{
    const size_t UPPER_BOUND_NUM_DIGITS = 100;
    const size_t maxHeaderLength = strlen( typeAsStr(obj.type) ) + strlen(" ") + UPPER_BOUND_NUM_DIGITS;

    *result = malloc(maxHeaderLength);

    if (*result == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        return ERR_FAIL;
    }

    CHECK(inflateStreamBlobHeader(
        (char*) compressed,
        compressedLength,
        *result,
        maxHeaderLength
    ) != ERR_OK) ;

    if (!headerTypeMatchesExpected(obj, *result))
    {
        return errHeaderNotMatchExpected();
    }

    CHECK(calculateHeaderLength(
        *result,
        maxHeaderLength,
        resultLength
    ));

    return ERR_OK;
}
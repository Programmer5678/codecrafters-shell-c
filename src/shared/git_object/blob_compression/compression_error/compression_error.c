//
// Created by ruz on 3/25/26.
//

#include "compression_error.h"

#include <stdio.h>
#include <zlib.h>

void print_uncompress_error(int ret)
{
    switch (ret)
    {
    case Z_MEM_ERROR:
        fprintf(stderr, "uncompress error: not enough memory\n");
        break;
    case Z_BUF_ERROR:
        fprintf(stderr, "uncompress error: output buffer too small\n");
        break;
    case Z_DATA_ERROR:
        fprintf(stderr, "uncompress error: corrupted or incomplete compressed data\n");
        break;
    default:
        fprintf(stderr, "uncompress error: unknown error code %d\n", ret);
    }
}

void print_compress_error(int ret)
{
    switch (ret)
    {
    case Z_MEM_ERROR:
        fprintf(stderr, "compress error: not enough memory\n");
        break;
    case Z_BUF_ERROR:
        fprintf(stderr, "compress error: output buffer too small\n");
        break;
    default:
        fprintf(stderr, "compress error: unknown error code %d\n", ret);
    }
}

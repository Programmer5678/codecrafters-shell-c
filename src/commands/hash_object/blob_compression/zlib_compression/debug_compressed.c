//
// Created by ruz on 3/25/26.
//


#include <stdio.h>
#include <stdlib.h>
#include <zlib.h>
#include "debug_compressed.h"

void debugPrintDecompressed( char* compressed, unsigned long compressedLength ) {
    char* decompressed = malloc(100000);
    if (!decompressed)
    {
        fprintf(stderr, "malloc failed\n");
    }
    unsigned long decompressedMax = 100000; // match malloc size

    z_stream strm = {0};

    if (inflateInit(&strm) != Z_OK)
    {
        fprintf(stderr, "inflateInit failed\n");
        free(decompressed);
    }

    strm.next_in = (Bytef*)compressed;
    strm.avail_in = (uInt)compressedLength;

    strm.next_out = (Bytef*)decompressed;
    strm.avail_out = (uInt)decompressedMax;

    printf("DEBUG: starting inflate\n");
    printf("DEBUG: input size = %zu bytes\n", compressedLength );
    printf("DEBUG: output buffer size = %lu bytes\n", decompressedMax);

    int rc = inflate(&strm, Z_NO_FLUSH);

    printf("DEBUG: inflate returned %d\n", rc);
    printf("DEBUG: total output bytes = %lu\n", strm.total_out);
    printf("DEBUG: remaining input bytes = %u\n", strm.avail_in);
    printf("DEBUG: remaining output space = %u\n", strm.avail_out);

    printf("DEBUG: output: ");
    for (unsigned long i = 0;i < strm.total_out; i++)
    {
        printf("%02x ", (unsigned char)decompressed[i]);
    }
    printf("\n");

    printf("DEBUG: input: ");
    for (size_t i = 0; i < strm.total_in; i++)
    {
        printf("%02x ", (unsigned char)compressed[i]);
    }
    printf("\n");

    inflateEnd(&strm);
    free(decompressed);
}

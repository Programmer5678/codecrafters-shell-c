//
// Created by ruz on 3/25/26.
//

#include "zlib_compression.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
#include "../../blob_header/blob_header.h"

#include "../../../../shared/print_bytes/print_bytes.h"
#include "../compression_error/compression_error.h"
#include "../extract_blob_header/extract_blob_header.h"
// #include "debug_compressed.h"

ErrorCode compressed(unsigned char* contents, size_t contentsLength, unsigned char** result, unsigned long* resultLength)
{
    const unsigned long compressedBound = compressBound(contentsLength) + 100;
    *resultLength = compressedBound;

    *result = malloc(compressedBound);
    if (!*result) {
        fprintf(stderr, "ERROR: malloc failed\n");
        return ERR_FAIL;
    }
    //
    // // --- Debug print BEFORE calling compress ---
    // printf("Calling compress(\n");
    // printf("Calling compress(\n");
    // printf("  dest = pointer %p, value (uninitialized buffer) = ", (void*)*result);
    // for (unsigned long i = 0; i < *resultLength; i++)
    //     printf("%02x ", (unsigned char)(*result)[i]);
    // printf("\n");
    //
    // printf("  destLen / max size = pointer %p, value = %lu\n", (void*)resultLength, *resultLength);
    //
    // printf("  contents = ");
    // for (int i = 0; i < contentsLength; i++)
    //     printf("%02x ", (unsigned char)contents[i]);
    // printf("\n");
    //
    // printf("  contentsLength = %d\n", contentsLength);
    // printf(")\n");

    // --- Actual compress call ---
    int rc = compress(
        (unsigned char*)*result,
        resultLength,
        (unsigned char*)contents,
        contentsLength
    );

    // --- Debug print AFTER compress ---
    // printf("Result: rc = %d, *resultLength = %lu, *result = ", rc, *resultLength);
    // for (unsigned long i = 0; i < *resultLength; i++)
    //     printf("%02x ", (unsigned char)(*result)[i]);
    // printf("\n");


    if (rc != Z_OK)
    {
        print_compress_error(rc);
        free(*result);
        *result = NULL;
        *resultLength = 0;
        return ERR_FAIL;
    }

    // debugPrintDecompressed(*result, *resultLength);

    return ERR_OK;
}



ErrorCode decompress(unsigned char* compressed, unsigned long compressedLength, unsigned long decompressedLength, unsigned char** result)
{
    *result = malloc(decompressedLength);

    unsigned long decompressedSize = decompressedLength;

    // We pass the expected length/boundary to uncompress
    // ( or pointer ). The uncompress fills it with real length
    int rc = uncompress(*result, &decompressedSize, compressed, compressedLength);
    if (rc != 0)
    {
        print_compress_error(rc);
        return ERR_FAIL;
    }

    assert(decompressedSize == decompressedLength);

    return ERR_OK;
}


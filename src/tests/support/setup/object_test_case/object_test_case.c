//
// Created by ruz on 4/3/26.
//

#include "object_test_case.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <criterion/internal/assert.h>
#include "../../../../shared/git_object/header/header.h"

ErrorCode validateCompressionMethod(const unsigned char* contentCompressed, size_t contentCompressedLength)
{
    if ( contentCompressedLength > 2
        && contentCompressed[0] == 0x78
        && contentCompressed[1] == 0x01  )
    {
        fprintf(stderr,
                "Content starts with 0x78 0x01. 0x01 is no compression and is often used by git "
                "when it deems compression not worthwhile. replace 0x01 in test case manually with 0x9c(default compression)."
                "This is what we get when calling c zlib funcs." );
        return ERR_FAIL;
    }
    return ERR_OK;
}

ErrorCode createObjectTestCase(
    GitObjectHandler obj,
    const unsigned char* content, size_t contentLength,
    const unsigned char* contentWithHeader, size_t contentWithHeaderLength,
    const unsigned char* contentCompressed, size_t contentCompressedLength,
    const char* expectedHash,
    ObjectTestCase* result
)
{

    if (!content || !contentWithHeader || !contentCompressed || !expectedHash || !result)
    {
        return ERR_FAIL;
    }

    CHECK (validateCompressionMethod(contentCompressed, contentCompressedLength));

    if (strlen(expectedHash) != 40)
    {
        return ERR_FAIL;
    }

    result->obj = obj;

    result->contentLength = contentLength;
    result->content = malloc(contentLength);
    if (!result->content) goto fail;
    memcpy(result->content, content, contentLength);

    result->contentWithHeaderLength = contentWithHeaderLength;
    result->contentWithHeader = malloc(contentWithHeaderLength);
    if (!result->contentWithHeader) goto fail;
    memcpy(result->contentWithHeader, contentWithHeader, contentWithHeaderLength);

    result->contentCompressedLength = contentCompressedLength;
    result->contentCompressed = malloc(contentCompressedLength);
    if (!result->contentCompressed) goto fail;
    memcpy(result->contentCompressed, contentCompressed, contentCompressedLength);

    // Copy expected hash
    memcpy(result->expectedHash, expectedHash, 40);
    result->expectedHash[40] = '\0';

    return ERR_OK;

fail:
    if (result->content) free(result->content);
    if (result->contentWithHeader) free(result->contentWithHeader);
    if (result->contentCompressed) free(result->contentCompressed);

    return ERR_FAIL;
}

bool equalsObjectTestCase(ObjectTestCase t1, ObjectTestCase t2)
{
    return equalsGitObjectHandler(t1.obj, t2.obj)
        && t1.contentLength == t2.contentLength
        && memcmp(t1.content, t2.content, t1.contentLength) == 0
        && t1.contentWithHeaderLength == t2.contentWithHeaderLength
        && memcmp(t1.contentWithHeader, t2.contentWithHeader, t1.contentWithHeaderLength) == 0
        && t1.contentCompressedLength == t2.contentCompressedLength
        && memcmp(t1.contentCompressed, t2.contentCompressed, t1.contentCompressedLength) == 0
        && strcmp(t1.expectedHash , t2.expectedHash) == 0;
}


void freeObjectTestCase(ObjectTestCase t)
{
    free(t.content);
    free(t.contentWithHeader);
    free(t.contentCompressed);
}


void getContentWithHeader(ObjectTestCase t, unsigned char** result,
                   size_t* resultLen )
{
    addHeader(t.content, t.contentLength,  result, resultLen,
        typeAsStr(t.obj.type) );
}


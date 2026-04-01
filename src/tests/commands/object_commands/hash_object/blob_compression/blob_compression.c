#include <assert.h>
#include <string.h>
#include <criterion/criterion.h>

#include "../../../../support/setup/global_setup/global_setup.h"
#include "../../../../../shared/create_blob_object/blob_compression/blob_compression.h"
#include "../../../../../shared/create_blob_object/git_object_handler/git_object_handler.h"
#include "../../../../../shared/create_blob_object/git_object_type/git_object_type.h"
#include "../../../../support/setup/hash_test_case/test_hash_test_case.h"


Test(test, blobCompress, .init = globalSetup) {

    unsigned char* result;
    unsigned long resultLength;

    const GitObjectHandler obj = { .type = BLOB };

    assert( gitObjectCompress(obj, testHashObject.content, testHashObject.contentLength, &result, &resultLength) == ERR_OK );

    assert(
        resultLength == testHashObject.contentCompressedLength
        );

    assert( memcmp(result,testHashObject.contentCompressed, resultLength ) == 0 );
}


Test(test, blobDecompress, .init = globalSetup)
{
    char* result;
    unsigned long resultLength;

    GitObjectHandler obj = { .type = BLOB };

    assert( gitObjectDecompress(obj, testHashObject.contentCompressed, testHashObject.contentCompressedLength, &result, &resultLength)
        == ERR_OK );

    assert(
        resultLength == testHashObject.contentLength
        );

    assert( memcmp(result,testHashObject.content, resultLength ) == 0 );
}



#include <assert.h>
#include <string.h>
#include <criterion/criterion.h>

#include "../../../support/setup/global_setup/global_setup.h"
#include "../../../../shared/git_object/compression/object_compression.h"
#include "../../../../shared/git_object/handler_module/git_object_handler.h"
#include "../../../../shared/git_object/type_module/git_object_type.h"
#include "../../../support/setup/object_test_case/test_object_test_case.h"


Test(test, blobCompress, .init = globalSetup) {

    unsigned char* result;
    unsigned long resultLength;

    const GitObjectHandler obj = { .type = BLOB };

    assert( gitObjectCompress(obj, testObject.content, testObject.contentLength, &result, &resultLength) == ERR_OK );

    assert(
        resultLength == testObject.contentCompressedLength
        );

    assert( memcmp(result,testObject.contentCompressed, resultLength ) == 0 );
}


Test(test, blobDecompress, .init = globalSetup)
{
    char* result;
    unsigned long resultLength;

    GitObjectHandler obj = { .type = BLOB };

    assert( gitObjectDecompress(obj, testObject.contentCompressed, testObject.contentCompressedLength, &result, &resultLength)
        == ERR_OK );

    assert(
        resultLength == testObject.contentLength
        );

    assert( memcmp(result,testObject.content, resultLength ) == 0 );
}



Test(test, treeCompress, .init = globalSetup) {

    unsigned char* result;
    unsigned long resultLength;

    const GitObjectHandler obj = { .type = TREE };

    assert( gitObjectCompress(obj, testObject3.content, testObject3.contentLength, &result, &resultLength) == ERR_OK );

    assert(
        resultLength == testObject3.contentCompressedLength
        );

    assert( memcmp(result,testObject3.contentCompressed, resultLength ) == 0 );
}


Test(test, treeDecompress, .init = globalSetup)
{
    char* result;
    unsigned long resultLength;

    GitObjectHandler obj = { .type = TREE };

    assert( gitObjectDecompress(obj, testObject3.contentCompressed, testObject3.contentCompressedLength, &result, &resultLength)
        == ERR_OK );

    assert(
        resultLength == testObject3.contentLength
        );

    assert( memcmp(result,testObject3.content, resultLength ) == 0 );
}



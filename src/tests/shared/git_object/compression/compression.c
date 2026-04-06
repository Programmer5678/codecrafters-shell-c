#include <assert.h>
#include <string.h>
#include <criterion/criterion.h>

#include "../../../support/setup/global_setup/global_setup.h"
#include "../../../../shared/git_object/compression/object_compression.h"
#include "../../../../shared/git_object/handler_module/git_object_handler.h"
#include "../../../../shared/git_object/type_module/git_object_type.h"
#include "../../../support/setup/object_test_case/test_object_test_case.h"


static void setupBlobCompress(){
    globalSetup();
    testObjectOps.setup(&fixtures);
}

static void cleanBlobCompress()
{
    testObjectOps.clean(&fixtures);
}

Test(test, blobCompress, .init = setupBlobCompress
    , .fini=cleanBlobCompress
    ) {

    unsigned char* result;
    unsigned long resultLength;

    assert( gitObjectCompress(fixtures.testObject.obj, fixtures.testObject.content, fixtures.testObject.contentLength, &result, &resultLength) == ERR_OK );

    assert(
        resultLength == fixtures.testObject.contentCompressedLength
        );

    assert( memcmp(result,fixtures.testObject.contentCompressed, resultLength ) == 0 );
}



static void setupBlobDecompress(){
    globalSetup();
    testObjectOps.setup(&fixtures);
}

static void cleanBlobDecompress(){
    testObjectOps.clean(&fixtures);
}

Test(test, blobDecompress, .init = setupBlobDecompress, .fini = cleanBlobDecompress)
{

    unsigned char* result;
    unsigned long resultLength;

    assert( gitObjectDecompress(fixtures.testObject.obj, fixtures.testObject.contentCompressed, fixtures.testObject.contentCompressedLength,
        &result, &resultLength)
        == ERR_OK );

    assert(
        resultLength == fixtures.testObject.contentLength
        );

    assert( memcmp(result,fixtures.testObject.content, resultLength ) == 0 );
}








static void setupTreeCompress()
{
    globalSetup();
    testObject3Ops.setup(&fixtures);
}

static void cleanTreeCompress()
{
    testObject3Ops.clean(&fixtures);
}


Test(test, treeCompress, .init = setupTreeCompress, .fini = cleanTreeCompress ) {

    unsigned char* result;
    unsigned long resultLength;

    assert( gitObjectCompress(fixtures.testObject3.obj, fixtures.testObject3.content, fixtures.testObject3.contentLength, &result, &resultLength) == ERR_OK );

    assert(
        resultLength == fixtures.testObject3.contentCompressedLength
        );

    assert( memcmp(result,fixtures.testObject3.contentCompressed, resultLength ) == 0 );
}



static void setupTreeDecompress()
{
    globalSetup();
    testObject3Ops.setup(&fixtures);
}

static void cleanTreeDecompress()
{
    testObject3Ops.clean(&fixtures);
}

Test(test, treeDecompress,.init = setupTreeDecompress, .fini = cleanTreeDecompress )
{
    char* result;
    unsigned long resultLength;

    assert( gitObjectDecompress(fixtures.testObject3.obj, fixtures.testObject3.contentCompressed, fixtures.testObject3.contentCompressedLength, &result, &resultLength)
        == ERR_OK );

    assert(
        resultLength == fixtures.testObject3.contentLength
        );

    assert( memcmp(result,fixtures.testObject3.content, resultLength ) == 0 );
}



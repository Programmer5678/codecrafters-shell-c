//
// Created by ruz on 3/25/26.
//

#include <assert.h>
#include <string.h>
#include <criterion/criterion.h>
#include "../../../../../shared/git_object/compression/zlib_compression/zlib_compression.h"
#include "../../../../support/setup/global_setup/global_setup.h"
#include "../../../../support/setup/object_test_case/test_object_test_case.h"


static void setupCompress(){
    globalSetup();
    testObjectOps.setup(&fixtures);
}

static void cleanCompress(){
    testObjectOps.clean(&fixtures);
}

Test(test, compress
    , .init = setupCompress
    , .fini = cleanCompress
    )
{

    unsigned char* result;
    unsigned long resultLength;

    unsigned char* contentWithHeader;
    size_t contentWithHeaderLength;
    getContentWithHeader( fixtures.testObject, &contentWithHeader, &contentWithHeaderLength );

    cr_assert_eq( compressed( contentWithHeader,contentWithHeaderLength, &result, &resultLength ), ERR_OK );

    free(contentWithHeader);

    cr_assert_eq( resultLength , fixtures.testObject.contentCompressedLength );

    // printBytes(compressedContentsTest, 2);
    // printBytes( result, 2);
    cr_assert( memcmp( fixtures.testObject.contentCompressed , result, resultLength) == 0);
    // assert( memcmp(compressedContentsTest, result, 20) == 0 );
}




static void setupDecompress(){
    globalSetup();
    testObjectOps.setup(&fixtures);
}

static void cleanDecompress(){
    testObjectOps.clean(&fixtures);
}

Test(test, decompress, .init = setupDecompress, .fini=cleanDecompress) {

    Fixtures* f = malloc(sizeof(Fixtures));
    testObjectOps.setup(f);

    unsigned char* result;

    unsigned char* contentWithHeader;
    size_t contentWithHeaderLength;
    getContentWithHeader( fixtures.testObject, &contentWithHeader, &contentWithHeaderLength );

    cr_assert_eq(
        decompress(fixtures.testObject.contentCompressed, fixtures.testObject.contentCompressedLength,
            contentWithHeaderLength , &result), ERR_OK ) ;

    cr_assert_eq(
        memcmp(result, contentWithHeader, contentWithHeaderLength ),
        0
    );

    free(contentWithHeader);
}

//
// Created by ruz on 3/25/26.
//

#include <assert.h>
#include <string.h>
#include <criterion/criterion.h>
#include "../../../../../shared/git_object/compression/zlib_compression/zlib_compression.h"
#include "../../../../support/setup/global_setup/global_setup.h"
#include "../../../../support/setup/object_test_case/test_object_test_case.h"

Test(test, compress, .init = globalSetup)
{
    unsigned char* result;
    unsigned long resultLength;

    cr_assert_eq( compressed( testObject.contentWithHeader, testObject.contentWithHeaderLength, &result, &resultLength ), ERR_OK );
    cr_assert_eq( resultLength , testObject.contentCompressedLength );

    // printBytes(compressedContentsTest, 2);
    // printBytes( result, 2);
    cr_assert( memcmp( testObject.contentCompressed , result, resultLength) == 0);
    // assert( memcmp(compressedContentsTest, result, 20) == 0 );
}


Test(test, decompress, .init = globalSetup) {

    unsigned char* result;

    cr_assert_eq(
        decompress(testObject.contentCompressed, testObject.contentCompressedLength,
            testObject.contentWithHeaderLength , &result), ERR_OK ) ;

    cr_assert_eq(
        memcmp(result, testObject.contentWithHeader, testObject.contentWithHeaderLength ),
        0
    );
}
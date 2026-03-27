//
// Created by ruz on 3/25/26.
//

#include <assert.h>
#include <string.h>
#include <criterion/criterion.h>
#include "../../../../../../shared/create_blob_object/blob_compression/zlib_compression/zlib_compression.h"
#include "../../../../../support/setup/global_setup/global_setup.h"
#include "../../../../../support/setup/hash_test_case/test_hash_test_case.h"

Test(test, compress, .init = globalSetup)
{
    unsigned char* result;
    unsigned long resultLength;

    cr_assert_eq( compressed( testHashObject.contentWithHeader, testHashObject.contentWithHeaderLength, &result, &resultLength ), ERR_OK );
    cr_assert_eq( resultLength , testHashObject.contentCompressedLength );

    // printBytes(compressedContentsTest, 2);
    // printBytes( result, 2);
    cr_assert( memcmp( testHashObject.contentCompressed , result, resultLength) == 0);
    // assert( memcmp(compressedContentsTest, result, 20) == 0 );
}


Test(test, decompress, .init = globalSetup) {

    unsigned char* result;

    cr_assert_eq(
        decompress(testHashObject.contentCompressed, testHashObject.contentCompressedLength,
            testHashObject.contentWithHeaderLength , &result), ERR_OK ) ;

    cr_assert_eq(
        memcmp(result, testHashObject.contentWithHeader, testHashObject.contentWithHeaderLength ),
        0
    );
}
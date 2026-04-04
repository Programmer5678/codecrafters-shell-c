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

    Fixtures* f = malloc(sizeof(Fixtures));
    testObjectOps.setup(f);

    unsigned char* result;
    unsigned long resultLength;

    cr_assert_eq( compressed( f->testObject.contentWithHeader, f->testObject.contentWithHeaderLength, &result, &resultLength ), ERR_OK );
    cr_assert_eq( resultLength , f->testObject.contentCompressedLength );

    // printBytes(compressedContentsTest, 2);
    // printBytes( result, 2);
    cr_assert( memcmp( f->testObject.contentCompressed , result, resultLength) == 0);
    // assert( memcmp(compressedContentsTest, result, 20) == 0 );
}


Test(test, decompress, .init = globalSetup) {

    Fixtures* f = malloc(sizeof(Fixtures));
    testObjectOps.setup(f);

    unsigned char* result;

    cr_assert_eq(
        decompress(f->testObject.contentCompressed, f->testObject.contentCompressedLength,
            f->testObject.contentWithHeaderLength , &result), ERR_OK ) ;

    cr_assert_eq(
        memcmp(result, f->testObject.contentWithHeader, f->testObject.contentWithHeaderLength ),
        0
    );
}
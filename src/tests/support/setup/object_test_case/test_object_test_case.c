//
// Created by ruz on 4/4/26.
//

#include "test_object_test_case.h"

#include <criterion/assert.h>


//
// ErrorCode setToTestObject(ObjectTestCase* t)
// {
//     CHECK(createObjectTestCase(
//         ttestObject.obj,
//         ttestObject.content,
//         ttestObject.contentLength,
//         ttestObject.contentWithHeader,
//         ttestObject.contentWithHeaderLength,
//         ttestObject.contentCompressed,
//         ttestObject.contentCompressedLength,
//         ttestObject.expectedHash,
//         t
//     ));
//
//     return ERR_OK;
// }

static void setupTestObjectFixture(Fixtures* f)
{
    cr_assert_eq(
        createObjectTestCase(
            ttestObject.obj,
            ttestObject.content,
            ttestObject.contentLength,
            ttestObject.contentWithHeader,
            ttestObject.contentWithHeaderLength,
            ttestObject.contentCompressed,
            ttestObject.contentCompressedLength,
            ttestObject.expectedHash,
            &fixtures.testObject),
        ERR_OK
    );

    cr_assert_str_eq(fixtures.testObject.expectedHash, "e80197bd3e5fd8d008837ee106247ef5eccf369f", "failed unexpected");

}

static void cleanTestObjectFixture(Fixtures* f)
{

}

const FixtureOps testObjectOps = {
    .setup = setupTestObjectFixture,
    .clean = cleanTestObjectFixture
};
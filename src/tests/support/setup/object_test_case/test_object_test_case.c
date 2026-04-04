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
            &f->testObject),
        ERR_OK
    );
}

static void cleanTestObjectFixture(Fixtures* f)
{

}

const FixtureOps testObjectOps = {
    .setup = setupTestObjectFixture,
    .clean = cleanTestObjectFixture
};
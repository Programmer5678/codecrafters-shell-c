//
// Created by ruz on 4/4/26.
//

#include "test_object_test_case.h"

#include <stdio.h>
#include <criterion/assert.h>


static void setupTestObjectFixture(Fixtures* fix_s)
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
            &fix_s->testObject),
        ERR_OK
    );

}

static void cleanTestObjectFixture(Fixtures* fix_s)
{
    freeObjectTestCase(fix_s->testObject);
}

const FixtureOps testObjectOps = {
    .setup = setupTestObjectFixture,
    .clean = cleanTestObjectFixture
};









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


static void setupTestObject2Fixture(Fixtures* fix_s)
{
    cr_assert_eq(
        createObjectTestCase(
            ttestObject2.obj,
            ttestObject2.content,
            ttestObject2.contentLength,
            ttestObject2.contentWithHeader,
            ttestObject2.contentWithHeaderLength,
            ttestObject2.contentCompressed,
            ttestObject2.contentCompressedLength,
            ttestObject2.expectedHash,
            &fix_s->testObject2),
        ERR_OK
    );

}

static void cleanTestObject2Fixture(Fixtures* fix_s)
{
    freeObjectTestCase(fix_s->testObject2);
}

const FixtureOps testObject2Ops = {
    .setup = setupTestObject2Fixture,
    .clean = cleanTestObject2Fixture
};







static void setupTestObject3Fixture(Fixtures* fix_s)
{
    cr_assert_eq(
        createObjectTestCase(
            ttestObject3.obj,
            ttestObject3.content,
            ttestObject3.contentLength,
            ttestObject3.contentWithHeader,
            ttestObject3.contentWithHeaderLength,
            ttestObject3.contentCompressed,
            ttestObject3.contentCompressedLength,
            ttestObject3.expectedHash,
            &fix_s->testObject3),
        ERR_OK
    );

}

static void cleanTestObject3Fixture(Fixtures* fix_s)
{
    freeObjectTestCase(fix_s->testObject3);
}

const FixtureOps testObject3Ops = {
    .setup = setupTestObject3Fixture,
    .clean = cleanTestObject3Fixture
};








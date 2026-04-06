//
// Created by ruz on 4/4/26.
//

#include <criterion/criterion.h>   // for cr_assert_*
#include "test_object_test_case.h"


static void setupTempTest(){
    testObjectOps.setup(&fixtures);
}

static void cleanTempTest(){
    testObjectOps.clean(&fixtures);
}


Test(test, tempTest, .init=setupTempTest, .fini=cleanTempTest)
{
    equalsObjectTestCase(ttestObject, fixtures.testObject);
    
    ObjectTestCase testObject2Dup;
    createObjectTestCase(
        testObject2.obj,
        testObject2.content,
        testObject2.contentLength,
        testObject2.contentWithHeader,
        testObject2.contentWithHeaderLength,
        testObject2.contentCompressed,
        testObject2.contentCompressedLength,
        testObject2.expectedHash,
        &testObject2Dup
        );

    equalsObjectTestCase(testObject2, testObject2Dup);
    
    ObjectTestCase testObject3Dup;
    createObjectTestCase(
        testObject3.obj,
        testObject3.content,
        testObject3.contentLength,
        testObject3.contentWithHeader,
        testObject3.contentWithHeaderLength,
        testObject3.contentCompressed,
        testObject3.contentCompressedLength,
        testObject3.expectedHash,
        &testObject3Dup
        );

    equalsObjectTestCase(testObject3, testObject3Dup);
}


static void setupTempTest2(){
    testObjectOps.setup(&fixtures);
}

static void cleanTempTest2(){
    testObjectOps.clean(&fixtures);
}


// Test(test, tempTest2, .init = setupTempTest2, .fini = cleanTempTest2)
// {
//     unsigned char* shouldBeContentWithHeader;
//     size_t shouldBeContentWithHeaderLength;
//     getContentWithHeader( fixtures.testObject, &shouldBeContentWithHeader, &shouldBeContentWithHeaderLength );
//
//     cr_assert_eq( fixtures.testObject.contentWithHeaderLength, shouldBeContentWithHeaderLength);
//     cr_assert_arr_eq( fixtures.testObject.contentWithHeader, shouldBeContentWithHeader, shouldBeContentWithHeaderLength);
//
// }
//

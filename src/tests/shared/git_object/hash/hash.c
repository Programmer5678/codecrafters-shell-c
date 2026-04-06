#include <criterion/criterion.h>
#include "../../../support/setup/global_setup/global_setup.h"
#include "../../../support/setup/object_test_case/test_object_test_case.h"
#include "../../../../shared/git_object/hash/compute_hash.h"
#include "../../../../shared/git_object/header/header.h"

Test(test, addBlobHead, .init = globalSetup) {

    const unsigned char content[] = { 0x09, 0x11, 0xAA, 0x02, 0x00, 0x15 };
    const unsigned char expectedContentWithHeader[] = { 'b', 'l', 'o', 'b', ' ', '6', '\0',
                             0x09, 0x11, 0xAA, 0x02, 0x00, 0x15 }; 

    unsigned char* contentWithHeader;
    size_t contentWithHeaderLen;

    addHeader( content, sizeof(content), &contentWithHeader, &contentWithHeaderLen, "blob");
    cr_assert_eq( contentWithHeaderLen, sizeof(expectedContentWithHeader) );
    cr_assert_arr_eq( contentWithHeader, expectedContentWithHeader, contentWithHeaderLen );
    free(contentWithHeader);
    
} 

Test(test, sha1Hash, .init=globalSetup ){

    enum { RAW_HASH_LENGTH = 20 };

    // char toHash[] = { 'b', 'l' , 'o', 'b', ' ', '6', 0x00, 'H', 'e', 'l', 'l', 'o', '!' };
    unsigned char toHash[] = { 0x09, 0x11, 0xAA, 0x02, 0x00, 0x15, 0x00 , 0x12, 0x44, 0x55 };

    const int length = sizeof(toHash);

    unsigned char hash[ RAW_HASH_LENGTH ];
    // unsigned char expectedHash[ RAW_HASH_LENGTH ] = {
    //     0x05, 0xa6, 0x82, 0xbd, 0x4e, 0x7c, 0x71, 0x17,
    //     0xc5, 0x85, 0x6b, 0xe7, 0x14, 0x2f, 0xea, 0x67,
    //     0x46, 0x54, 0x15, 0xe3
    // };
    unsigned char expectedHash[ RAW_HASH_LENGTH ] = {
        0xf5, 0x35, 0x08, 0x55, 0xe6, 0x8f, 0xf1, 0x55, 
        0xfc, 0xca, 0x50, 0x1a, 0x4d, 0x82, 0x2f, 0xbc, 
        0xa7, 0x57, 0x4a, 0x94
    };  

    sha1Hash( (char*)toHash, length, hash);
    cr_assert_arr_eq(hash, expectedHash, RAW_HASH_LENGTH );
}

Test(test, convertToHexStr, .init = globalSetup) {
    // 20-byte example hash
    const unsigned char rawHash[20] = {
        0x12, 0xab, 0x34, 0xcd, 0x56, 0xef, 0x78, 0x90,
        0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff, 0x01, 0x23,
        0x45, 0x67, 0x89, 0x9a
    };

    char hexStr[41]; // 20 bytes * 2 + 1 for '\0'
    convertToHexStr(rawHash, hexStr);

    // Expected hex string
    const char expected[] = "12ab34cd56ef7890aabbccddeeff01234567899a";

    // Assert equality
    cr_assert_str_eq(hexStr, expected);
}




static void setupComputeBlobHash(){
    globalSetup();
    testObjectOps.setup(&fixtures);
}

static void cleanComputeBlobHash(){
    testObjectOps.clean(&fixtures);
}

Test(test, computeBlobHash,
    .init = setupComputeBlobHash, .fini = cleanComputeBlobHash) {

    char hash[41];
    computeGitObjectHash( fixtures.testObject.obj, fixtures.testObject.content, fixtures.testObject.contentLength, hash);
    cr_assert_str_eq(hash, fixtures.testObject.expectedHash);

}



static void setupComputeTreeHash(){
    globalSetup();
    testObject3Ops.setup(&fixtures);
}

static void cleanComputeTreeHash(){
    testObject3Ops.clean(&fixtures);
}

Test(test, computeTreeHash, .init = setupComputeTreeHash, .fini = cleanComputeTreeHash) {

    char hash[41];
    computeGitObjectHash( fixtures.testObject3.obj, fixtures.testObject3.content, fixtures.testObject3.contentLength, hash);
    cr_assert_str_eq(hash, fixtures.testObject3.expectedHash);

}
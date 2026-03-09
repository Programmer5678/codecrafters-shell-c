
#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

#include "../../../support/setup/create_file_setup/create_file_setup.h"
#include "../../../support/setup/global_setup/global_setup.h"
#include "../../init/init_setup/init_setup.h"
#include "../../../support/assert_run_command/assert_run_command.h"
#include "../../../../run_command/run_command.h"
#include "../../../../shared/string_builder/string_builder.h"
#include "../../../../shared/read_content/read_content.h"
#include "../../../support/setup/hash_test_case/hash_test_case.h"
#include "../../../support/setup/hash_test_case/test_hash_test_case.h"
#include "../../../../commands/hash_object/hash_object.h"

Test(test, addBlobHead, .init = globalSetup) {

    const char content[] = { 0x09, 0x11, 0xAA, 0x02, 0x00, 0x15 };
    const char expectedContentWithHeader[] = { 'b', 'l', 'o', 'b', ' ', '6', '\0',  
                             0x09, 0x11, 0xAA, 0x02, 0x00, 0x15 }; 

    char* contentWithHeader;
    int contentWithHeaderLen;

    addBlobHeader( content, sizeof(content), &contentWithHeader, &contentWithHeaderLen );
    cr_assert_eq( contentWithHeaderLen, sizeof(expectedContentWithHeader) );
    cr_assert_arr_eq( contentWithHeader, expectedContentWithHeader, contentWithHeaderLen );
    free(contentWithHeader);
    
} 

Test(test, sha1Hash, .init=globalSetup ){

    enum { RAW_HASH_LENGTH = 20 };

    // char toHash[] = { 'b', 'l' , 'o', 'b', ' ', '6', 0x00, 'H', 'e', 'l', 'l', 'o', '!' };
    char toHash[] = { 0x09, 0x11, 0xAA, 0x02, 0x00, 0x15, 0x00 , 0x12, 0x44, 0x55 };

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

    sha1Hash( toHash, length, hash);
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

Test(test, applyHash, .init = globalSetup) {

    char hash[41];
    applyHash( testHashObject.content, strlen(testHashObject.content), hash );
    cr_assert_str_eq(hash, testHashObject.expectedHash);

}


static void runGitInit(){

    StringBuilder ignored = emptyStringBuilder();
    gitInitSetup(&ignored);
    freeStringBuilder(ignored);

}

static void assertStdoutMatchesHash( StringBuilder hashObjectStdout , HashTestCase object ){
    char expectedOut[42];  // 40 hex chars + 1 newline + 1 null
    snprintf(expectedOut, sizeof(expectedOut), "%s\n", object.expectedHash);
    cr_assert_str_eq( data(hashObjectStdout), expectedOut, "Recived '%s' but expected '%s'", 
                        data(hashObjectStdout), expectedOut );
}

static void assertGitObject( HashTestCase object ){

    char* objPath = malloc( strlen(".git/objects/") + 2 + 1 + 38 + 1);
    sprintf( objPath, ".git/objects/%.2s/%.38s", object.expectedHash, object.expectedHash+2);

    char* objContent;
    int objContentLength;
    cr_assert_eq( readContent(objPath, &objContent, &objContentLength), ERR_OK);

    cr_assert_str_eq( objContent , object.content );
    free(objContent);
    
}


Test(test, hashObject, .init = globalSetup) {

    char* file = createFileSetup( testHashObject.content, strlen(testHashObject.content) );

    runGitInit();

    StringBuilder hashObjectStdout = emptyStringBuilder();

    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command, &hashObjectStdout);
    free((void*)file);

    assertRunCommandSuccessful(result);
    assertStdoutMatchesHash( hashObjectStdout , testHashObject);

    freeStringBuilder(hashObjectStdout);

    assertGitObject( testHashObject );
    

} 

static int runHashObject(const char* file) {
    
    StringBuilder ignore = emptyStringBuilder();
    
    const char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, command, &ignore);
    freeStringBuilder(ignore);

    return result;
}

Test(test, hashObjectError, .init = globalSetup) {

    runGitInit();

    const char* fakeFile = "abububu.txt";
    int result = runHashObject( fakeFile );
    assertRunCommandFail(result);

}

Test(test, hashObjectTwiceError, .init = globalSetup) {

    runGitInit();

    char* file = createFileSetup( testHashObject.content, strlen(testHashObject.content) );
    runHashObject((const char*)file);
    int secondRunResult = runHashObject((const char*)file);
    assertRunCommandFail( secondRunResult );

}



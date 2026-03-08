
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

static void assertGitObject(  HashTestCase object ){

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



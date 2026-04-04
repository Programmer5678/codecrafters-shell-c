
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
#include "../../init/init_setup/init_setup.h"
#include "../../../support/assert_run_command/assert_run_command.h"
#include "../../../../run_command/run_command.h"
#include "../../../../shared/string_builder/string_builder.h"
#include "../../../../shared/read_content/read_content.h"
#include "../../../support/setup/object_test_case/object_test_case.h"
#include "../../../support/setup/object_test_case/test_object_test_case.h"
#include "../../../../shared/git_object/create/create_object.h"
#include "../../../support/setup/global_setup/global_setup.h" 

static void runGitInit(){

    StringBuilder ignored = emptyStringBuilder();
    gitInitSetup(&ignored);
    freeStringBuilder(ignored);

}

static void assertStdoutMatchesHash( StringBuilder hashObjectStdout , ObjectTestCase object ){
    char expectedOut[42];  // 40 hex chars + 1 newline + 1 null
    snprintf(expectedOut, sizeof(expectedOut), "%s\n", object.expectedHash);
    cr_assert_str_eq( data(hashObjectStdout), expectedOut, "Recived '%s' but expected '%s'", 
                        data(hashObjectStdout), expectedOut );
}

static void assertGitObject( ObjectTestCase object ){

    char* objPath = malloc( strlen(".git/objects/") + 2 + 1 + 38 + 1);
    sprintf( objPath, ".git/objects/%.2s/%.38s", object.expectedHash, object.expectedHash+2);

    unsigned char* objCompressedContent;
    size_t objCompressedContentLength;
    cr_assert_eq( readContent(objPath, &objCompressedContent, &objCompressedContentLength), ERR_OK);
    cr_assert( memcmp(objCompressedContent , object.contentCompressed, objCompressedContentLength ) == 0 );
    free(objCompressedContent);
    
}


Test(test, hashObject, .init = globalSetup) {

    Fixtures* f = malloc(sizeof(Fixtures));
    testObjectOps.setup(f);

    char* file = writeFileSetup( f->testObject.content, f->testObject.contentLength );

    runGitInit();

    StringBuilder hashObjectStdout = emptyStringBuilder();

    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command, &hashObjectStdout);
    free((void*)file);

    assertRunCommandSuccessful(result);
    assertStdoutMatchesHash( hashObjectStdout , f->testObject);

    freeStringBuilder(hashObjectStdout);

    assertGitObject( f->testObject );
    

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





static void properSetup()
{
    globalSetup();
    testObjectOps.setup(&fix);
}

Test(test, hashObjectTwice, .init = properSetup) {

    runGitInit();

    char* file = writeFileSetup( fix.testObject.content, fix.testObject.contentLength );
    runHashObject((const char*)file);
    int secondRunResult = runHashObject((const char*)file);
    assertRunCommandSuccessful( secondRunResult );

}



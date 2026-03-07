
#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

#include "create_file_setup/create_file_setup.h"
#include "../../../support/setup/global_setup/global_setup.h"
#include "../../../support/setup/hash_object/test_hash_object.h"
#include "../../init/init_setup/init_setup.h"
#include "../../../support/assert_run_command/assert_run_command.h"
#include "../../../../run_command/run_command.h"
#include "../../../../shared/string_builder/string_builder.h"
#include "../../../../shared/read_content/read_content.h"

static void runGitInit(){

    StringBuilder ignored = emptyStringBuilder();
    gitInitSetup(&ignored);
    freeStringBuilder(ignored);

}

static void assertStdoutMatchesHash( StringBuilder hashObjectStdout  ){
    char expectedOut[42];  // 40 hex chars + 1 newline + 1 null
    snprintf(expectedOut, sizeof(expectedOut), "%s\n", testHashObject.expectedHash);
    cr_assert_str_eq( data(hashObjectStdout), expectedOut, "Recived '%s' but expected '%s'", 
                        data(hashObjectStdout), expectedOut );
}

static void assertGitObject(){

    char* objPath = malloc( strlen(".git/objects/") + 2 + 1 + 38 + 1);
    sprintf( objPath, ".git/objects/%.2s/%.38s", testHashObject.expectedHash, testHashObject.expectedHash+2);

    char* objContent;
    cr_assert_eq( readContent(objPath, &objContent), ERR_OK);
    cr_assert_str_eq( objContent , testHashObject.content );
}


Test(test, hashObject, .init = globalSetup) {

    char* file = createFileSetup( testHashObject.content );

    runGitInit();

    StringBuilder hashObjectStdout = emptyStringBuilder();

    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command, &hashObjectStdout);
    assertRunCommandSuccessful(result);
    assertStdoutMatchesHash( hashObjectStdout );
    freeStringBuilder(hashObjectStdout);

    assertGitObject();
    
    // //Do we rehash? nah we make sure thhat in hash/ we have the content
    free((void*)file);

}

Test(test, hashObjectError, .init = globalSetup) {

    runGitInit();

    StringBuilder ignore = emptyStringBuilder();
    const char* fakeFile = "abububu.txt";
    const char* command[] = {"git", "hash-object", "-w", fakeFile};
    int result = runCommand(4, command, &ignore);
    assertRunCommandFail(result);

}

Test(test, hashObjectTwice, .init = globalSetup) {

    char* file = createFileSetup( testHashObject.content );

    runGitInit();

    StringBuilder ignore = emptyStringBuilder();
    char* command[] = {"git", "hash-object", "-w", file};
    runCommand(4, (const char**)command, &ignore);

    int secondRunResult = runCommand(4, (const char**)command, &ignore);
    assertRunCommandFail( secondRunResult );

    freeStringBuilder(ignore);

}




#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

#include "../../support/setup/global_setup/global_setup.h"
#include "../../support/setup/hash_object/test_hash_object.h"
#include "../init/init_setup/init_setup.h"
#include "../../support/assert_run_command/assert_run_command.h"
#include "create_file_setup/create_file_setup.h"
#include "../../../run_command/run_command.h"
#include "../../../shared/string_builder/string_builder.h"

Test(test, hashObject, .init = globalSetup) {

    char* file = createFileSetup(testHashObject.content);
    StringBuilder stdoutBuffer = emptyStringBuilder();
    gitInitSetup(&stdoutBuffer);
    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command, &stdoutBuffer);
    freeStringBuilder(stdoutBuffer);
    assertRunCommandSuccessful(result);

    // char expectedOut[42];  // 40 hex chars + 1 newline + 1 null
    // snprintf(expectedOut, sizeof(expectedOut), "%s\n", testHashObject.expectedHash);

    // cr_assert_stdout_eq_str(expectedOut,
    //     "Expected hash-object to output '%s'", testHashObject.expectedHash);

    // cr_get_stdout();

    // testHashObject.expectedHash; // Just to make sure we reference the expected hash and it doesn't get optimized result, since we're not directly asserting on it here.

    // //Do we rehash? nah we make sure thhat in hash/ we have the content
    free((void*)file);

}



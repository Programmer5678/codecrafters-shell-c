
#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

//Fix these inits --> moved this file from tests/test.c to tests/commands/hash_object/hash_object.c
#include "../../shared/setup/global_setup/global_setup.h"
#include "../../shared/setup/hash_object/test_hash_object.h"
#include "../init/init_setup/init_setup.h"
#include "../../shared/assert_run_command/assert_run_command.h"
#include "create_file_setup/create_file_setup.h"
#include "../../../run_command/run_command.h"

Test(test, hashObject, .init = globalSetup) {

    gitInitSetup();

    char* file = createFileSetup(testHashObject.content);

    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command);
    assertRunCommandSuccessful(result);

    free((void*)file);

}



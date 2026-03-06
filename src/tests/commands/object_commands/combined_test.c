#include <criterion/criterion.h>   // for cr_assert_*
#include <stdlib.h>                // for malloc, free
#include <string.h>                // for strlen, strcpy, etc.

#include "../../../shared/string_builder/string_builder.h"        // for StringBuilder, emptyStringBuilder, freeStringBuilder, data()
#include "../../../run_command/run_command.h"           // for runCommand()  // need to include this
#include "../init/init_setup/init_setup.h"        // for gitInitSetup() // need to include this
#include "hash_object/create_file_setup/create_file_setup.h"     // for createFileSetup() // need to include this
#include "../../support/setup/hash_object/test_hash_object.h"     // for testHashObject // need to include this or define struct
#include "../../support/setup/global_setup/global_setup.h"

Test(test, combinedHashCat, .init = globalSetup) {

    char* file = createFileSetup( testHashObject.content );

    StringBuilder ignored = emptyStringBuilder();
    gitInitSetup(&ignored);
    char* hashCommand[] = {"git", "hash-object", "-w", file};
    runCommand(4, (const char**)hashCommand, &ignored);
    freeStringBuilder(ignored);

    free((void*)file);

    StringBuilder catStdout = emptyStringBuilder();
    const char* catCommand[] = {"git", "cat-file", "-p", testHashObject.expectedHash };
    int result = runCommand(4, catCommand, &catStdout );
    cr_assert_str_eq(data(catStdout), testHashObject.content);
    freeStringBuilder(catStdout);

}

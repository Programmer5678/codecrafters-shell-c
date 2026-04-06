#include <criterion/criterion.h>   // for cr_assert_*
#include <stdlib.h>                // for malloc, free
#include <string.h>                // for strlen, strcpy, etc.

#include "../../../shared/string_builder/string_builder.h"        // for StringBuilder, emptyStringBuilder, freeStringBuilder, data()
#include "../../../run_command/run_command.h"           // for runCommand()  // need to include this
#include "../init/init_setup/init_setup.h"        // for gitInitSetup() // need to include this
#include "../../support/setup/create_file_setup/create_file_setup.h"     // for writeFileSetup() // need to include this
#include "../../support/setup/object_test_case/test_object_test_case.h"     // for testObject // need to include this or define struct
#include "../../support/setup/global_setup/global_setup.h"
#include "../../support/setup/object_test_case/test_object_test_case.h"

static void runGitInit() {
    StringBuilder ignored = emptyStringBuilder();
    gitInitSetup(&ignored);
    freeStringBuilder(ignored);
}

static void runHashNewFile(unsigned char* content, size_t contentLength){
    StringBuilder ignored = emptyStringBuilder();
    char* file = writeFileSetup( content, contentLength );
    char* hashCommand[] = {"git", "hash-object", "-w", file};
    runCommand(4, (const char**)hashCommand, &ignored);
    freeStringBuilder(ignored);
    free((void*)file);
}

static void assertStdoutMatchFileContent( StringBuilder catStdout, ObjectTestCase testObject){
    cr_assert( memcmp( data(catStdout), testObject.content, testObject.contentLength) == 0 );
}




static void setupCombinedHashCat(){
    globalSetup();
    testObjectOps.setup(&fixtures);
}

static void cleanCombinedHashCat(){
    testObjectOps.clean(&fixtures);
}

Test(test, combinedHashCat, .init = setupCombinedHashCat,
    .fini = cleanCombinedHashCat ) {

    runGitInit();
    runHashNewFile( fixtures.testObject.content, fixtures.testObject.contentLength );

    StringBuilder catStdout = emptyStringBuilder();

    const char* catCommand[] = {"git", "cat-file", "-p", fixtures.testObject.expectedHash };
    runCommand(4, catCommand, &catStdout );
    
    assertStdoutMatchFileContent(catStdout, fixtures.testObject);

    freeStringBuilder(catStdout);

}

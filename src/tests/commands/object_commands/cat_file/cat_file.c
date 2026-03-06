#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect
#include "../../../support/setup/global_setup/global_setup.h"
#include "../../init/init_setup/init_setup.h"
#include "create_object_setup/create_object_setup.h"
#include "../../../support/setup/hash_object/test_hash_object.h"
#include "../../../support/assert_run_command/assert_run_command.h"
#include "../../../../run_command/run_command.h"
#include "../../../../shared/string_builder/string_builder.h"


//Lets be honest about the following test
// Tests that cat file can read the contents properly, not the hashing logic
//That we should test inside the hash-object test
// And in an all-encompassing integration test that runs hash-object and then cat-file on the same object and checks the output
Test(test, catFile, .init = globalSetup) {

    StringBuilder ignore = emptyStringBuilder();
    gitInitSetup(&ignore);
    freeStringBuilder(ignore);

    char* objectFilePath = createObjectSetup(testHashObject);

    StringBuilder catFileStdout = emptyStringBuilder();

    const char* command[] = {"git", "cat-file", "-p", testHashObject.expectedHash };
    int result = runCommand(4, command, &catFileStdout );
    
    assertRunCommandSuccessful(result);

    FILE* objectFileRead = fopen(objectFilePath, "r");
    cr_assert_not_null(objectFileRead, "Expected object file %s to exist", objectFilePath);
    free(objectFilePath);

    //assert file content = content after cat file. well this should be case before anyways.
    fseek(objectFileRead, 0, SEEK_END);
    long fileSize = ftell(objectFileRead);
    fseek(objectFileRead, 0, SEEK_SET);
    
    char* contents = malloc(fileSize + 1);
    fread(contents, 1, fileSize, objectFileRead);
    contents[fileSize] = '\0';
    
    cr_assert_str_eq( contents, data(catFileStdout) );

    // cr_assert_str_eq(buffer, testHashObject.content, "Expected cat-file to output '%s' but got '%s'",
    //     testHashObject.content, buffer);

    free(contents);
    freeStringBuilder(catFileStdout);
    fclose(objectFileRead);

}



    
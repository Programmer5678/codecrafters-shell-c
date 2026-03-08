#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "../../shared/read_content/read_content.h"
#include "../commands/object_commands/hash_object/create_file_setup/create_file_setup.h"
#include "../support/setup/global_setup/global_setup.h"

Test(test, readContent, .init = globalSetup) {

    char content[] = "example";
    const size_t contentLength = strlen(content);
    char* newFile = createFileSetup(content);

    char* newFileContent;
    int newFileContentLength;
    cr_assert_eq ( readContent( newFile, &newFileContent, &newFileContentLength ), 0 );
    cr_assert_str_eq(newFileContent, content);
    cr_assert_eq(newFileContentLength, contentLength, "Expected %i recieved new file content length %i.", 
                contentLength, newFileContentLength);

    free(newFile);
}
#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "../../shared/read_content/read_content.h"
#include "../support/setup/create_file_setup/create_file_setup.h"
#include "../support/setup/global_setup/global_setup.h"

Test(test, readContent, .init = globalSetup) {

    unsigned char content[] = {
        0x13, 0x7A, 0x00, 0xFF, 0x42, 0x9C, 
        0x10, 0xE1, 0x6D, 0x02, 0xB7, 0x5A
    };
    const size_t contentLength = sizeof(content);
    char* newFile = writeFileSetup(content, contentLength );

    unsigned char* newFileContent;
    size_t newFileContentLength;
    cr_assert_eq ( readContent( newFile, &newFileContent, &newFileContentLength ), 0 );
    cr_assert( memcmp(newFileContent, content, newFileContentLength) == 0);
    cr_assert_eq(newFileContentLength, contentLength, "Expected %zu recieved new file content length %zu.",
                contentLength, newFileContentLength);

    free(newFile);
}
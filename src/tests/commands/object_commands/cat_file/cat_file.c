#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect

#include "../../../../shared/create_blob_object/blob_compression/blob_compression.h"
#include "../../../support/setup/global_setup/global_setup.h"
#include "../../init/init_setup/init_setup.h"
#include "create_object_setup/create_object_setup.h"
#include "../../../support/setup/hash_test_case/test_hash_test_case.h"
#include "../../../support/assert_run_command/assert_run_command.h"
#include "../../../../run_command/run_command.h"
#include "../../../../shared/string_builder/string_builder.h"
#include "../../../../shared/read_content/read_content.h"


static void assertContentExpected(
    const char* actual,
    size_t actualLen,
    const HashTestCase* tc)
{
    cr_assert_eq(actualLen, tc->contentCompressedLength);
    cr_assert(memcmp(actual, tc->contentCompressed, actualLen) == 0);
}

static void assertStdoutExpected(
    const char* contents,
    size_t contentsLength,
    const StringBuilder* stdoutBuf)
{
    cr_assert(memcmp(contents, data(*stdoutBuf), contentsLength) == 0);
}

//Lets be honest about the following test
// Tests that cat file can read the contents properly, not the hashing logic
//That we should test inside the hash-object test
// And in an all-encompassing integration test that runs hash-object and then cat-file on the same object and checks the output
Test(test, catFile, .init = globalSetup)
{
    StringBuilder ignore = emptyStringBuilder();
    gitInitSetup(&ignore);
    freeStringBuilder(ignore);

    char* objectFilePath = createObjectSetup(testHashObject2);

    StringBuilder catFileStdout = emptyStringBuilder();

    const char* command[] = {"git", "cat-file", "-p", testHashObject2.expectedHash};
    int result = runCommand(4, command, &catFileStdout);

    assertRunCommandSuccessful(result);

    unsigned char* compressedContents;
    size_t compressedContentsLength;
    cr_assert_eq(readContent(objectFilePath, &compressedContents, &compressedContentsLength), ERR_OK,
                 "Failed read from git object.");
    free(objectFilePath);
    //We need to assert this equals the compressed

    assertContentExpected(
        compressedContents,
        compressedContentsLength,
        &testHashObject2);

    const GitObjectHandler obj = { .type = BLOB };

    unsigned char* contents;
    size_t contentsLength;
    gitObjectDecompress(obj, compressedContents, compressedContentsLength, &contents, &contentsLength);
    free(compressedContents);

    assertStdoutExpected(
        contents,
        contentsLength,
        &catFileStdout);

    free(contents);
    freeStringBuilder(catFileStdout);
}


Test(test, catFileError, .init = globalSetup)
{
    StringBuilder ignore = emptyStringBuilder();
    gitInitSetup(&ignore);

    const char* fakeHash = "a3c2567f9e1d4b8c0f6a2e9d7c3b1f8e4d6a9b2c";
    const char* command[] = {"git", "cat-file", "-p", fakeHash};
    int result = runCommand(4, command, &ignore);

    assertRunCommandFail(result);

    freeStringBuilder(ignore);
}

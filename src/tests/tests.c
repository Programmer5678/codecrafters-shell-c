#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

#include "../run_command/run_command.h"
#include "../shared/read_content/read_content.h"
#include "shared/setup/global_setup/global_setup.h"
#include "shared/setup/hash_object/test_hash_object.h"
#include "commands/init/setup/init_setup.h"
#include "shared/assert_run_command/assert_run_command.h"

Test(test, helloWorld) {
    int result = 1 + 1;
    cr_assert_eq(result, 2, "Expected 1 + 1 to equal 2, but got %d", result);
}


static char* createFileSetup(const char* content) {

    char filePath[] = "/tmp/testfileXXXXXX";
    int fd = mkstemp(filePath);
    if (fd == -1) {
        fprintf(stderr, "Failed to create temporary file: %s\n", strerror(errno));
        exit(1);
    }

    write(fd, content, strlen(content));
    close(fd);

    return strdup(filePath);
}

Test(test, hashObject, .init = globalSetup) {

    gitInitSetup();

    char* file = createFileSetup(testHashObject.content);

    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command);
    assertRunCommandSuccessful(result);

    free((void*)file);

}






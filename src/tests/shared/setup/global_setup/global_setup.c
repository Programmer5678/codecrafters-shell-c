#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <criterion/redirect.h>

#include "global_setup.h"

void globalSetup() {

    char testRepo[] = "/tmp/mytestXXXXXX";

    if (mkdtemp(testRepo) == NULL) {
        fprintf(stderr, "Failed to create temporary directory: %s\n", strerror(errno));
        exit(1);
    }

    if (chdir(testRepo) != 0 ) {
        fprintf(stderr, "Failed to change directory to test-repo: %s\n", strerror(errno));
        exit(1);
    }

    cr_redirect_stderr();
    // cr_redirect_stdout();
}
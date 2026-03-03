#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>


Test(test, helloWorld) {
    int result = 1 + 1;
    cr_assert_eq(result, 2, "Expected 1 + 1 to equal 2, but got %d", result);
}

void setup() {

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
    cr_redirect_stdout();
}

void assertDirEmpty(const char* dirPath) {
    
    DIR* dir = opendir(dirPath);
    cr_assert_not_null(dir, "Expected directory %s to exist", dirPath);

    struct dirent** entries;
    int num_entries = scandir(dirPath, &entries, NULL, alphasort);
    for( int i = 0; i < num_entries; i++) {
        free(entries[i]);
    }
    free(entries);

    cr_assert_eq(num_entries, 2, "Expected directory %s to have 2 entries (., ..) but found %d", dirPath, num_entries);

}

void assertGitDirStructure() {
    DIR* dir = opendir(".git");
    cr_assert_not_null(dir, "Expected .git directory to exist after running init command");

    struct dirent** entries;
    int num_entries = scandir(".git", &entries, NULL, alphasort);
    cr_assert_eq(num_entries, 5, "Expected 5 entries in .git directory(., .., HEAD, objects, refs) - but found %d", num_entries);

    cr_assert_str_eq(entries[0]->d_name, ".");
    cr_assert_str_eq(entries[1]->d_name, "..");
    cr_assert_str_eq(entries[2]->d_name, "HEAD");
    cr_assert_eq(entries[2]->d_type, DT_REG, "Expected HEAD to be a file");
    cr_assert_str_eq(entries[3]->d_name, "objects");
    cr_assert_eq(entries[3]->d_type, DT_DIR, "Expected objects to be a directory");
    cr_assert_str_eq(entries[4]->d_name, "refs");
    cr_assert_eq(entries[4]->d_type, DT_DIR, "Expected refs to be a directory");


    for( int i = 0; i < num_entries; i++) {
        free(entries[i]);
    }
    free(entries);

    closedir(dir);
}

void assertRunCommandSuccessful(int result) {
    cr_assert_eq(result, 0, "Expected runCommand to return 0, but got %d", result);
}


Test(test, runCommand,  .init = setup) {
    
    const char* command[] = {"git", "init"};
    int result = runCommand(2, command );

    assertRunCommandSuccessful(result);
    assertGitDirStructure();
    assertDirEmpty(".git/objects");
    assertDirEmpty(".git/refs");

}

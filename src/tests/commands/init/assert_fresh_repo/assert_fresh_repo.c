#include <criterion/criterion.h>  // cr_assert_*
#include <dirent.h>               // DIR, opendir, scandir, struct dirent, alphasort
#include <stdlib.h>               // free
#include <string.h>               // strcmp (used internally by Criterion string asserts)

#include "assert_fresh_repo.h"

static void assertDirEmpty(const char* dirPath) {
    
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

static void assertGitDirStructure() {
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

void assertFreshRepo() {
    assertGitDirStructure();
    assertDirEmpty(".git/objects");
    assertDirEmpty(".git/refs");
}
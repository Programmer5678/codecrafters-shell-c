#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

#include "run_command/run_command.h"
#include "shared/read_content/read_content.h"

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

int gitInitSetup(){
    const char* command[] = {"git", "init"};
    return runCommand(2, command );
}

typedef struct {
    char content[256];
    char expectedHash[41];
} HashObject;


const HashObject testHashObject = {
    .content = "Hello!",
    .expectedHash = "69342c5c39e5ae5f0077aecc32c0f81811fb8193"
};



Test(test, gitInit,  .init = setup) {
    
    int result = gitInitSetup();

    assertRunCommandSuccessful(result);
    assertGitDirStructure();
    assertDirEmpty(".git/objects");
    assertDirEmpty(".git/refs");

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

Test(test, hashObject, .init = setup) {

    gitInitSetup();

    char* file = createFileSetup(testHashObject.content);

    char* command[] = {"git", "hash-object", "-w", file};
    int result = runCommand(4, (const char**)command);
    assertRunCommandSuccessful(result);

    free((void*)file);

}




char* createObjectSetup (HashObject obj) {

    char objectDirPath[256];
    snprintf(objectDirPath, sizeof(objectDirPath), ".git/objects/%.2s", obj.expectedHash);

    const char* file = obj.expectedHash + 2;
    char objectFilePath[256];
    snprintf(objectFilePath, sizeof(objectFilePath), "%s/%.38s", objectDirPath, file);

    if( mkdir(objectDirPath, 0755) && errno != EEXIST) {
        fprintf(stderr, "Failed to create object directory %s: %s\n", objectDirPath, strerror(errno));
        exit(1);
    }
    FILE* objectFile = fopen(objectFilePath, "w");
    if (objectFile == NULL) {
        fprintf(stderr, "Failed to create object file %s: %s\n", objectFilePath, strerror(errno));
        exit(1);
    }
    fprintf(objectFile, "%s", obj.content);
    fclose(objectFile);

    return strdup(objectFilePath);
}

//Lets be honest about the following test
// Tests that cat file can read the contents properly, not the hashing logic
//That we should test inside the hash-object test
// And in an all-encompassing integration test that runs hash-object and then cat-file on the same object and checks the output
Test(test, catFile, .init = setup) {

    gitInitSetup();
    char* objectFilePath = createObjectSetup(testHashObject);

    const char* command[] = {"git", "cat-file", "-p", testHashObject.expectedHash };
    int result = runCommand(4, command );
    assertRunCommandSuccessful(result);

    FILE* objectFileRead = fopen(objectFilePath, "r");
    cr_assert_not_null(objectFileRead, "Expected object file %s to exist", objectFilePath);
    free(objectFilePath);
    
    fseek(objectFileRead, 0, SEEK_END);
    long fileSize = ftell(objectFileRead);
    fseek(objectFileRead, 0, SEEK_SET);
    
    char* buffer = malloc(fileSize + 1);
    fread(buffer, 1, fileSize, objectFileRead);
    buffer[fileSize] = '\0';
    
    cr_assert_str_eq(buffer, testHashObject.content, "Expected cat-file to output '%s' but got '%s'",
        testHashObject.content, buffer);

    free(buffer);
    fclose(objectFileRead);

}



// FILE* f = fopen(objectDirPath, "");
// opendir(objectDirPath);
// cr_assert_not_null(f, "Expected object directory %s to exist", objectDirPath);
// closedir(f);
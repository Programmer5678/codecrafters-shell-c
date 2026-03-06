#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "init.h"

static ErrorCode create_dirs() {

    if (mkdir(".git", 0755) == -1 || 
        mkdir(".git/objects", 0755) == -1 || 
        mkdir(".git/refs", 0755) == -1) {
        fprintf(stderr, "Failed to create directories: %s\n", strerror(errno));
        return ERR_FAIL;
    }

    return ERR_OK;

}

static ErrorCode create_headfile() {

    FILE *headFile = fopen(".git/HEAD", "w");
    if (headFile == NULL) {
        fprintf(stderr, "Failed to create .git/HEAD file: %s\n", strerror(errno));
        return ERR_FAIL;
    }

    fprintf(headFile, "ref: refs/heads/main\n");
    fclose(headFile);

    return ERR_OK;
}       

ErrorCode gitInit(StringBuilder* stdoutBuffer){
    // You can use print statements as follows for debugging, they'll be visible when running tests.
    fprintf(stderr, "Logs from your program will appear here!\n");

    CHECK( create_dirs() );
    CHECK( create_headfile() );

    *stdoutBuffer = append(*stdoutBuffer, "Initialized git directory\n");

    return ERR_OK;
}
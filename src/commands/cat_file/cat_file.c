#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cat_file.h"
#include "../../shared/read_content/read_content.h"
#include "../../shared/git_object_path/git_object_path.h"
#include "../../shared/file/file_exists/file_exists.h"


ErrorCode assertPrettyFlag(const char** argv) {
    const char* flag = argv[2];
    if (strcmp(flag, "-p") != 0) {
        fprintf(stderr, "Expected -p flag for cat-file command\n");
        return ERR_FAIL;
    }

    return ERR_OK;
}   

ErrorCode gitCatFile(const char** argv, StringBuilder* stdoutBuffer ) {
    CHECK( assertPrettyFlag(argv) );

    const char* hashArg = argv[3];

    if (strlen(hashArg) != 40) {
        fprintf(stderr, "Invalid hash length: %s\n", hashArg);
        return ERR_FAIL;
    }
    GitObjectPath path = makeGitObjectPath(hashArg);

    char* fullPath;
    CHECK( getFullPath(path, &fullPath) );

    if ( !fileExists(fullPath) ) {
        fprintf(stderr, "Object file %s does not exist.\n", fullPath);
        free(fullPath);
        return ERR_FAIL;
    }

    char* contents; 
    int contentsLength;
    CHECK( readContent(fullPath, &contents, &contentsLength) );
    *stdoutBuffer = append(*stdoutBuffer, contents);

    free(contents);
    free(fullPath);

    return ERR_OK;
}

//
// Created by ruz on 3/27/26.
//

#include "hash_object.h"
#include "../../shared/create_blob_object/create_blob_object.h"

static void outputHash( StringBuilder* stdoutBuffer, char* hash ){
    *stdoutBuffer = append(*stdoutBuffer, hash);
    *stdoutBuffer = append(*stdoutBuffer, "\n");
}

static ErrorCode assertWriteFlag(const char** argv) {
    const char* flag = argv[2];
    if (strcmp(flag, "-w") != 0) {
        fprintf(stderr, "Expected -w flag for hash-object command\n");
        return ERR_FAIL;
    }

    return ERR_OK;
}

ErrorCode gitHashObject( const char** argv, StringBuilder* stdoutBuffer){

    CHECK( assertWriteFlag(argv) );

    const char* fileArg = argv[3];

    char* hash;
    CHECK( createBlobObject(fileArg, &hash) );

    outputHash(stdoutBuffer, hash);

    return ERR_OK;

}
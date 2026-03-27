#include <stdio.h>
#include <string.h>
#include "run_command.h"
#include "../commands/cat_file/cat_file.h"
#include "../commands/init/init.h"
#include "../shared/create_blob_object/create_blob_object.h"
#include "../commands/write_tree/write_tree.h"

ErrorCode assertArgc( int argc , int val){

    if(argc != val){
        printf("Expected %i args, found %i\n", argc, val);
        return ERR_FAIL;
    }
    return ERR_OK;
}

int runCommand(int argc, const char** argv, StringBuilder* stdoutBuffer) {
    // Disable output buffering
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    if (argc < 2) {
        fprintf(stderr, "Usage: ./your_program.sh <command> [<args>]\n");
        return ERR_FAIL;
    }
    
    const char *command = argv[1];

    if (strcmp(command, "init") == 0) {
        CHECK( assertArgc(argc, 2) );
        CHECK( gitInit( stdoutBuffer) );        
    } else if(strcmp(command, "hash-object") == 0){
        CHECK( assertArgc(argc, 4) );
        CHECK( gitHashObject(argv, stdoutBuffer) );
    } else if (strcmp(command, "cat-file") == 0) {
        CHECK( assertArgc(argc, 4) );
        CHECK( gitCatFile(argv, stdoutBuffer) );
    }
    else if ( strcmp(command, "write-tree") == 0)
    {
        CHECK( assertArgc(argc, 2) );
        CHECK( gitWriteTree(argv, stdoutBuffer) );
    }
    else {
        fprintf(stderr, "Unknown command %s\n", command);
        return ERR_FAIL;
    }
    
    return ERR_OK;
}


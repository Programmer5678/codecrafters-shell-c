#include <stdio.h>
#include <string.h>
#include "run_command.h"
#include "../commands/cat_file/cat_file.h"
#include "../commands/init/init.h"
#include "../commands/hash_object/hash_object.h"
#include "../shared/read_content/read_content.h"
#include "../shared/git_object_path/git_object_path.h"
#include "../shared/file/file_exists/file_exists.h"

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
        CHECK( gitInit(stdoutBuffer) );        
    } else if(strcmp(command, "hash-object") == 0){
        CHECK( gitHashObject(argv, stdoutBuffer) );
    } else if (strcmp(command, "cat-file") == 0) {
        CHECK( gitCatFile(argv, stdoutBuffer) );
    }
    
    else {
        fprintf(stderr, "Unknown command %s\n", command);
        return ERR_FAIL;
    }
    
    return ERR_OK;
}


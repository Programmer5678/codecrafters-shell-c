#include <stdio.h>
#include <string.h>
#include "main.h"
#include "commands/cat_file.h"
#include "commands/init.h"
#include "commands/hash_object.h"
#include "shared/read_content.h"
#include "shared/git_object_path.h"
#include "shared/file_exists.h"

int runCommand(int argc, const char** argv) {
    // Disable output buffering
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    if (argc < 2) {
        fprintf(stderr, "Usage: ./your_program.sh <command> [<args>]\n");
        return ERR_FAIL;
    }
    
    const char *command = argv[1];

    if (strcmp(command, "init") == 0) {
        CHECK( gitInit() );        
    } else if(strcmp(command, "hash-object") == 0){
        CHECK( gitHashObject(argv) );
    } else if (strcmp(command, "cat-file") == 0) {
        CHECK( gitCatFile(argv) );
    }
    
    else {
        fprintf(stderr, "Unknown command %s\n", command);
        return ERR_FAIL;
    }
    
    return ERR_OK;
}

// int main(int argc, const char** argv) {
//     return runCommand(argc, argv);
// }

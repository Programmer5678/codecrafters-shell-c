//
// Created by ruz on 3/26/26.
//

#include "write_tree.h"

#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "../../shared/create_blob_object/create_blob_object.h"



typedef enum
{
    REG_FILE = 100644,
    EXEC_FILE = 100755,
    // DIR=040000
} gitMode;


static gitMode getMode(struct dirent* entry)
{
    struct stat st;
    stat(entry->d_name, &st);

    gitMode mode;
    if (st.st_mode & S_IXUSR)
    {
        mode = EXEC_FILE;
    }
    else
    {
        mode = REG_FILE;
    }
    return mode;
}



typedef enum {
    BLOB
    // ,TREE
} gitObjectType;

static char* asStr(gitObjectType type)
{
    if ( type == BLOB )
    {
        return "blob";
    }
    else
    {
        return "SHIT";
    }
}

//ls
// loop and create blob for each file
// content = ...
// hash content and write object ...
ErrorCode gitWriteTree(const char** argv, StringBuilder* stdoutBuffer)
{
    DIR* dir = opendir(".");
    if (!dir) return ERR_FAIL;

    struct dirent* entry;

    while ((entry = readdir(dir)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0
            || strcmp(entry->d_name, ".git") == 0)
        {
            continue;
        }

        if (entry->d_type == DT_DIR)
        {
            fprintf(stderr, "Didnt implement write-tree for directory yet");
            return ERR_FAIL;
        }


        gitMode mode = getMode(entry);
        gitObjectType type = BLOB;

        char* hash;
        CHECK( createBlobObject(entry->d_name, &hash) );

        printf("Mode: %i, Type: %s, Hash: %s, Name: %s\n", mode, asStr(type), hash, entry->d_name);

        free(hash);
    }

    closedir(dir);
    return ERR_OK;
}

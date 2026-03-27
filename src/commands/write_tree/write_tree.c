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


typedef enum
{
    BLOB
    // ,TREE
} gitObjectType;

static char* asStr(gitObjectType type)
{
    if (type == BLOB)
    {
        return "blob";
    }
    else
    {
        return "SHIT";
    }
}


bool isSkipableEntry(struct dirent* entry)
{
    return strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0
        || strcmp(entry->d_name, ".git") == 0;
}


typedef struct
{
    gitMode mode;
    gitObjectType type;
    char* hash;
    char* name;
} gitTreeEntry;

void printTreeEntry(gitTreeEntry d, StringBuilder* stdoutBuffer)
{
    size_t sLength = snprintf(NULL, 0, "Mode: %i, Type: %s, Hash: %s, Name: %s\n", d.mode, asStr(d.type), d.hash,
                              d.name) + 1;
    char* s = malloc(sLength);
    snprintf(s, sLength, "Mode: %i, Type: %s, Hash: %s, Name: %s\n", d.mode, asStr(d.type), d.hash, d.name);
    *stdoutBuffer = append(*stdoutBuffer, s);
}


static size_t size( DIR* dir)
{
    size_t result = 0;

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) // next entry
    {
        result++;
    }

    rewinddir(dir);

    return result;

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

    gitTreeEntry* entries = malloc(size(dir) * sizeof(gitTreeEntry));
    size_t index = 0;

    while ((entry = readdir(dir)) != NULL) // next entry
    {
        if (isSkipableEntry(entry))
        {
            continue;
        }

        if (entry->d_type == DT_DIR)
        {
            fprintf(stderr, "Didnt implement write-tree for directory yet");
            return ERR_FAIL;
        }

        char* hash;
        CHECK(createBlobObject(entry->d_name, &hash));

        gitTreeEntry d = {
            .mode = getMode(entry),
            .type = BLOB,
            .hash = hash,
            .name = entry->d_name
        };

        entries[index] = d;
        index++;
    }

    for (size_t i = 0; i < index; i++)
    {
        gitTreeEntry d = entries[i];
        printTreeEntry(d, stdoutBuffer);
        free(d.hash);
    }

    closedir(dir);
    return ERR_OK;
}

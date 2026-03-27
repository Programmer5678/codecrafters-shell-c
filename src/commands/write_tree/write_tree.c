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

void printTreeEntry2(gitTreeEntry d, StringBuilder* stdoutBuffer)
{
    size_t sLength = snprintf(NULL, 0, "Mode: %i, Type: %s, Hash: %s, Name: %s\n", d.mode, asStr(d.type), d.hash,
                              d.name) + 1;
    char* s = malloc(sLength);
    snprintf(s, sLength, "Mode: %i, Type: %s, Hash: %s, Name: %s\n", d.mode, asStr(d.type), d.hash, d.name);
    *stdoutBuffer = append(*stdoutBuffer, s);
}

void printTreeEntry(gitTreeEntry d, StringBuilder* stdoutBuffer)
{
    size_t len = snprintf(
        NULL, 0,
        "%06d %s %s\t%s\n",
        d.mode,
        asStr(d.type),
        d.hash,
        d.name
    ) + 1;

    char* s = malloc(len);

    snprintf(
        s, len,
        "%06d %s %s\t%s\n",
        d.mode,
        asStr(d.type),
        d.hash,
        d.name
    );

    *stdoutBuffer = append(*stdoutBuffer, s);
}


static size_t size(DIR* dir)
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

void freeGitTreeEntry(gitTreeEntry d)
{
    free(d.name);
    free(d.hash);
}


typedef struct
{
    gitTreeEntry* list;
    size_t length;
} Stack;

Stack newStack(size_t size)
{
    return (Stack){malloc(size * sizeof(gitTreeEntry)), 0};
}

void push(Stack* s, gitTreeEntry entry)
{
    (*s).list[(*s).length] = entry;
    (*s).length++;
}

size_t length(Stack s)
{
    return s.length;
}

gitTreeEntry nth(Stack s, size_t i)
{
    return s.list[i];
}

void freeStack(Stack s)
{
    free(s.list);
}


ErrorCode createBlobs(DIR* dir, Stack* result)
{
    *result = newStack(
        size(dir) * sizeof(gitTreeEntry)
    );

    struct dirent* entry;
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
            .name = strdup(entry->d_name)
        };

        push(result, d);
    }
    return ERR_OK;
}

void printEntries(Stack treeEntries, StringBuilder* stdoutBuffer)
{
    for (size_t i = 0; i < length(treeEntries); i++)
    {
        gitTreeEntry d = nth(treeEntries, i);
        printTreeEntry(d, stdoutBuffer);
        freeGitTreeEntry(d);
    }
}

//ls
// loop and create blob for each file
// content = ...
// hash content and write object...
ErrorCode gitWriteTree(const char** argv, StringBuilder* stdoutBuffer)
{
    DIR* dir = opendir(".");
    if (!dir) return ERR_FAIL;

    Stack treeEntries;
    CHECK(createBlobs(dir, &treeEntries));

    printEntries(treeEntries, stdoutBuffer);

    freeStack(treeEntries);

    closedir(dir);
    return ERR_OK;
}

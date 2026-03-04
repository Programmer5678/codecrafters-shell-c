#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <openssl/sha.h>
#include "main.h"

#define CHECK(return_code) do { \
    int rc = (return_code); \
    if (rc != 0) \
        return rc; \
} while(0)

typedef enum {
    ERR_OK = 0,
    ERR_FAIL = 1
} ErrorCode;



ErrorCode create_dirs() {

    if (mkdir(".git", 0755) == -1 || 
        mkdir(".git/objects", 0755) == -1 || 
        mkdir(".git/refs", 0755) == -1) {
        fprintf(stderr, "Failed to create directories: %s\n", strerror(errno));
        return ERR_FAIL;
    }

    return ERR_OK;

}

ErrorCode create_headfile() {

    FILE *headFile = fopen(".git/HEAD", "w");
    if (headFile == NULL) {
        fprintf(stderr, "Failed to create .git/HEAD file: %s\n", strerror(errno));
        return ERR_FAIL;
    }

    fprintf(headFile, "ref: refs/heads/main\n");
    fclose(headFile);

    return ERR_OK;
}

int getFileSize(FILE* file) {
    
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    return fileSize;
}

ErrorCode allocateBuffer(int size, char** out) {
    *out = malloc(size);

    if (*out == NULL) {
        fprintf(stderr, "Failed to allocate memory: %s\n", strerror(errno)); 
        return ERR_FAIL;
    }

    return ERR_OK;
}

ErrorCode openFile(const char* filePath, const char* mode, FILE** out) {

    *out = fopen(filePath, mode);
    if (*out == NULL) {
        fprintf(stderr, "Failed to open file %s: %s\n", filePath, strerror(errno));
        return ERR_FAIL;
    }
    return ERR_OK;
}

ErrorCode readContent(const char* filePath, char** out) {

    FILE* file;
    if (openFile(filePath, "rb", &file) != ERR_OK) {
        return ERR_FAIL;
    }
    
    int fileSize = getFileSize(file);

    if (allocateBuffer(fileSize, out) != ERR_OK) {
        fclose(file);
        return ERR_FAIL;
    }

    fread(*out, 1, fileSize, file);
    fclose(file);
        
    return ERR_OK;
}

void convertToHex(const unsigned char* rawHash, char* hexHash) {
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) {
        unsigned char* cur = hexHash + (i * 2);
        sprintf(cur, "%02x", rawHash[i]);
    }
    hexHash[SHA_DIGEST_LENGTH * 2] = '\0'; // Null-terminate the string
}

void applyHash(const char* content, char* hash) {
    

    unsigned char rawHash[SHA_DIGEST_LENGTH*2];
    SHA1((unsigned char*)content, strlen(content), rawHash);

    convertToHex(rawHash, hash);
}





typedef struct{
    char dir[3];
    char file[39];
} GitObjectPath;

GitObjectPath makeGitObjectPath(const char* hash) {
    GitObjectPath path;
    strncpy( path.dir, hash, sizeof(path.dir) - 1 );
    path.dir[sizeof(path.dir) - 1] = '\0'; // Null-terminate the directory string
    strncpy(path.file, hash + 2, sizeof(path.file) - 1);
    path.file[sizeof(path.file) - 1] = '\0'; // Null-terminate the file string
    return path;
}

ErrorCode getFullDir(GitObjectPath path, char** out) {

    const char* PREFIX = ".git/objects/";

    const size_t len = snprintf(NULL, 0, ".git/objects/%s", path.dir) + 1; // +1 for null terminator
    *out= malloc(len);

    if (*out == NULL) {
        fprintf(stderr, "Failed to allocate memory for object directory path: %s\n", strerror(errno));
        return ERR_FAIL;
    }
    snprintf(*out, len, ".git/objects/%s", path.dir);
    return ERR_OK;
}

ErrorCode getFullPath(GitObjectPath path, char** out) {

    const size_t len = snprintf(NULL, 0, ".git/objects/%s/%s", path.dir, path.file) + 1;
    *out = malloc(len);
    if (*out == NULL) {
        fprintf(stderr, "Failed to allocate memory for object path: %s\n", strerror(errno));
        return ERR_FAIL;
    }
    snprintf(*out, len, ".git/objects/%s/%s", path.dir, path.file);
    return ERR_OK;
}

int fileExists(const char *path) {
    FILE *file = fopen(path, "r"); // try opening for reading
    if (file) {
        fclose(file); // file exists, close it
        return 1;
    }
    return 0; // file doesn't exist
}


ErrorCode assertWriteFlag(const char** argv) {
    const char* flag = argv[2];
    if (strcmp(flag, "-w") != 0) {
        fprintf(stderr, "Expected -w flag for hash-object command\n");
        return ERR_FAIL;
    }

    return ERR_OK;
}

ErrorCode assertPrettyFlag(const char** argv) {
    const char* flag = argv[2];
    if (strcmp(flag, "-p") != 0) {
        fprintf(stderr, "Expected -p flag for cat-file command\n");
        return ERR_FAIL;
    }

    return ERR_OK;
}   






int runCommand(int argc, const char *argv[]) {
    // Disable output buffering
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    if (argc < 2) {
        fprintf(stderr, "Usage: ./your_program.sh <command> [<args>]\n");
        return ERR_FAIL;
    }
    
    const char *command = argv[1];

    if (strcmp(command, "init") == 0) {
        // You can use print statements as follows for debugging, they'll be visible when running tests.
        fprintf(stderr, "Logs from your program will appear here!\n");

        CHECK( create_dirs() );
        CHECK(create_headfile());

        printf("Initialized git directory\n");

    } else if(strcmp(command, "hash-object") == 0){

        CHECK( assertWriteFlag(argv) );

        const char* fileArg = argv[3];

        char* contents; 
        CHECK( readContent(fileArg, &contents) );

        char hash[SHA_DIGEST_LENGTH * 2 + 1];
        applyHash(contents, hash);
        GitObjectPath path = makeGitObjectPath(hash);

        char* fullDir; 
        CHECK( getFullDir(path, &fullDir) );


        if (mkdir(fullDir, 0755) == -1 && errno != EEXIST) {
            fprintf(stderr, "Failed to create directory %s: %s\n", fullDir, strerror(errno));
            free(contents);
            free(fullDir);
            return ERR_FAIL;
        }

        free(fullDir);



        char* fullPath;
        CHECK( getFullPath(path, &fullPath) );
        if ( fileExists(fullPath) ) {
            fprintf(stderr, "Object file %s already exists, skipping creation.\n", fullPath);
        }

        else{ 

            FILE* objectFile = fopen(fullPath, "w");
            
            if (objectFile == NULL) {
                fprintf(stderr, "Failed to create object file %s: %s\n", fullPath, strerror(errno));
                free(contents);
                free(fullPath);
                return ERR_FAIL;
            }
            fprintf(objectFile, "%s", contents);
            fclose(objectFile);

            printf("%s\n    ", hash);
        }   

        free(contents);
        free(fullPath);
    } else if (strcmp(command, "cat-file") == 0) {
        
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
        CHECK( readContent(fullPath, &contents) );
        printf("%s", contents);

        free(contents);
        free(fullPath);

    }
    
    else {
        fprintf(stderr, "Unknown command %s\n", command);
        return ERR_FAIL;
    }
    
    return ERR_OK;
}

// int main(int argc, const char *argv[]) {
//     return runCommand(argc, argv);
// }

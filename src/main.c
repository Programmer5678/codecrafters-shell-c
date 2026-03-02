#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <openssl/sha.h>


void create_dirs() {

    if (mkdir(".git", 0755) == -1 || 
        mkdir(".git/objects", 0755) == -1 || 
        mkdir(".git/refs", 0755) == -1) {
        fprintf(stderr, "Failed to create directories: %s\n", strerror(errno));
        exit(1);
    }

}

void create_headfile() {

    FILE *headFile = fopen(".git/HEAD", "w");
    if (headFile == NULL) {
        fprintf(stderr, "Failed to create .git/HEAD file: %s\n", strerror(errno));
        exit(1);
    }

    fprintf(headFile, "ref: refs/heads/main\n");
    fclose(headFile);
}

int getFileSize(FILE* file) {
    
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    return fileSize;
}

char* allocateBuffer(int size) {
    char* buffer = malloc(size);
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory: %s\n", strerror(errno)); 
        exit(1);
    }
    return buffer;
}

FILE* openFile(const char* filePath, const char* mode) {
    FILE* file = fopen(filePath, mode);
    if (file == NULL) {
        fprintf(stderr, "Failed to open file %s: %s\n", filePath, strerror(errno));
        exit(1);
    }
    return file;
}

char* readContent(const char* filePath) {

    FILE* file = openFile(filePath, "rb");
    
    int fileSize = getFileSize(file);

    char* contents = allocateBuffer(fileSize);
    fread(contents, 1, fileSize, file);
    fclose(file);
        
    return contents;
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

char* getFullDir(GitObjectPath path) {

    const char* PREFIX = ".git/objects/";

    const size_t len = snprintf(NULL, 0, ".git/objects/%s", path.dir) + 1; // +1 for null terminator
    char* fullDir = malloc(len);
    if (fullDir == NULL) {
        fprintf(stderr, "Failed to allocate memory for object directory path: %s\n", strerror(errno));
        exit(1);
    }
    snprintf(fullDir, len, ".git/objects/%s", path.dir);
    return fullDir;
}

char* getFullPath(GitObjectPath path) {

    const size_t len = snprintf(NULL, 0, ".git/objects/%s/%s", path.dir, path.file) + 1;
    char* fullDir = malloc(len);
    if (fullDir == NULL) {
        fprintf(stderr, "Failed to allocate memory for object path: %s\n", strerror(errno));
        exit(1);
    }
    snprintf(fullDir, len, ".git/objects/%s/%s", path.dir, path.file);
    return fullDir;
}

int file_exists(const char *path) {
    FILE *file = fopen(path, "r"); // try opening for reading
    if (file) {
        fclose(file); // file exists, close it
        return 1;
    }
    return 0; // file doesn't exist
}

int main(int argc, char *argv[]) {
    // Disable output buffering
    setbuf(stdout, NULL);
    setbuf(stderr, NULL);

    if (argc < 2) {
        fprintf(stderr, "Usage: ./your_program.sh <command> [<args>]\n");
        return 1;
    }
    
    const char *command = argv[1];

    if (strcmp(command, "init") == 0) {
        // You can use print statements as follows for debugging, they'll be visible when running tests.
        fprintf(stderr, "Logs from your program will appear here!\n");

        create_dirs();
        create_headfile();

        printf("Initialized git directory\n");

    } else if(strcmp(command, "hash-object") == 0){
        const char* fileArg = argv[2];
        char* contents = readContent(fileArg);

        char hash[SHA_DIGEST_LENGTH * 2 + 1];
        applyHash(contents, hash);
        GitObjectPath path = makeGitObjectPath(hash);
        // printf(hash);

        char* fullDir = getFullDir(path);

        if (mkdir(fullDir, 0755) == -1 && errno != EEXIST) {
            fprintf(stderr, "Failed to create directory %s: %s\n", fullDir, strerror(errno));
            free(contents);
            exit(1);
        }

        char* fullPath = getFullPath(path);
        if ( file_exists(fullPath) ) {
            fprintf(stderr, "Object file %s already exists, skipping creation.\n", fullPath);
        }

        else{ 

            FILE* objectFile = fopen(fullPath, "w");
            
            if (objectFile == NULL) {
                fprintf(stderr, "Failed to create object file %s: %s\n", fullPath, strerror(errno));
                free(contents);
                exit(1);
            }
            fprintf(objectFile, "%s", contents);
            fclose(objectFile);

            printf("%s\n", hash);
        }   

        free(contents);
        free(fullPath);
    } else {
        fprintf(stderr, "Unknown command %s\n", command);
        return 1;
    }
    
    return 0;
}

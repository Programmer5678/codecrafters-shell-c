#include "hash_object.h"
#include "../../shared/read_content/read_content.h"
#include "../../shared/file/file_exists/file_exists.h"
#include "../../shared/string_builder/string_builder.h"

static void convertToHex(const unsigned char* rawHash, char* hexHash) {
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) {
        unsigned char* cur = hexHash + (i * 2);
        sprintf(cur, "%02x", rawHash[i]);
    }
    hexHash[SHA_DIGEST_LENGTH * 2] = '\0'; // Null-terminate the string
}

static void printArr(const char* list, int len){
    printf("%s", "List: ");
    for( int i = 0; i < len; i++ ) {
        printf(" 0x%x, ", list[i] );
    }
}



void addBlobHeader(const char* content, int contentLength, char** result, int* resultLen) {

    const int UPPER_BOUND_NUM_DIGITS = 100;

    *result = malloc(
        strlen( "blob " ) +
        UPPER_BOUND_NUM_DIGITS +
        contentLength
    );

    int headerLen = sprintf( *result, "blob %i", contentLength );
    memcpy( *result + strlen(*result) + sizeof("") , content, contentLength );

    *resultLen = headerLen + contentLength + 1;

}


static void applyHash(const char* content, int contentLength, char* hash) {
    

    unsigned char rawHash[SHA_DIGEST_LENGTH*2];


    char* contentWithHeader;
    int contentWithHeaderLen;
    addBlobHeader( content, contentLength, &contentWithHeader, &contentWithHeaderLen );

    printf("Start content:");
    printArr(content, contentLength);
    
    printf("End content:");
    printArr(contentWithHeader, contentWithHeaderLen );

    exit(-1);

    puts("SHITE");

    SHA1((unsigned char*)contentWithHeader, 
    contentWithHeaderLen
    , rawHash);

    free(contentWithHeader);

    puts(rawHash);

    convertToHex(rawHash, hash);

    puts("SHITE3");

}


void testy() {
    const char content[] = { 0x09, 0x11, 0xAA, 0x02, 0x00, 0x15 };
    int contentLength = 6;
    char* hash = "";
    
    applyHash( content, contentLength, hash );

    // puts(hash);
}


static ErrorCode getFullDir(GitObjectPath path, char** result) {

    const char* PREFIX = ".git/objects/";

    const size_t len = snprintf(NULL, 0, ".git/objects/%s", path.dir) + 1; // +1 for null terminator
    *result= malloc(len);

    if (*result == NULL) {
        fprintf(stderr, "Failed to allocate memory for object directory path: %s\n", strerror(errno));
        return ERR_FAIL;
    }
    snprintf(*result, len, ".git/objects/%s", path.dir);
    return ERR_OK;
}

static ErrorCode assertWriteFlag(const char** argv) {
    const char* flag = argv[2];
    if (strcmp(flag, "-w") != 0) {
        fprintf(stderr, "Expected -w flag for hash-object command\n");
        return ERR_FAIL;
    }

    return ERR_OK;
}

static ErrorCode createDir(GitObjectPath path, char* contents){
    char* fullDir; 
    CHECK( getFullDir(path, &fullDir) );

    if (mkdir(fullDir, 0755) == -1 && errno != EEXIST) {
        fprintf(stderr, "Failed to create directory %s: %s\n", fullDir, strerror(errno));
        free(contents);
        free(fullDir);
        return ERR_FAIL;
    }

    free(fullDir);

    return ERR_OK;
}

static ErrorCode err_already_exists(const char* fullPath) {
    fprintf(stderr, "Object file %s already exists, skipping creation.\n", fullPath);
    return ERR_FAIL;
}

static ErrorCode createFile(const char* fullPath, const char* contents) {
    FILE* objectFile = fopen(fullPath, "w");
    
    if (objectFile == NULL) {
        fprintf(stderr, "Failed to create object file %s: %s\n", fullPath, strerror(errno));
        return ERR_FAIL;
    }
    fprintf(objectFile, "%s", contents);
    fclose(objectFile);
    return ERR_OK;
}   

ErrorCode gitHashObject( const char** argv, StringBuilder* stdoutBuffer){

    CHECK( assertWriteFlag(argv) );

    const char* fileArg = argv[3];

    char* contents; 
    int contentsLength;
    CHECK( readContent(fileArg, &contents, &contentsLength) );

    char hash[SHA_DIGEST_LENGTH * 2 + 1];
    applyHash(contents, contentsLength, hash);

    puts(hash);


    GitObjectPath path = makeGitObjectPath(hash);

    CHECK( createDir(path, contents) );
    
    char* fullPath;
    CHECK( getFullPath(path, &fullPath) );

    if ( fileExists(fullPath) ) {
        CHECK( err_already_exists(fullPath) );
    }

    else{ 
        CHECK( createFile(fullPath, contents) );

        *stdoutBuffer = append(*stdoutBuffer, hash);
        *stdoutBuffer = append(*stdoutBuffer, "\n");
    }   

    free(contents);
    free(fullPath);

    return ERR_OK;

}




#include <zlib.h>
#include <assert.h>
#include <stdbool.h>

#include "hash_object.h"
#include "../../shared/read_content/read_content.h"
#include "../../shared/file/file_exists/file_exists.h"
#include "../../shared/string_builder/string_builder.h"
#include "compute_blob_hash/compute_blob_hash.h"
#include "blob_compression/blob_compression.h"
#include "blob_compression/zlib_compression/zlib_compression.h"
#include "blob_header/blob_header.h"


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

static ErrorCode createDir(GitObjectPath path){
    char* fullDir; 
    CHECK( getFullDir(path, &fullDir) );

    if (mkdir(fullDir, 0755) == -1 && errno != EEXIST) {
        fprintf(stderr, "Failed to create directory %s: %s\n", fullDir, strerror(errno));
        free(fullDir);
        return ERR_FAIL;
    }

    free(fullDir);

    return ERR_OK;
}

static void print_already_exists(const char* fullPath) {
    printf( "Object file %s already exists, skipping creation.\n", fullPath);
}

static ErrorCode writeFile(const char* fullPath, char* contents, unsigned long contentsLength) {
    FILE* objectFile = fopen(fullPath, "wb");
    
    if (objectFile == NULL) {
        fprintf(stderr, "Failed to create object file %s: %s\n", fullPath, strerror(errno));
        free( (void*)contents );
        return ERR_FAIL;
    }
    fwrite(contents, sizeof(char), contentsLength, objectFile);

    fclose(objectFile);
    return ERR_OK;
}   



static void outputHash( StringBuilder* stdoutBuffer, char* hash ){
    *stdoutBuffer = append(*stdoutBuffer, hash);
    *stdoutBuffer = append(*stdoutBuffer, "\n");
}






ErrorCode createBlobObject(const char* fileName, char** hashResult)
{
    unsigned char* contents;
    int contentsLength;
    CHECK( readContent(fileName, &contents, &contentsLength));

    char* hash = malloc(20 * 2 + 1);
    *hashResult = hash;
    computeBlobHash(contents, contentsLength, hash);

    GitObjectPath path = makeGitObjectPath(hash);

    CHECK( createDir(path) );

    char* fullPath;
    CHECK( getFullPath(path, &fullPath) );

    if ( fileExists(fullPath) ) {
        print_already_exists(fullPath);
        free(contents);
        free(fullPath);
    }

    else
    {
        unsigned char* contentWithHeader;
        size_t contentWithHeaderLen;
        addBlobHeader( contents, contentsLength, &contentWithHeader, &contentWithHeaderLen );
        free(contents);

        unsigned char* compressedContent;
        unsigned long compressedContentLength;
        compressed( contentWithHeader, contentWithHeaderLen, &compressedContent, &compressedContentLength );

        free(contentWithHeader);

        // CHECK( writeFile( fullPath, contents, contentsLength ) );
        CHECK( writeFile( fullPath, compressedContent, compressedContentLength ) );

        free(compressedContent);
        free(fullPath);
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




#include <zlib.h>
#include <assert.h>
#include <stdbool.h>

#include "hash_object.h"
#include "../../shared/read_content/read_content.h"
#include "../../shared/file/file_exists/file_exists.h"
#include "../../shared/string_builder/string_builder.h"
#include "compute_blob_hash/compute_blob_hash.h"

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

static ErrorCode err_already_exists(const char* fullPath) {
    fprintf(stderr, "Object file %s already exists, skipping creation.\n", fullPath);
    return ERR_FAIL;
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











void print_compress_error(int ret) {
    switch (ret) {
        case Z_MEM_ERROR:
            fprintf(stderr, "compress error: not enough memory\n");
            break;
        case Z_BUF_ERROR:
            fprintf(stderr, "compress error: output buffer too small\n");
            break;
        default:
            fprintf(stderr, "compress error: unknown error code %d\n", ret);
    }
}

void print_uncompress_error(int ret) {
    switch (ret) {
        case Z_MEM_ERROR:
            fprintf(stderr, "uncompress error: not enough memory\n");
            break;
        case Z_BUF_ERROR:
            fprintf(stderr, "uncompress error: output buffer too small\n");
            break;
        case Z_DATA_ERROR:
            fprintf(stderr, "uncompress error: corrupted or incomplete compressed data\n");
            break;
        default:
            fprintf(stderr, "uncompress error: unknown error code %d\n", ret);
    }
}

ErrorCode compressed(char* contents, int contentsLength, char** result, unsigned long* resultLength){

    const unsigned long compressedBound = compressBound( contentsLength );
    *resultLength = compressedBound;
    // compress func requries you to pass compressBound as starting val
    
    *result = malloc( compressedBound );

    int rc = compress(
        (unsigned char*) *result,
        resultLength,
        (unsigned char*) contents,
        contentsLength
    );

    if( rc != 0 ) {
        print_compress_error( rc );
        return ERR_FAIL;
    }
    
    return ERR_OK;

}

ErrorCode decompress(char* compressed, unsigned long compressedLength, unsigned long decompressedLength, char** result ){

    *result = malloc( decompressedLength );
    
    unsigned long resultLength = decompressedLength;

    // We pass the expected length/boundary to uncompress
    // ( or pointer ). The uncompress fills it with real length
    int rc = uncompress( *result, &resultLength, compressed, compressedLength );
    if( rc != 0 ) {
        print_compress_error( rc );
        return ERR_FAIL;
    }

    assert( resultLength == decompressedLength  );
    
    return ERR_OK;

}








static ErrorCode err_not_start_blob() {
    fprintf(stderr, "Couldnt find short header starting with 'blob'\n");
    return ERR_FAIL;
}

static ErrorCode err_no_header_end() {
    fprintf(stderr, "Couldnt find short header ending in null byte\n");
    return ERR_FAIL;
}

static bool startsWithBlob(const char *buf) {
    return memcmp(buf, "blob", 4) == 0;
}

static ErrorCode calculateHeaderLength(
    char *buffer,
    unsigned long maxHeaderLength,
    unsigned long *resultLength
) {

    unsigned char *headerEnd = memchr(buffer, 0x00, maxHeaderLength);

    if (headerEnd == NULL) {
        return err_no_header_end();
    }

    *resultLength = headerEnd - (unsigned char *)buffer;
    return ERR_OK;
}


static ErrorCode inflateStreamBlobHeader(
    char *compressed,
    unsigned long compressedLength,
    char *outBuffer,
    unsigned long outBufferSize
) {

    z_stream strm = {0};

    if (inflateInit(&strm) != Z_OK) {
        fprintf(stderr, "inflateInit failed\n");
        return ERR_FAIL;
    }

    strm.next_in = (Bytef *)compressed;
    strm.avail_in = compressedLength;

    strm.next_out = (Bytef *)outBuffer;
    strm.avail_out = outBufferSize;

    int rc = inflate(&strm, Z_NO_FLUSH);

    inflateEnd(&strm);

    if (rc != Z_OK && rc != Z_STREAM_END) {
        print_compress_error(rc);
        return ERR_FAIL;
    }

    return ERR_OK;
}


ErrorCode extractBlobHeader(
    char *compressed,
    unsigned long compressedLength,
    char **result,
    unsigned long *resultLength
) {

    const int UPPER_BOUND_NUM_DIGITS = 100;
    const int maxHeaderLength = strlen("blob ") + UPPER_BOUND_NUM_DIGITS;

    *result = malloc(maxHeaderLength);

    if (*result == NULL) {
        fprintf(stderr, "malloc failed\n");
        return ERR_FAIL;
    }

    CHECK (inflateStreamBlobHeader(
            compressed,
            compressedLength,
            *result,
            maxHeaderLength
        ) != ERR_OK) ;

    if (!startsWithBlob(*result)) {
        return err_not_start_blob();
    }

    CHECK(calculateHeaderLength(
            *result,
            maxHeaderLength,
            resultLength
        ) );

    return ERR_OK;
}


void testy() {
    char contents[100] = {
    'b','l','o','b',' ','9','2','\0',
    0x5a,0x21,0x7c,0x03,0xa9,0x4e,0x11,0x6b,0x92,0x3f,
    0x8d,0x44,0xf1,0x0a,0x77,0x5c,0xb2,0x9e,0x61,0x14,
    0xcd,0x73,0x2a,0x88,0x0f,0x5d,0x31,0xa4,0x6e,0xd2,
    0x19,0x47,0x83,0xbc,0x2f,0x55,0xe1,0x6c,0x90,0x3a,
    0x7e,0x12,0xb7,0x4b,0x29,0x68,0xfa,0x05,0x9c,0x3d,
    0x74,0xa1,0x2e,0x6f,0x81,0xc3,0x18,0x5b,0xde,0x42,
    0x97,0x24,0x6a,0xb9,0x0c,0x5e,0x31,0x8f,0xd4,0x26,
    0x70,0xab,0x1d,0x63,0x94,0xce,0x48,0x2b,0x75,0xf0,
    0x16,0x59,0x82,0x3c,0xad,0x67,0x0e,0x41,0x9b,0x2d,
    0x73, 0x11
    };

    int contentsLength = sizeof(contents);


    char* compressedContent;
    unsigned long compressedContentLength;

    assert( compressed( contents, contentsLength,  &compressedContent, &compressedContentLength ) == ERR_OK );

    char* header;
    unsigned long headerLength;
    assert( extractBlobHeader( compressedContent, compressedContentLength, &header, &headerLength ) == ERR_OK );

    assert( memcmp( header, "blob 92", headerLength ) == 0);
    


    
    char* decompressedContent;
    assert( decompress( compressedContent, compressedContentLength, contentsLength, &decompressedContent) == ERR_OK );

    assert( memcmp(contents, decompressedContent, contentsLength)  ==  0  );

}




ErrorCode gitHashObject( const char** argv, StringBuilder* stdoutBuffer){

    CHECK( assertWriteFlag(argv) );

    const char* fileArg = argv[3];

    char* contents; 
    int contentsLength;
    CHECK( readContent(fileArg, &contents, &contentsLength) );

    char hash[20 * 2 + 1];
    computeBlobHash(contents, contentsLength, hash);

    GitObjectPath path = makeGitObjectPath(hash);

    CHECK( createDir(path) );
    
    char* fullPath;
    CHECK( getFullPath(path, &fullPath) );

    if ( fileExists(fullPath) ) {
        CHECK( err_already_exists(fullPath) );
    }

    else{ 

        char* compressedContent;
        unsigned long compressedContentLength;
        compressed(contents, contentsLength, &compressedContent, &compressedContentLength );

        CHECK( writeFile( fullPath, compressedContent, compressedContentLength ) );   

        free(compressedContent);     
        outputHash(stdoutBuffer, hash);
    }   

    free(contents);
    free(fullPath);

    return ERR_OK;

}




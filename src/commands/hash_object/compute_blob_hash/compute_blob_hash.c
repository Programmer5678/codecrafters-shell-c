#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "compute_blob_hash.h"
#include "../blob_header/blob_header.h"

void convertToHexStr(const unsigned char* rawHash, char* hexHash) {
    for (int i = 0; i < 20; i++) {
        unsigned char* cur = hexHash + (i * 2);
        sprintf(cur, "%02x", rawHash[i]);
    }
    hexHash[20 * 2] = '\0'; // Null-terminate the string
}



void sha1Hash(char* toHash, int length, char* result){
    SHA1((unsigned char*)toHash, 
    length
    , result);
}

void computeBlobHash(const char* content, int contentLength, char* hash) {
    
    unsigned char rawHash[20];

    char* contentWithHeader;
    int contentWithHeaderLen;
    addBlobHeader( content, contentLength, &contentWithHeader, &contentWithHeaderLen );

    sha1Hash( contentWithHeader, contentWithHeaderLen, rawHash );

    free(contentWithHeader);

    convertToHexStr(rawHash, hash);

}

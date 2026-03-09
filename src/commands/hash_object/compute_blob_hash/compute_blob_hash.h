#ifndef COMPUTE_BLOB_HASH_H
#define COMPUTE_BLOB_HASH_H

#include <openssl/sha.h>

void addBlobHeader(const char* content, int contentLength, char** result, int* resultLen) ;
void convertToHexStr(const unsigned char* rawHash, char* hexHash);
void sha1Hash(char* toHash, int length, char* result);
void computeBlobHash(const char* content, int contentLength, char* hash);

#endif
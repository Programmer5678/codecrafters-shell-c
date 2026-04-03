#ifndef COMPUTE_BLOB_HASH_H
#define COMPUTE_BLOB_HASH_H

#include <openssl/sha.h>

#include "../git_object_handler/git_object_handler.h"

void convertToHexStr(const unsigned char* rawHash, char* hexHash);
void sha1Hash(char* toHash, int length, unsigned char* result);
void computeGitObjectHash(GitObjectHandler obj, const unsigned char* content, size_t contentLength, char* hash);

#endif
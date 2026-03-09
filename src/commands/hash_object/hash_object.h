#ifndef COMMAND_HASH_OBJECT_H
#define COMMAND_HASH_OBJECT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <openssl/sha.h>
#include "../../shared/errors.h"
#include "../../shared/git_object_path/git_object_path.h"
#include "../../shared/string_builder/string_builder.h"

ErrorCode gitHashObject( const char** argv, StringBuilder* stdoutBuffer );

void testy();
void addBlobHeader(const char* content, int contentLength, char** result, int* resultLen) ;
void convertToHexStr(const unsigned char* rawHash, char* hexHash);
void sha1Hash(char* toHash, int length, char* result);
void applyHash(const char* content, int contentLength, char* hash);

#endif // HASH_OBJECT_H
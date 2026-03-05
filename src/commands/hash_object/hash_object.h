#ifndef HASH_OBJECT_H
#define HASH_OBJECT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#include <openssl/sha.h>
#include "../../shared/errors.h"
#include "../../shared/git_object_path/git_object_path.h"

ErrorCode gitHashObject( const char** argv );

#endif // HASH_OBJECT_H
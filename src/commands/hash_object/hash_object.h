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
#include "../../shared/string_builder/string_builder.h"

ErrorCode gitHashObject( const char** argv, StringBuilder* stdoutBuffer );

void testy();

#endif // HASH_OBJECT_H
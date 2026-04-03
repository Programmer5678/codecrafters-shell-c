#include <stdio.h>      // fprintf, stderr, snprintf
#include <string.h>     // strerror, strdup
#include <errno.h>      // errno, EEXIST
#include <sys/stat.h>   // mkdir
#include <sys/types.h>  // required by some systems for mkdir
#include <stdlib.h>     // sometimes needed for strdup on some systems
#include "create_object_setup.h"

char* createObjectSetup (ObjectTestCase obj) {

    char objectDirPath[256];
    snprintf(objectDirPath, sizeof(objectDirPath), ".git/objects/%.2s", obj.expectedHash);

    const char* file = obj.expectedHash + 2;
    char objectFilePath[256];
    snprintf(objectFilePath, sizeof(objectFilePath), "%s/%.38s", objectDirPath, file);

    if( mkdir(objectDirPath, 0755) && errno != EEXIST) {
        fprintf(stderr, "Failed to create object directory %s: %s\n", objectDirPath, strerror(errno));
        exit(1);
    }
    FILE* objectFile = fopen(objectFilePath, "w");
    if (objectFile == NULL) {
        fprintf(stderr, "Failed to create object file %s: %s\n", objectFilePath, strerror(errno));
        exit(1);
    }

    fwrite(obj.contentCompressed, 1, obj.contentCompressedLength, objectFile );
    fclose(objectFile);

    return strdup(objectFilePath);
}

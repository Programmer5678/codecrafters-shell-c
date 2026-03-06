#ifndef HASH_OBJECT_H
#define HASH_OBJECT_H

typedef struct {
    char content[256];
    char expectedHash[41];
} HashObject;

#endif
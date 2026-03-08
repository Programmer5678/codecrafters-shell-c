#ifndef HASH_TEST_CASE_H
#define HASH_TEST_CASE_H

typedef struct {
    char content[256];
    char expectedHash[41];
} HashTestCase;

#endif
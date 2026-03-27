#ifndef HASH_TEST_CASE_H
#define HASH_TEST_CASE_H

typedef struct {
    char* content;
    int contentLength;

    char* contentWithHeader;
    int contentWithHeaderLength;

    char* contentCompressed;
    int contentCompressedLength;

    char expectedHash[41];

} HashTestCase;

#endif
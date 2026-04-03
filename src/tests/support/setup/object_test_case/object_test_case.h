#ifndef HASH_TEST_CASE_H
#define HASH_TEST_CASE_H

typedef struct {
    unsigned char* content;
    size_t contentLength;

    unsigned char* contentWithHeader;
    size_t contentWithHeaderLength;

    unsigned char* contentCompressed;
    size_t contentCompressedLength;

    char expectedHash[41];

} ObjectTestCase;

#endif
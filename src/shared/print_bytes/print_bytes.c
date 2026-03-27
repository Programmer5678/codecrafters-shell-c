//
// Created by ruz on 3/23/26.
//
#include <stdio.h>
#include <stdlib.h>

#include "print_bytes.h"

void printBytes(const unsigned char* bytes, int len) {
    char* str = malloc(len * 2 + 1);
    char* cur = str;

    for (int i = 0; i < len; i++) {
        cur += sprintf(cur, "%02x", bytes[i]);
    }
    *cur = '\0';

    printf("%s\n", str);
    free(str);
}
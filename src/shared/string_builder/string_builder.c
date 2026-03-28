#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "string_builder.h"

StringBuilder emptyStringBuilder() {
    StringBuilder sb;
    sb._size = 10;
    sb._data = malloc(sb._size);
    sb._data[0] = '\0';
    return sb;
}

static StringBuilder increaseSize(StringBuilder sb) {
    size_t newSize = sb._size * 2;
    char* newData = malloc(newSize);
    strcpy(newData, sb._data); // copy old data
    free(sb._data);
    sb._data = newData;
    sb._size = newSize;
    return sb;
}

StringBuilder append(StringBuilder sb, const char* st) {
    size_t newLength = strlen(sb._data) + strlen(st);
    while (newLength + 1 >= sb._size) {
        sb = increaseSize(sb);
    }
    strcat(sb._data, st);
    return sb;
}

void freeStringBuilder(StringBuilder sb){
    free(sb._data);
}

char* data(StringBuilder sb){
    return sb._data;
}

size_t lengthSB(StringBuilder sb)
{
    return strlen(sb._data);
}
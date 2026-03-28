#ifndef STRING_BUILDER_H
#define STRING_BUILDER_H

#include <stddef.h>  // for size_t

// ------------------------
// StringBuilder struct
// ------------------------
typedef struct {
    char* _data;   // pointer to the character buffer
    size_t _size;  // allocated capacity
} StringBuilder;

// ------------------------
// Function declarations
// ------------------------

// Create a new StringBuilder with initial capacity
StringBuilder emptyStringBuilder();

// Append a C-string to the StringBuilder
StringBuilder append(StringBuilder sb, const char* st);


size_t lengthSB(StringBuilder sb);
// Free the StringBuilder's internal memory
void freeStringBuilder(StringBuilder sb);

// Get the internal string
char* data(StringBuilder sb);

#endif // STRING_BUILDER_H
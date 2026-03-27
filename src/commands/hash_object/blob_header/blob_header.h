//
// Created by ruz on 3/25/26.
//

#ifndef CODECRAFTERS_GIT_BLOB_HEADER_H
#define CODECRAFTERS_GIT_BLOB_HEADER_H



void addBlobHeader(const unsigned char* content, size_t contentLength, unsigned char** result, size_t* resultLen);
void removeHeader(unsigned long contentLength, unsigned long headerLength, char* bufferWithHeader, char** result);


#endif //CODECRAFTERS_GIT_BLOB_HEADER_H
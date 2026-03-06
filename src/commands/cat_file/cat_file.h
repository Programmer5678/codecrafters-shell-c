#ifndef CAT_FILE_H
#define CAT_FILE_H

#include "../../shared/errors.h"
#include "../../shared/string_builder/string_builder.h"

ErrorCode gitCatFile(const char** argv, StringBuilder* stdoutBuffer);

#endif // CAT_FILE_H
#ifndef INIT_H
#define INIT_H

#include "../../shared/errors.h"
#include "../../shared/string_builder/string_builder.h"

ErrorCode gitInit(StringBuilder* stdoutBuffer);

#endif // INIT_H
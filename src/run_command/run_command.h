#ifndef RUN_COMMAND_H
#define RUN_COMMAND_H

#include "../shared/string_builder/string_builder.h"

int runCommand(int argc, const char *argv[], StringBuilder* stdoutBuffer);

#endif // RUN_COMMAND_H
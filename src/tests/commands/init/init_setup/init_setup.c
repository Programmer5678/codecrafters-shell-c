#include "init_setup.h"
#include "../../../../run_command/run_command.h"

int gitInitSetup() {
    const char* command[] = {"git", "init"};
    return runCommand(2, command );
}

#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect

#include "../../support/assert_run_command/assert_run_command.h"
#include "../../support/setup/global_setup/global_setup.h"
#include "../../../shared/string_builder/string_builder.h"
#include "assert_fresh_repo/assert_fresh_repo.h"
#include "init_setup/init_setup.h"

Test(test, gitInit, .init = globalSetup) {
    
    StringBuilder stdoutBuffer = emptyStringBuilder();
    int result = gitInitSetup(&stdoutBuffer);

    cr_assert_stderr_eq_str("");

    freeStringBuilder(stdoutBuffer);
    assertRunCommandSuccessful(result);
    assertFreshRepo();

}


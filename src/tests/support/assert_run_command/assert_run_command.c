#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect
#include "assert_run_command.h"

void assertRunCommandSuccessful(int result) {
    cr_assert_eq(result, 0, "Expected runCommand to return 0, but got %d", result);
}

void assertRunCommandFail(int result) {
    cr_assert_neq(result, 0, "Expected runCommand to return 0, but got %d", result);
}




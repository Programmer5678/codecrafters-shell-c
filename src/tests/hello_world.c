#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()

Test(test, helloWorld) {
    int result = 1 + 1;
    cr_assert_eq(result, 2, "Expected 1 + 1 to equal 2, but got %d", result);
}







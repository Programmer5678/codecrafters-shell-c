#include <criterion/criterion.h>
#include <criterion/redirect.h>   // <--- needed for cr_redirect_stdout(), cr_redirect_stderr()
#include <stdio.h>  

Test(test, helloWorld) {
    int result = 1 + 1;
    cr_assert_eq(result, 2, "Expected 1 + 1 to equal 2, but got %d", result);


    // cr_redirect_stdout();
    // puts("crocidile_ignore")
    // fflush(stdout)
    // cr_assert_stdout_eq_str("hello\n", "Doesnt equal hello");

}







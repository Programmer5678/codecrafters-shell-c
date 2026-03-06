#include <criterion/criterion.h>   // for cr_assert_*
#include <stdlib.h>                // for malloc, free
#include <string.h>                // for strlen, sprintf
#include <stdio.h>
#include "../../shared/string_builder/string_builder.h"        // your StringBuilder API
#include "../support/setup/global_setup/global_setup.h"


Test(test, stringBuilder, .init = globalSetup) {

    StringBuilder sb = emptyStringBuilder();

    const char* s1 = "Hello ";
    const char* s2 = "Much longer string that will increase the internal ._size of StringBuilder";

    sb = append(sb, s1);
    sb = append(sb, s2);

    char* expected = malloc( strlen(s1) + strlen(s2) + 1 );
    sprintf(expected, "%s%s", s1, s2);

    cr_assert_str_eq( data(sb), expected, "Expected '%s' but recieved '%s'.\n", expected, data(sb) );
    freeStringBuilder(sb);

}


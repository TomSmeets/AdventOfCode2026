#pragma once

const char *error;

#define STR1(x) #x
#define STR(x) STR1(x)

#define check(X) \
    if (!(X) && !error) error = __FILE__ ":" STR(__LINE__) ": check(" #X ") failed"

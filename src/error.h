#pragma once

const char *error;

#define check(X) \
    if (!(X)) error = #X

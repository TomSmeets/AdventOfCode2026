#pragma  once
#include "type.h"
#include "assert.h"
#include <stdio.h>

typedef struct {
    u32 len;
    char data[1024*16];
} Code;

static void code_add_char(Code *code, char data){
    assert(code->len < array_count(code->data));
    code->data[code->len++] = data;
}

static void code_add_str(Code *code, char *data){
    while (*data) code_add_char(code, *data++);
}

static void code_print(Code *code) {
    printf("%.*s\n", code->len, code->data);
}

static void code_extend(Code *code, u32 len) {
    for(u32 i = 0;;++i) {
        code_print(code);
        if(code->len >= len) break;
        for(u32 j = 0; j < i+1; ++j) {
            code_add_char(code, code->data[i*2 - j]);
        }
    }
}

static void day08(void) {
    Code code = {};
    code_add_str(&code, "wjckrnfd");

    int start = 1676;
    int len = 16;
    code_extend(&code, start + len);
    code_print(&code);
    printf("PASS: %.*s\n", len, code.data+start-1);
}

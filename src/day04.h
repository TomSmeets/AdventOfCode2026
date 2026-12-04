#include "type.h"
#include "error.h"
#include "parse.h"
#include <string.h>
#include <assert.h>
#include <stdio.h>

static bool check_barcode(String *code, String *instr) {
    // printf("Check: %.*s %.*s\n", code->len, code->data, instr->len, instr->data);
    for (u32 i = 0; i < code->len; ++i) {
        char c = code->data[i];
        if (c == '?') continue;
        if (c != instr->data[i % instr->len]) return false;
    }
    printf("Match: %.*s %.*s\n", code->len, code->data, instr->len, instr->data);
    return true;
}


static bool solve(String *code, String *instr, int depth) {
    if(instr->len == depth) {
        return check_barcode(code, instr);
    }

    char *opts = "roygbv";
    for(u32 i = 0; i < 6; ++i) {
        instr->data[instr->len++] = opts[i];
        if (solve(code, instr, depth)) return true;
        instr->len--;
    }

    return false;
}

static int findcode1(String code) {
    char instr_buffer[64] = {};
    String instr = {};
    instr.data = instr_buffer;
    instr.len = 0;
    instr.cap = sizeof(instr_buffer);

    for(u32 i = 1; i < 64; ++i) {
        if(solve(&code, &instr, i)) return i;
    }

    assert(0);
    return 0;
}

static int findcode(char *code_buf) {
    String code = {};
    code.data = code_buf;
    code.len  = strlen(code.data);
    code.cap = code.len;
    return findcode1(code);
}

static void day04() {
    assert(findcode("rgbrgbrgbr") == 3);
    assert(findcode("bbbbbbbbbb") == 1);
    assert(findcode("o??v???y")  == 5);
    assert(findcode("??bg?v??") == 4);

    char *input = fs_readfile("input/day04.txt");
    Parse p = { input };

    u64 count = 0;
    while(parse_peek(&p)) {
        String line = parse_line(&p);
        u32 count1 = findcode1(line);
        assert(count1 > 0);
        count += count1;
        // printf("Line %.*s\n", line.len, line.data);
    }

    printf("Total: %lu\n", count);

}

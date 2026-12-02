#include "day01.h"
#include "day02.h"

int main(int argc, char **argv) {
    day01();
    day02();
    if (error) printf("ERROR: %s\n", error);
}

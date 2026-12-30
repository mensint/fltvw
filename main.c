#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define RED "\x1b[1;31m"
#define GREEN "\x1b[1;32m"
#define BLUE "\x1b[1;34m"
#define RESET "\x1b[0m"

typedef union {
    float f;
    uint32_t u;
} bits;

void print_float_bits(float f) {
    printf("f: %16.12f ->", f);

    bits b = {.f = f};

    char s[33];
    for (size_t i = 0; i < 32; ++i) {
        s[i] = '0' + ((b.u >> (31 - i)) & 1u);
    }
    s[32] = '\0';

    printf(" " RED "%.1s" GREEN "%.7s %.1s" BLUE "%.7s %.8s %.8s" RESET "\n", s, s + 1, s + 8, s + 9, s + 16, s + 24);
}

int main(void) {
    float floats[] = {0.5f, 1.0f, 1.5f, 2.0f, 3.0f, 4.0f, 8.0f};
    
    for (size_t i = 0; i < sizeof floats / sizeof* floats; ++i) {
	print_float_bits(floats[i]);
    }
    printf("\n");
    
    bits bits;

    bits.u = 0b01000010100010100000000000000000;
    print_float_bits(bits.f);
    printf("\n");


    bits.u = 0b01000011110100100000000000000000;

    return 0;
}

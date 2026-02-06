/**
 * name: main.c
 * date: 2026-01-31
 * description: 大整数计算系统
 */
#include <stdio.h>
#include "bigint.h"


// -----------------------------main function-------------------------------------
int main() {
    // TODO: 整除和求模
    // int divider = -10;
    // for (int i = -100; i < 100; i++) {
    //     printf("%d / %d = ", i, divider);
    //     BigInt x = bigint_by_int(i);
    //     BigInt y = bigint_by_int(divider);
    //     BigInt z = divide(x, y);
    //     print(z);
    //     printf(", %d\n", i / divider);
    //     free_bigint(&x);
    //     free_bigint(&y);
    //     free_bigint(&z);
    // }

    BigInt x = bigint("1235123012930123912032304923840129348012348913241231");
    BigInt y = bigint("982317491283749123471234987");
    BigInt z = divide(x, y);
    print(z);
    free_bigint(&x);
    free_bigint(&y);
    free_bigint(&z);
    return 0;
}

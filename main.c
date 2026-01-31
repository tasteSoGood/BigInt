/**
 * name: main.c
 * date: 2026-01-31
 * description: 大整数计算系统演示程序
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// -----------------------------type define-------------------------------------
#define NEG -1
#define POS 1
typedef int digit_t;
typedef struct {
    int sign;
    digit_t *digits;
    int size;
    int capacity;
} BigInt;

// -----------------------------auxiliary function-------------------------------------
// some auxiliary function for dynamic array operation
void _create_bigint(BigInt *x, int capacity) {
    // create
    digit_t *tmp = (digit_t *)malloc(capacity * sizeof(digit_t));
    if (tmp == NULL) return;
    x->sign = POS;
    x->digits = tmp;
    x->size = 0;
    x->capacity = capacity;
}

void _free_bigint(BigInt *x) {
    // destroy
    free(x->digits);
    x->digits = NULL;
    x->size = 0;
    x->capacity = 0;
    x->sign = POS;
}

void _expand_capacity(BigInt *x) {
    // expand capacity
    if (x->size >= x->capacity) { // 扩容
        int new_capacity = x->capacity * 2;
        digit_t *tmp = (digit_t *)realloc(x->digits, new_capacity * sizeof(digit_t));
        if (tmp == NULL) return;
        x->digits = tmp;
        x->capacity = new_capacity;
    }
}

void _push_back(BigInt *x, digit_t digit) {
    _expand_capacity(x);
    x->digits[x->size++] = digit;
}

void _push_front(BigInt *x, digit_t digit) {
    _expand_capacity(x);
    digit_t tmp = digit;
    for (int i = 0; i < x->size; i++) {
        digit_t s = x->digits[i];
        x->digits[i] = tmp;
        tmp = s;
    }
    x->digits[x->size++] = tmp;
}

// -----------------------------big int function-------------------------------------
// check function
bool iszero(const BigInt x) {
    // check if this is zero
    return x.size == 1 && x.digits[0] == 0;
}

bool isneg(const BigInt x) {
    return x.sign == NEG && !iszero(x);
}

// create
BigInt bigint(char *str) {
    BigInt x;
    _create_bigint(&x, 32);
    char *ptr = str;
    if (str[0] == '+' || str[0] == '-') {
        x.sign = (str[0] == '-') ? NEG : POS;
        ptr++;
    }
    for (; *ptr != '\0'; ptr++) {
        // TODO: 添加一个报错机制，如果不是数字字符，则报错
        _push_back(&x, (digit_t)(*ptr - '0'));
    }
    if (x.size == 0) {
        _push_back(&x, 0);
    }
    return x;
}

void free_bigint(BigInt *x) {
    _free_bigint(x);
}

void print(const BigInt x) {
    if (x.sign == NEG && !iszero(x)) {
        printf("-");
    }
    for (int i = 0; i < x.size; i++) {
        printf("%d", x.digits[i]);
    }
}

void println(const BigInt x) {
    print(x);
    printf("\n");
}

BigInt add(BigInt x, BigInt y) {
    BigInt res;
    _create_bigint(&res, 32);
    digit_t tmp = 0;
    int i = x.size - 1, j = y.size - 1;
    for (; i >= 0 && j >= 0; i--, j--) {
        _push_front(&res, (tmp + x.digits[i] + y.digits[j]) % 10);
        tmp = (tmp + x.digits[i] + y.digits[j]) / 10;
    }
    if (i >= 0) {
        for (; i >= 0; i--) {
            _push_front(&res, (tmp + x.digits[i]) % 10);
            tmp = (tmp + x.digits[i]) / 10;
        }
    }
    if (j >= 0) {
        for (; j >= 0; j--) {
            _push_front(&res, (tmp + y.digits[j]) % 10);
            tmp = (tmp + y.digits[j]) / 10;
        }
    }
    if (tmp != 0) {
        _push_front(&res, tmp);
    }
    return res;
}

// -----------------------------main function-------------------------------------
int main() {
    BigInt x = bigint("-0");
    println(x);
    printf("%d\n", isneg(x));
    free_bigint(&x);
    return 0;
}

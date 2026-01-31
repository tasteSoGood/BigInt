/**
 * name: main.c
 * date: 2026-01-31
 * description: 大整数计算系统演示程序
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -----------------------------type define-------------------------------------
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
BigInt bigint(char *str) {
    BigInt x;
    _create_bigint(&x, 32);
    if (strlen(str) == 0) {
        _push_back(&x, 0);
        return x;
    }

    for (char *ptr = str; *ptr != '\0'; ptr++) {
        // TODO: 添加一个报错机制，如果不是数字字符，则报错
        _push_back(&x, (digit_t)(*ptr - '0'));
    }
    return x;
}

void free_bigint(BigInt *x) {
    _free_bigint(x);
}

void print(const BigInt x) {
    for (int i = 0; i < x.size; i++) {
        printf("%d", x.digits[i]);
    }
}

void println(const BigInt x) {
    for (int i = 0; i < x.size; i++) {
        printf("%d", x.digits[i]);
    }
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
    BigInt x = bigint("99");
    BigInt y = bigint("1");
    BigInt z = add(x, y);
    println(z);
    free_bigint(&x);
    free_bigint(&y);
    free_bigint(&z);
    return 0;
}

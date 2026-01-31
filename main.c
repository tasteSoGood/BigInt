/**
 * name: main.c
 * date: 2026-01-31
 * description: 大整数计算系统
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

// -----------------------------big int check function-------------------------------------
bool iszero(const BigInt x) {
    // check if this is zero
    return x.size == 1 && x.digits[0] == 0;
}

bool isneg(const BigInt x) {
    return x.sign == NEG && !iszero(x);
}

// -----------------------------big int create function-------------------------------------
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

// -----------------------------big int print function-------------------------------------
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

// -----------------------------big int operation function-------------------------------------
void add_inplace(BigInt *tgt, BigInt src) {
    // inplace style add
    digit_t tmp = 0;
    int i = src.size - 1, j = tgt->size - 1;
    for (; i >= 0 && j >= 0; i--, j--) {
        digit_t new_tmp = (tmp + src.digits[i] + tgt->digits[j]) % 10;
        tmp = (tmp + src.digits[i] + tgt->digits[j]) / 10;
        tgt->digits[j] = new_tmp;
    }
    if (i >= 0) {
        for (; i >= 0; i--) {
            _push_front(tgt, (tmp + src.digits[i]) % 10);
            tmp = (tmp + src.digits[i]) / 10;
        }
    }
    if (j >= 0) {
        for (; j >= 0; j--) {
            digit_t new_tmp = (tmp + tgt->digits[j]) % 10;
            tmp = (tmp + tgt->digits[j]) / 10;
            tgt->digits[j] = new_tmp;
        }
    }
    if (tmp != 0) {
        _push_front(tgt, tmp);
    }
}

BigInt add(BigInt x, BigInt y) {
    // add
    BigInt res = bigint("");
    add_inplace(&res, x);
    add_inplace(&res, y);
    return res;
}

BigInt mul(BigInt x, BigInt y) {
    // multiple
    /*
    秦九韶算法
    123 * 9456 = 10 * (10 * (10 * (123 * 9) + (123 * 4)) + 123 * 5) + 123 * 6
    */
}

// -----------------------------main function-------------------------------------
int main() {
    // TODO:
    // 1. 目前是第0位存储最高位，这样的话虽然直观了但时间复杂度高，应该改成第0位存储最低位
    BigInt x = bigint("123456");
    println(x);
    free_bigint(&x);
    return 0;
}

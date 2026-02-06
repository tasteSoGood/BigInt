// 大整数头文件
#ifndef __BIGINT_H__
#define __BIGINT_H__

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

// -----------------------------function definition-------------------------------------
void _create_bigint(BigInt *x, int capacity);
void _free_bigint(BigInt *x);
void _expand_capacity(BigInt *x);
void _shrink_capacity(BigInt *x);
void _push_back(BigInt *x, digit_t digit);
void _push_front(BigInt *x, digit_t digit);
digit_t _pop_back(BigInt *x);
void empty(BigInt *tgt);
void _copy(BigInt *tgt, const BigInt src);
BigInt error_handler(const char* message, const char* function_name);
bool iszero(const BigInt x);
bool isneg(const BigInt x);
BigInt bigint(char *str);
BigInt bigint_by_int(int value);
void free_bigint(BigInt *x);
BigInt zero();
BigInt one();
BigInt null();
BigInt copy(const BigInt x);
void print(const BigInt x);
void println(const BigInt x);
BigInt abso(BigInt x);
void abs_inplace(BigInt *x);
bool eq(const BigInt x, const BigInt y);
bool less(const BigInt x, const BigInt y);
bool greater(const BigInt x, const BigInt y);
BigInt sub(const BigInt x, const BigInt y);
void add_inplace(BigInt *tgt, const BigInt src);
BigInt add(const BigInt x, const BigInt y);
void mul_digit_inplace(BigInt *tgt, digit_t v);
BigInt mul_digit(BigInt x, digit_t v);
void mul_10_inplace(BigInt *tgt);
BigInt mul(BigInt x, BigInt y);
void mul_inplace(BigInt *tgt, const BigInt src);
BigInt expo(BigInt x, int k);
BigInt factorial(int n);
BigInt divide_digit(const BigInt x, digit_t y);
BigInt divide(BigInt x, BigInt y);

#endif

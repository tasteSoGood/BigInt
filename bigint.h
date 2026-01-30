/**
 * name: bigint.h
 * date: 2026-01-31
 * description: 大整数计算系统头文件
 */

#ifndef BIGINT_H
#define BIGINT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 错误码定义
typedef enum {
    BIGINT_SUCCESS = 0,
    BIGINT_ERROR_NULL_PTR,
    BIGINT_ERROR_INVALID_INPUT,
    BIGINT_ERROR_MEMORY_ALLOC,
    BIGINT_ERROR_DIVISION_BY_ZERO,
    BIGINT_ERROR_OVERFLOW,
    BIGINT_ERROR_UNDERFLOW
} BigIntError;

// 大整数结构体（前向声明）
typedef struct BigInt BigInt;

// ==================== 创建和销毁函数 ====================
BigInt* bigint_create(const char *str); // 从字符串中创建大整数
BigInt* bigint_create_int(long long num); // 从长整型中创建大整数
void bigint_destroy(BigInt *num);

// 特殊值创建
BigInt* bigint_zero(void);
BigInt* bigint_one(void);

// ==================== 复制和赋值函数 ====================
BigInt* bigint_copy(const BigInt *src);
void bigint_assign(BigInt *dest, const BigInt *src);

// ==================== 算术运算函数 ====================
// 基本算术运算（返回新的大整数）
BigInt* bigint_add(const BigInt *a, const BigInt *b);
BigInt* bigint_sub(const BigInt *a, const BigInt *b);
BigInt* bigint_mul(const BigInt *a, const BigInt *b);
BigInt* bigint_div(const BigInt *a, const BigInt *b);
BigInt* bigint_mod(const BigInt *a, const BigInt *b);

// 原地运算（修改第一个参数）
void bigint_add_inplace(BigInt *a, const BigInt *b);
void bigint_sub_inplace(BigInt *a, const BigInt *b);
void bigint_mul_inplace(BigInt *a, const BigInt *b);
void bigint_div_inplace(BigInt *a, const BigInt *b);
void bigint_mod_inplace(BigInt *a, const BigInt *b);

// ==================== 比较函数 ====================
int bigint_cmp(const BigInt *a, const BigInt *b);
int bigint_eq(const BigInt *a, const BigInt *b);
int bigint_lt(const BigInt *a, const BigInt *b);
int bigint_gt(const BigInt *a, const BigInt *b);
int bigint_le(const BigInt *a, const BigInt *b);
int bigint_ge(const BigInt *a, const BigInt *b);
int bigint_is_zero(const BigInt *num);
int bigint_is_negative(const BigInt *num);

// ==================== 输入输出函数 ====================
char* bigint_to_string(const BigInt *num);
BigInt* bigint_from_string(const char *str);
void bigint_print(const BigInt *num);
void bigint_println(const BigInt *num);
int bigint_fprint(FILE *stream, const BigInt *num);
BigInt* bigint_fscan(FILE *stream);

// ==================== 数学运算函数 ====================
BigInt* bigint_abs(const BigInt *num);
BigInt* bigint_neg(const BigInt *num);
BigInt* bigint_pow(const BigInt *base, const BigInt *exp);
BigInt* bigint_gcd(const BigInt *a, const BigInt *b);
BigInt* bigint_lcm(const BigInt *a, const BigInt *b);

// ==================== 位运算函数 ====================
BigInt* bigint_shl(const BigInt *num, int bits);
BigInt* bigint_shr(const BigInt *num, int bits);

// ==================== 内存管理函数 ====================
void bigint_reserve(BigInt *num, int new_capacity);
void bigint_shrink_to_fit(BigInt *num);

// ==================== 工具函数 ====================
void bigint_normalize(BigInt *num);
const char* bigint_error_string(BigIntError err);

// ==================== 高级功能（可选） ====================
BigInt* bigint_random(int num_digits);
BigInt* bigint_random_range(const BigInt *min, const BigInt *max);
int bigint_is_prime(const BigInt *num);
BigInt* bigint_next_prime(const BigInt *num);
char* bigint_to_base(const BigInt *num, int base);
BigInt* bigint_from_base(const char *str, int base);

#endif // BIGINT_H


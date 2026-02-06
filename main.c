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

void _shrink_capacity(BigInt *x) {
    // shrink capacity
    if (x->size * 2 + 1 < x->capacity) { // 缩容
        int new_capacity = x->capacity / 2;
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

digit_t _pop_back(BigInt *x) {
    digit_t res = x->digits[x->size--];
    _shrink_capacity(x);
    return res;
}

void empty(BigInt *tgt) {
    // reinitilize bigint
    free(tgt->digits);
    tgt->digits = NULL;
    _create_bigint(tgt, 32);
}

void _copy(BigInt *tgt, const BigInt src) {
    // copy src to tgt;
    if (tgt->capacity < src.capacity) {
        digit_t *tmp = (digit_t *)realloc(tgt->digits, src.capacity * sizeof(digit_t));
        if (tmp == NULL) return;
        tgt->digits = tmp;
        tgt->capacity = src.capacity;
    }
    tgt->sign = src.sign;
    tgt->size = src.size;
    for (int i = 0; i < src.size; i++) {
        tgt->digits[i] = src.digits[i];
    }
}

BigInt error_handler(const char* message, const char* function_name) {
    fprintf(stderr, "\n[BigInt Error] : %s\n", message);
    fprintf(stderr, "Location    : Function `%s`\n", function_name);
    exit(EXIT_FAILURE); 
    return zero();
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
    while (*ptr == '0') ptr++; // skip all prefix zero
    for (; *ptr != '\0'; ptr++) {
        // TODO: 添加一个报错机制，如果不是数字字符，则报错
        _push_front(&x, (digit_t)(*ptr - '0'));
    }
    if (x.size == 0) {
        _push_front(&x, 0);
    }
    return x;
}

BigInt bigint_by_int(int value) {
    // init bigint by int
    BigInt x;
    _create_bigint(&x, 32);
    if (value == 0) {
        x.sign = POS;
        _push_front(&x, 0);
        return x;
    }
    x.sign = (value < 0) ? NEG : POS;
    unsigned int v = (value < 0) ? (unsigned int)-(long long)value : (unsigned int)value;
    while (v != 0) {
        _push_back(&x, v % 10);
        v = v / 10;
    }
    return x;
}

void free_bigint(BigInt *x) {
    _free_bigint(x);
}

// -----------------------------constant---------------------------------------------------
BigInt zero() {
    return bigint("0");
}

BigInt one() {
    return bigint("1");
}

BigInt null() {
    BigInt res;
    _create_bigint(&res, 32);
    return res;
}

// -----------------------------copy---------------------------------------------------

BigInt copy(const BigInt x) {
    // copy and return
    BigInt res = null();
    _copy(&res, x);
    return res;
}

// -----------------------------big int print function-------------------------------------
void print(const BigInt x) {
    if (x.sign == NEG && !iszero(x)) {
        printf("-");
    }
    for (int i = x.size - 1; i >= 0; i--) {
        printf("%d", x.digits[i]);
    }
}

void println(const BigInt x) {
    print(x);
    printf("\n");
}

// -----------------------------big int operation function-------------------------------------
// absolute
BigInt abso(BigInt x) {
    BigInt res = copy(x);
    res.sign = POS;
    return res;
}

void abs_inplace(BigInt *x) {
    x->sign = POS;
}

// compare
bool eq(const BigInt x, const BigInt y) {
    // equal ?
    if (x.size != y.size) return false;
    if (iszero(x) && iszero(y)) return true;
    if (x.sign != y.sign) return false;
    for (int i = 0, j = 0; i < x.size && j < y.size; i++, j++) {
        if (x.digits[i] != y.digits[j])
            return false;
    }
    return true;
}

bool less(const BigInt x, const BigInt y) {
    // x < y ?
    if (eq(x, y)) return false;
    if (x.sign == NEG && y.sign == POS) return true;
    if (x.sign == POS && y.sign == NEG) return false;
    if (x.sign == POS && y.sign == POS) {
        if (x.size < y.size) {
            return true;
        } else if (x.size > y.size) {
            return false;
        } else {
            for (int i = x.size - 1, j = y.size - 1; i >= 0 && j >= 0; i--, j--) { // 从高位开始比较
                if (x.digits[i] > y.digits[j])
                    return false;
                else if (x.digits[i] < y.digits[j])
                    return true;
            }
        }
    }
    if (x.sign == NEG && y.sign == NEG) {
        if (x.size > y.size) {
            return true;
        } else if (x.size < y.size) {
            return false;
        } else {
            for (int i = x.size - 1, j = y.size - 1; i >= 0 && j >= 0; i--, j--) { // 从高位开始比较
                if (x.digits[i] < y.digits[j])
                    return false;
                else if (x.digits[i] > y.digits[j])
                    return true;
            }
        }
    }
    return false;
}

bool greater(const BigInt x, const BigInt y) {
    // x > y ?
    if (eq(x, y)) return false;
    if (x.sign == POS && y.sign == NEG) return true;
    if (x.sign == NEG && y.sign == POS) return false;
    if (x.sign == POS && y.sign == POS) {
        if (x.size > y.size) {
            return true;
        } else if (x.size < y.size) {
            return false;
        } else {
            for (int i = x.size - 1, j = y.size - 1; i >= 0 && j >= 0; i--, j--) { // 从高位开始比较
                if (x.digits[i] < y.digits[j])
                    return false;
                else if (x.digits[i] > y.digits[j])
                    return true;
            }
        }
    }
    if (x.sign == NEG && y.sign == NEG) {
        if (x.size < y.size) {
            return true;
        } else if (x.size > y.size) {
            return false;
        } else {
            for (int i = x.size - 1, j = y.size - 1; i >= 0 && j >= 0; i--, j--) { // 从高位开始比较
                if (x.digits[i] > y.digits[j])
                    return false;
                else if (x.digits[i] < y.digits[j])
                    return true;
            }
        }
    }
    return true;
}

// substract
BigInt sub(const BigInt x, const BigInt y) {
    BigInt res = null();
    const BigInt *ptr_x = &x, *ptr_y = &y;
    if (eq(x, y)) {
        _push_back(&res, 0);
        return res;
    } else if (less(x, y)) {
        res.sign = NEG;
        ptr_x = &y;
        ptr_y = &x; // swap
    } else if (greater(x, y)) {
        res.sign = POS;
    }

    // step 1
    int i = 0;
    for (; i < ptr_y->size; i++) {
        _push_back(&res, ptr_x->digits[i] - ptr_y->digits[i]);
    }
    for (; i < ptr_x->size; i++) {
        _push_back(&res, ptr_x->digits[i]);
    }

    // step 2
    int tmp = 0; // 前一位是否借位
    for (i = 0; i < res.size; i++) {
        res.digits[i] -= tmp;
        if (res.digits[i] < 0) {
            res.digits[i] = res.digits[i] + 10;
            tmp = 1;
        } else {
            tmp = 0;
        }
    }

    while (res.size > 1 && res.digits[res.size - 1] == 0) {
        _pop_back(&res);
    }

    return res;
}

// add
void add_inplace(BigInt *tgt, const BigInt src) {
    // inplace style add
    // require: tgt > 0 and src > 0
    digit_t tmp = 0, sum = 0;
    int i = 0, j = 0;
    for (; i < src.size && j < tgt->size; i++, j++) {
        sum = (tmp + src.digits[i] + tgt->digits[j]);
        tmp = sum / 10;
        tgt->digits[j] = sum % 10;
    }
    // 下面两个for的顺序不可以换的
    for (; j < tgt->size; j++) {
        sum = tmp + tgt->digits[j];
        tmp = sum / 10;
        tgt->digits[j] = sum % 10;
    }
    for (; i < src.size; i++) {
        sum = tmp + src.digits[i];
        tmp = sum / 10;
        _push_back(tgt, sum % 10); // 这里会变长度
    }
    if (tmp > 0)
        _push_back(tgt, tmp);
}

BigInt add(const BigInt x, const BigInt y) {
    // add
    if (x.sign == y.sign) {
        BigInt res = bigint("");
        add_inplace(&res, x);
        add_inplace(&res, y);
        if (x.sign == NEG) {
            res.sign = NEG;
        }
        return res;
    } else if (x.sign == NEG && y.sign == POS) {
        BigInt new_x = abso(x);
        BigInt res = sub(y, new_x);
        free_bigint(&new_x);
        return res;
    } else {
        BigInt new_y = abso(y);
        BigInt res = sub(x, new_y);
        free_bigint(&new_y);
        return res;
    }
}

// multiple
void mul_digit_inplace(BigInt *tgt, digit_t v) {
    // tgt乘以一位数(正数)
    if (iszero(*tgt)) return;
    digit_t tmp = 0, sum = 0;
    for (int i = 0; i < tgt->size; i++) {
        sum = tmp + tgt->digits[i] * v;
        tgt->digits[i] = sum % 10;
        tmp = sum / 10;
    }
    if (tmp > 0)
        _push_back(tgt, tmp);
}

BigInt mul_digit(BigInt x, digit_t v) {
    BigInt res = bigint("");
    add_inplace(&res, x);
    mul_digit_inplace(&res, v);
    return res;
}

void mul_10_inplace(BigInt *tgt) {
    // times 10 for bigint
    if (iszero(*tgt)) return;
    _push_front(tgt, 0);
}

BigInt mul(BigInt x, BigInt y) {
    // multiple
    /*
    秦九韶算法
    123 * 9456 = 10 * (10 * (10 * (123 * 9) + (123 * 4)) + 123 * 5) + 123 * 6
    */
    BigInt res = bigint("");
    for (int i = y.size - 1; i >= 0; i--) {
        mul_10_inplace(&res);
        BigInt tmp = mul_digit(x, y.digits[i]);
        add_inplace(&res, tmp);
        free_bigint(&tmp);
    }
    // 设置符号
    res.sign = (x.sign == y.sign) ? POS : NEG;
    return res;
}

void mul_inplace(BigInt *tgt, const BigInt src) {
    BigInt tmp = mul(*tgt, src);
    _copy(tgt, tmp);
    free_bigint(&tmp);
}


// 乘幂
BigInt expo(BigInt x, int k) {
    BigInt res = bigint("1");
    for (int i = 0; i < k; i++) {
        mul_inplace(&res, x);
    }
    return res;
}

// factorial
BigInt factorial(int n) {
    // n must larger than 0
    BigInt res = bigint("1");
    for (int i = 1; i <= n; i++) {
        BigInt tmp = bigint_by_int(i);
        mul_inplace(&res, tmp);
        free_bigint(&tmp);
    }
    return res;
}

// divide
BigInt divide_digit(const BigInt x, digit_t y) {
    // divide x by one digit y
    // 单位数除法，这里需要用长除法
    BigInt res = null();
    if (y == 0) return res;
    res.sign = x.sign;
    digit_t tmp = 0; // 当前的被除数
    digit_t cur = 0; // 这一位的结果
    for (int i = x.size - 1; i >= 0; i--) {
        tmp = tmp * 10 + x.digits[i];
        cur = tmp / y;
        _push_front(&res, cur);
        tmp = tmp - cur * y;
    }

    // 去掉开头的0
    while (res.size > 1 && res.digits[res.size - 1] == 0) {
        _pop_back(&res);
    }

    return res;
}

BigInt divide(BigInt x, BigInt y) {
    if (iszero(y))
        return error_handler("除0错误", __FUNCTION__);
    // calculate x / y
    int result_sign = (x.sign == y.sign) ? POS : NEG; // 假设 0 为正, 1 为负

    BigInt abs_x = abso(x);
    BigInt abs_y = abso(y);

    if (less(abs_x, abs_y)) {
        free_bigint(&abs_x);
        free_bigint(&abs_y);
        return zero();
    }
    if (eq(abs_x, abs_y)) {
        free_bigint(&abs_x);
        free_bigint(&abs_y);
        BigInt res = one();
        res.sign = result_sign;
        return res;
    }

    // else, binary search
    int k = abs_x.size - abs_y.size; // 先确定商在多少位
    BigInt ten = bigint_by_int(10);
    BigInt left = expo(ten, k - 1);
    BigInt right = expo(ten, k + 1);
    BigInt ans = zero();
    BigInt o = one();

    // int step = 0;
    while (!greater(left, right)) {
        BigInt sum = add(left, right);
        BigInt mid = divide_digit(sum, 2);
        BigInt prod = mul(mid, abs_y);
        // triplet judgement
        if (less(prod, abs_x) || eq(prod, abs_x)) {
            free_bigint(&ans);
            ans = copy(mid);
            free_bigint(&left);
            left = add(mid, o);
        } else  {
            free_bigint(&right);
            right = sub(mid, o);
        }
        // step++;
        // printf("left: "); print(left);
        // printf(", right: "); print(right);
        // printf(", mid: "); println(mid);

        // clear all variables
        free_bigint(&sum);
        free_bigint(&mid);
        free_bigint(&prod);
    }

    // printf("共花费 %d 次尝试\n", step);
    ans.sign = result_sign;
    free_bigint(&left);
    free_bigint(&right);
    free_bigint(&ten);
    free_bigint(&abs_x);
    free_bigint(&abs_y);
    free_bigint(&o);
    return ans;
}

// -----------------------------main function-------------------------------------
int main() {
    // TODO: 整除和求模
    int divider = 10;
    for (int i = -100; i < 10; i++) {
        printf("%d / %d = ", i, divider);
        BigInt x = bigint_by_int(i);
        // 123513241 / 123 = 1004172
        // 123513241231 / 123 = 1004172692
        // 1235123012930123912032304923840129348012348913241231 / 123 = \
        // 10041650511627023675059389624716498764328039945050
        BigInt y = bigint_by_int(divider);
        BigInt z = divide(x, y);
        print(z);
        printf(", %d\n", i / divider);
        free_bigint(&x);
        free_bigint(&y);
        free_bigint(&z);
    }

    // BigInt x = bigint("1235123012930123912032304923840129348012348913241231");
    // BigInt y = bigint("982317491283749123471234987");
    // BigInt z = divide(x, y);
    // print(z);
    // free_bigint(&x);
    // free_bigint(&y);
    // free_bigint(&z);
    return 0;
}

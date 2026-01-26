/**
 * name: main.c
 * author: taster
 * date: 2026-01-27 01:38:21 星期二
 * id: 55b924fe918a2b19cd189ca05c6a3342
 * description: 入口
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 先定义一个可变字符串
typedef struct {
    char *string;
    int capacity;
    int length;
} DynamicString;

void append(DynamicString *str, char c) {
    if (str->length >= str->capacity - 1) {
        char *temp = (char *)realloc(str->string, sizeof(char) * str->capacity * 2);
        if (temp == NULL) return; // out of memory
        str->string = temp;
        str->capacity *= 2;
    }
    str->string[str->length++] = c;
    str->string[str->length] = '\0';
}

DynamicString create_string(const char *str) {
    // create a dynamic string
    DynamicString new_string;
    new_string.capacity = strlen(str) > 32 ? strlen(str) + 1 : 32;
    new_string.length = 0;
    new_string.string = (char *)malloc(sizeof(char) * new_string.capacity);

    if (new_string.string) {
        new_string.string[0] = '\0';
        for (const char *p = str; *p != '\0'; p++) {
            append(&new_string, *p);
        }
    }
    return new_string;
}

void delete_string(DynamicString *str) {
    // clear dynamic string
    if (str == NULL) return;
    free(str->string);
    str->string = NULL;
    str->capacity = 0;
    str->length = 0;
}

void print(const DynamicString str) {
    printf("%s", str.string);
}

int main() {
    DynamicString str = create_string("Hello world");
    print(str);
    delete_string(&str);
    return 0;
}

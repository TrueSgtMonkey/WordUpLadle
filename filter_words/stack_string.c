#include "stack_string.h"
#include <stdio.h>

#define UINT32_MAX        (0xFFFFFFFF)
#define UINT32_MAX_DIV_10 (UINT32_MAX / 10)

void init_stack_string(StackString* stack) {
    stack->index = 0;
    stack->size  = 1;
    stack->str[0] = '\0';
}

bool push_stack_char(StackString* stack, char c) {
    if (stack->index >= (STACK_STRING_SIZE-1) || stack->size >= (STACK_STRING_SIZE-1)) {
        printf("hit STACK_STRING_SIZE=%d\n", STACK_STRING_SIZE);
        return FALSE;
    }

    stack->str[stack->index] = c;
    stack->index++;
    if (stack->index == stack->size) {
        stack->size++;
    }

    // this is a push function - assume end of string even if pushing to
    // middle somehow
    stack->str[stack->index+1] = '\0';
    return TRUE;
}

bool push_stack_string(StackString* stack, const char* str) {
    unsigned index;
    for (index = 0; str[index] != '\0'; index++) {
        if (!push_stack_char(stack, str[index])) {
            return FALSE;
        }
    }

    return TRUE;
}

bool push_stack_uint(StackString* stack, unsigned num) {
    unsigned digit;

    for (digit = 10; digit < UINT32_MAX_DIV_10 && digit < (num/10); digit *= 10);
    for (; digit > 0; digit /= 10) {
        char c = ((num / digit) % 10) + '0';
        if (!push_stack_char(stack, c)) {
            return FALSE;
        }
    }

    return TRUE;
}

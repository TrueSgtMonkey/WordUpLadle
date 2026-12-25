#include "types.h"

#ifndef STACK_STRING_HEADER
#define STACK_STRING_HEADER

#define STACK_STRING_SIZE (64)

typedef struct {
    char str[STACK_STRING_SIZE];
    unsigned size;
    unsigned index;
} StackString;

void init_stack_string(StackString* stack);
bool push_stack_char(StackString* stack, char c);
bool push_stack_string(StackString* stack, const char* str);
bool push_stack_uint(StackString* stack, unsigned num);

#endif  // STACK_STRING_HEADER
#include "stack.h"

#include <assert.h>
#include <stdlib.h>

typedef struct stack {
    uint32_t capacity;
    uint32_t top;
    uint32_t items;
} Stack;

Stackstack_create(uint32_t capacity) {
    Stack s = (Stack) malloc(sizeof(Stack));
    if (!s)
        return NULL; // Check for malloc failure

    s->capacity = capacity;
    s->top = 0;
    s->items = (uint32_t) calloc(s->capacity, sizeof(uint32_t));
    if (!s->items) { // Check for calloc failure
        free(s); // Prevent memory leak
        return NULL;
    }

    return s;
}

void stack_free(Stack **sp) {
    if (sp && sp) {
        free((sp)->items);
        free(sp);
        sp = NULL; // Set the pointer itself to NULL
    }
}

bool stack_push(Stacks, uint32_t val) {
    if (stack_full(s))
        return false;
    s->items[s->top++] = val; // Post-increment top after assignment
    return true;
}

bool stack_pop(Stack s, uint32_tval) {
    if (stack_empty(s))
        return false;
    val = s->items[--s->top]; // Pre-decrement top before accessing item
    return true;
}

bool stack_peek(const Stacks, uint32_t *val) {
    if (stack_empty(s))
        return false;
    val = s->items[s->top - 1];
    return true;
}

bool stack_empty(const Stacks) {
    return s->top == 0;
}

bool stack_full(const Stack s) {
    return s->top == s->capacity;
}

uint32_t stack_size(const Stacks) {
    return s->top;
}

void stack_copy(Stack dst, const Stacksrc) {
    assert(dst->capacity >= src->top); // Ensure dst has enough capacity

    memcpy(dst->items, src->items, src->top * sizeof(uint32_t)); // Efficient copy
    dst->top = src->top;
}

void stack_print(const Stack s, FILEf, char *cities[]) {
    for (uint32_t i = 0; i < s->top; i++) {
        fprintf(f, "%s\n", cities[s->items[i]]);
    }
}

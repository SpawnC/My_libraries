#include "dynstr.h"
#include <stdio.h>
int main(void) {
    Str s = str_new("Hello, ");
    str_append(&s, "world");
    str_append_char(&s, '!');
    str_printf(&s, " %d+%d=%d", 2, 3, 5);
    printf("%s\n", s.data);
    str_free(&s);
    IntVec v = vec_new(0);
    for (int i = 0; i < 5; i++) vec_push(&v, 5 - i);
    vec_sort(&v);
    for (size_t i = 0; i < v.len; i++) printf("%d ", vec_get(&v, i));
    printf("\nsum=%d\n", vec_sum(&v));
    vec_free(&v);
    return 0;
}

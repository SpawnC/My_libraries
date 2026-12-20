#include "dynstr.h"
#include <stdio.h>
int main(void) {
    DStr s = dstr_new("Hello, ");
    dstr_append(&s, "world");
    dstr_append_char(&s, '!');
    dstr_printf(&s, " %d+%d=%d", 2, 3, 5);
    printf("%s\n", s.data);
    dstr_free(&s);
    DVec v = dvec_new(0);
    for (int i = 0; i < 5; i++) dvec_push(&v, 5 - i);
    dvec_sort(&v);
    for (size_t i = 0; i < v.len; i++) printf("%d ", dvec_get(&v, i));
    printf("\nsum=%d\n", dvec_sum(&v));
    dvec_free(&v);
    return 0;
}

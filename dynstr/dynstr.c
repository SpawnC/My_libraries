#include "dynstr.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <errno.h>

static void die_oom(void) {
    fprintf(stderr, "mylib: out of memory\n");
    abort();
}

static void *xrealloc(void *p, size_t n) {
    void *r = realloc(p, n);
    if (!r) die_oom();
    return r;
}

static void *xmalloc(size_t n) {
    void *r = malloc(n);
    if (!r) die_oom();
    return r;
}
Str str_with_cap(size_t cap) {
    if (cap < 1) cap = 1;
    Str s;
    s.data = xmalloc(cap);
    s.data[0] = '\0';
    s.len = 0;
    s.cap = cap;
    return s;
}

Str str_new(const char *init) {
    if (!init) return str_with_cap(1);
    size_t n = strlen(init);
    Str s = str_with_cap(n + 1);
    memcpy(s.data, init, n + 1);
    s.len = n;
    return s;
}

Str str_from(const char *src, size_t n) {
    Str s = str_with_cap(n + 1);
    if (n) memcpy(s.data, src, n);
    s.data[n] = '\0';
    s.len = n;
    return s;
}

void str_free(Str *s) {
    if (!s) return;
    free(s->data);
    s->data = NULL;
    s->len = s->cap = 0;
}

void str_clear(Str *s) {
    if (!s || !s->data) return;
    s->len = 0;
    s->data[0] = '\0';
}

void str_reserve(Str *s, size_t need) {
    if (need <= s->cap) return;
    size_t cap = s->cap ? s->cap : 1;
    while (cap < need) cap *= 2;
    s->data = xrealloc(s->data, cap);
    s->cap = cap;
}

void str_append(Str *s, const char *cstr) {
    if (!cstr) return;
    size_t n = strlen(cstr);
    str_reserve(s, s->len + n + 1);
    memcpy(s->data + s->len, cstr, n + 1);
    s->len += n;
}

void str_append_char(Str *s, char c) {
    str_reserve(s, s->len + 2);
    s->data[s->len++] = c;
    s->data[s->len] = '\0';
}

void str_append_str(Str *s, const Str *other) {
    if (!other || !other->data) return;
    str_reserve(s, s->len + other->len + 1);
    memcpy(s->data + s->len, other->data, other->len + 1);
    s->len += other->len;
}

void str_printf(Str *s, const char *fmt, ...) {
    va_list ap, ap2;
    va_start(ap, fmt);
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    if (n < 0) { va_end(ap2); return; }

    str_reserve(s, s->len + (size_t)n + 1);
    vsnprintf(s->data + s->len, (size_t)n + 1, fmt, ap2);
    va_end(ap2);
    s->len += (size_t)n;
}

Str str_clone(const Str *s) {
    return str_from(s->data, s->len);
}

bool str_eq(const Str *a, const Str *b) {
    if (a->len != b->len) return false;
    return memcmp(a->data, b->data, a->len) == 0;
}

bool str_eq_cstr(const Str *a, const char *b) {
    return strcmp(a->data, b) == 0;
}

int str_find(const Str *s, const char *needle) {
    if (!needle) return -1;
    const char *p = strstr(s->data, needle);
    return p ? (int)(p - s->data) : -1;
}
IntVec vec_new(size_t cap) {
    if (cap < 4) cap = 4;
    IntVec v;
    v.data = xmalloc(cap * sizeof(int));
    v.len = 0;
    v.cap = cap;
    return v;
}

void vec_free(IntVec *v) {
    if (!v) return;
    free(v->data);
    v->data = NULL;
    v->len = v->cap = 0;
}

void vec_clear(IntVec *v) {
    if (v) v->len = 0;
}

void vec_reserve(IntVec *v, size_t need) {
    if (need <= v->cap) return;
    size_t cap = v->cap ? v->cap : 4;
    while (cap < need) cap *= 2;
    v->data = xrealloc(v->data, cap * sizeof(int));
    v->cap = cap;
}

void vec_push(IntVec *v, int value) {
    vec_reserve(v, v->len + 1);
    v->data[v->len++] = value;
}

int vec_pop(IntVec *v) {
    return v->data[--v->len];
}

int vec_get(const IntVec *v, size_t i) {
    return v->data[i];
}

void vec_set(IntVec *v, size_t i, int value) {
    v->data[i] = value;
}

bool vec_is_empty(const IntVec *v) {
    return v->len == 0;
}

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

void vec_sort(IntVec *v) {
    if (v->len > 1)
        qsort(v->data, v->len, sizeof(int), cmp_int);
}

int vec_sum(const IntVec *v) {
    int s = 0;
    for (size_t i = 0; i < v->len; i++) s += v->data[i];
    return s;
}

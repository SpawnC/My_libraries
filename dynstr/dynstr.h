#ifndef MYLIB_H
#define MYLIB_H
#include <stddef.h>
#include <stdbool.h>
typedef struct {
    char  *data;
    size_t len;      
    size_t cap;      
} Str;
Str    str_new(const char *init);
Str    str_from(const char *s, size_t n);
Str    str_with_cap(size_t cap);
void   str_free(Str *s);
void   str_clear(Str *s);
void   str_append(Str *s, const char *cstr);
void   str_append_char(Str *s, char c);
void   str_append_str(Str *s, const Str *other);
void   str_printf(Str *s, const char *fmt, ...);
void   str_reserve(Str *s, size_t need);
Str    str_clone(const Str *s);
bool   str_eq(const Str *a, const Str *b);
bool   str_eq_cstr(const Str *a, const char *b);
int    str_find(const Str *s, const char *needle); 
typedef struct {
    int   *data;
    size_t len;
    size_t cap;
} IntVec;

IntVec vec_new(size_t cap);
void   vec_free(IntVec *v);
void   vec_clear(IntVec *v);
void   vec_reserve(IntVec *v, size_t need);
void   vec_push(IntVec *v, int value);
int    vec_pop(IntVec *v);         
int    vec_get(const IntVec *v, size_t i);
void   vec_set(IntVec *v, size_t i, int value);
bool   vec_is_empty(const IntVec *v);
void   vec_sort(IntVec *v);         
int    vec_sum(const IntVec *v);

#endif 

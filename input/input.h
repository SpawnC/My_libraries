#ifndef INPUT_H
#define INPUT_H
#include <stdbool.h>
#include <stddef.h>

/* All functions return false when input ends (EOF). */
bool input_line(const char* prompt, char* buf, size_t size);
bool input_int(const char* prompt, int* out);
bool input_int_range(const char* prompt, int min, int max, int* out);
bool input_double(const char* prompt, double* out);
bool input_yes_no(const char* prompt, bool* out);
#endif

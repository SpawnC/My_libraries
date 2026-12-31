#include "input.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Extra characters of a long line are discarded. */
bool input_line(const char* prompt, char* buf, size_t size) {
    if (!buf || size == 0) return false;
    if (prompt) {
        printf("%s", prompt);
        fflush(stdout);
    }
    size_t len = 0;
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (len + 1 < size) buf[len++] = (char)c;
    }
    buf[len] = '\0';
    return c != EOF || len > 0;
}

static bool only_spaces(const char* s) {
    while (isspace((unsigned char)*s)) s++;
    return *s == '\0';
}

bool input_int_range(const char* prompt, int min, int max, int* out) {
    char buf[64];
    if (min > max) return false;
    while (input_line(prompt, buf, sizeof buf)) {
        char* end;
        errno = 0;
        long v = strtol(buf, &end, 10);
        if (end != buf && only_spaces(end) && errno == 0 && v >= min && v <= max) {
            *out = (int)v;
            return true;
        }
        printf("Enter an integer from %d to %d.\n", min, max);
    }
    return false;
}

bool input_int(const char* prompt, int* out) {
    return input_int_range(prompt, INT_MIN, INT_MAX, out);
}

bool input_double(const char* prompt, double* out) {
    char buf[64];
    while (input_line(prompt, buf, sizeof buf)) {
        char* end;
        errno = 0;
        double v = strtod(buf, &end);
        if (end != buf && only_spaces(end) && errno == 0 && isfinite(v)) {
            *out = v;
            return true;
        }
        printf("Enter a number.\n");
    }
    return false;
}

bool input_yes_no(const char* prompt, bool* out) {
    char buf[16];
    while (input_line(prompt, buf, sizeof buf)) {
        if (!strcmp(buf, "y") || !strcmp(buf, "Y")) { *out = true; return true; }
        if (!strcmp(buf, "n") || !strcmp(buf, "N")) { *out = false; return true; }
        printf("Enter y or n.\n");
    }
    return false;
}

#include "input.h"
#include <stdio.h>

int main(void) {
    char name[32];
    int age;
    bool again;
    if (!input_line("Name: ", name, sizeof name)) return 1;
    if (!input_int_range("Age: ", 0, 150, &age)) return 1;
    if (!input_yes_no("Is this correct? (y/n): ", &again)) return 1;
    printf("%s, %d, %s\n", name, age, again ? "yes" : "no");
    return 0;
}

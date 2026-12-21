#include <stddef.h>
#include <stdio.h>
#include "app.h"
int main(void) {
    printf("patterns_t %zu, trk_sel %zu, absolute %zu\n", sizeof pats, offsetof(settings_t,trk_sel), sizeof pats + offsetof(settings_t,trk_sel));
}

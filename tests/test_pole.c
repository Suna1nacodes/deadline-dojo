#include <stdio.h>
#include "pole.h"

int main(void) {
    Pole p;
    pole_init(&p, 0.05);
    int fell = 0;

    for (int i = 0; i < 2000; i++) {
        pole_step(&p, 0.0, 0.001);   /* no push at all */
        if (pole_fallen(&p)) fell = 1;
    }

    if (fell) {
        printf("PASS: pole falls with no push\n");
        return 0;
    }
    printf("FAIL: pole should have fallen\n");
    return 1;
}
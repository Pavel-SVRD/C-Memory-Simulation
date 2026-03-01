#include <stdlib.h>
#include "mymalloc.h"

int main() {
    int x;
    free(&x);   // invalid pointer
    return 0;
}
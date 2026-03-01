#include <stdlib.h>
#include "mymalloc.h"
int main() {
    char *p = malloc(20);
    free(p + 1); // should exit with error about inappropriate pointer
    return 0;
}
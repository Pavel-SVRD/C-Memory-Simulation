#include <stdlib.h>
#include "mymalloc.h"
int main() {
    char *p = malloc(20);
    free(p);
    free(p); // should exit(2)
    return 0;
}
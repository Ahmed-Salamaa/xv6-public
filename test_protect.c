#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
    char *ptr = sbrk(4096) ;
    
    ptr = (char*)((uint)ptr & ~(4096-1));

    printf(1, "Making it read-only...\n");
    mprotect(ptr, 1);

    printf(1, "Trying to write to it! (This should crash!)\n");
    *ptr = 'a';

    printf(1, "If this prints, mprotect failed!\n");
    exit();
}
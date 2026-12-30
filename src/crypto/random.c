#include <stdlib.h>



int random_fill(void *buff, size_t len){
   
    #if defined(_WIN32)

    #elif defined(__linux__)

    #elif defined(__APPLE__)

    #else
        #error "Unsupported operating system"

    #endif
}
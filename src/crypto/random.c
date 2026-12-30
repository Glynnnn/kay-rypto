#include <stdlib.h>
#include <stdio.h>



int random_fill(void *buff, size_t len){
   
    #if defined(_WIN32)
        #include <windows.h>
        #include <bcrypt.h>

        NTSTATUS status = BCryptGenRandom(NULL, buff, len, BCRYPT_USE_SYSTEM_PREFERRED_RNG);

        return BCRYPT_SUCCESS(status) ? 0 : -1;

    #elif defined(__linux__)
        #include <sys/random.h>
        #include <errno.h>
        ssize_t bytes = getrandom(buff, len, 0); 

        if (bytes >= 0 && (size_t)bytes == len){
            return 0;
        }
        perror("getrandom");
        return -1;

    #elif defined(__APPLE__)
        #include <stdlib.h>
        arc4random_buf(buff, len);
        return 0;

    #else
        #error "Unsupported operating system"

    #endif
}
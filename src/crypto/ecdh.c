#include <time.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

#include "ecc.h"
#include "uint256.h"


void sleep_seconds(double time){

    #ifdef _WIN32

        #include <windows.h>
        Sleep((time * 1000.0))
    
    #else
        struct timespec wait_time = {
            .tv_sec = (time_t)time,
            .tv_nsec = (long)((time - (time_t)time) * 1e9)
        };

        while (nanosleep(&wait_time, &wait_time) == -1 && errno == EINTR) {
            // wait_time is automatically updated with the remaining duration
        }
    #endif

}


// assigns calculated pub key from point multiplication on given curve and generator point from priv key to provided ecc_point_t *ptr
void calculate_pub_key(ecc_point_t *pub_key_result, uint256_t *priv_key, curve_t *curve){
    // secret = partner_pub_key * priv_key

    const double PUB_KEY_TIME = 0.25;

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    ecc_point_t point = point_multiply(&curve->GENERATOR, priv_key, &curve->PRIME, &curve->A);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    if (elapsed < PUB_KEY_TIME) {
        double remaining = PUB_KEY_TIME - elapsed;

        sleep_seconds(remaining);
    }

    *pub_key_result = point;

}

// assigns calculated shared secret from point multiplication on given curve and partner pub key from priv key to provided ecc_point_t *ptr
void derive_shared_secret(ecc_point_t *secret_result, ecc_point_t *partner_pub_key, uint256_t *priv_key, curve_t *curve){
    // secret = partner_pub_key * priv_key
    *secret_result = point_multiply(partner_pub_key, priv_key, &curve->PRIME, &curve->A);
}
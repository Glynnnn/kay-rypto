#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#include "uint256.h"
#include "mod_uint256.h"
#include "ecc.h"

#define M UINT64_MAX

int main() {

    const uint256_t a = UINT256_ZERO;
    const uint256_t b = {{7, 0, 0, 0}};

    const uint256_t P = {{
        0xFFFFFFFEFFFFFC2FULL,
        UINT64_MAX,
        UINT64_MAX,
        UINT64_MAX
    }};

    // const uint64_t n = 9223372036854775779;
    // const uint64_t bob_d = 5;
    // const uint64_t alice_d = 6;

    
    const ecc_point_t G = {
        .x = {{
            0x59F2815B16F81798ULL,
            0x029BFCDB2DCE28D9ULL,
            0x55A06295CE870B07ULL,
            0x79BE667EF9DCBBACULL
        }},
        .y = {{
            0x9C47D08FFB10D4B8ULL,
            0xFD17B448A6855419ULL,
            0x5DA4FBFC0E1108A8ULL,
            0x483ADA7726A3C465ULL
        }},
        .infinity = false
    };

    const uint256_t N = {{
        0xBFD25E8CD0364141ULL,
        0xBAAEDCE6AF48A03BULL,
        0xFFFFFFFFFFFFFFFEULL,
        0xFFFFFFFFFFFFFFFFULL
    }};

    const uint256_t H = {{1, 0, 0, 0}};


    uint256_t d = uint256_sub(&N, &UINT256_ZERO);
    // uint256_t d = {{10, 0, 0, 0}};

    clock_t start = clock();
    ecc_point_t result = point_multiply(&G, &d, &P, &a);
    time_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Elapsed Time: %.4f\n", elapsed);



    uint256_print_hex(&result.x);
    uint256_print_hex(&result.y);
    printf("Infinity: %d\n", result.infinity);


    return 0;


}
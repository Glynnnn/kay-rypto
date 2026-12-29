#include "string.h"

#include "uint256.h"
#include "mod_uint256.h"


// if a + b >= p then it needs to wrap around
// if a > p - b then a + p >= p
// when a = b >= p; (a + b) % p == a - (p - b) 
uint256_t uint256_mod_add(const uint256_t *a, const uint256_t *b, const uint256_t *p){

    if (uint256_compare(a, &UINT256_ZERO) == 0){
        return *b;
    }
    if (uint256_compare(b, &UINT256_ZERO) == 0){
        return *a;
    }
    if (uint256_compare(p, &UINT256_ZERO) == 0){
        return UINT256_ZERO;
    }

    uint256_t difference = uint256_sub(p, b);

    int comparison = uint256_compare(a, &difference);

    if (comparison == 1 || comparison == 0){
        return uint256_sub(a, &difference);
    }
    
    return uint256_add(a, b);

}

uint256_t uint256_mod_sub(const uint256_t *a, const uint256_t *b, const uint256_t *p){

    if (uint256_compare(b, &UINT256_ZERO) == 0){
        return *a;
    }

    if ( uint256_compare(p, &UINT256_ZERO) == 0){
        return UINT256_ZERO;
    }

    // if a < b then there is a wrap around
    // in this case p - (b - a)
    // a - b mod p == p - (b - a)

    if (uint256_compare(a, b) == -1){
        uint256_t diff = uint256_sub(b, a);
        return uint256_sub(p, &diff);
    }
    return uint256_sub(a, b);

}

uint256_t uint256_mod_multiply(const uint256_t *a, const uint256_t *b, const uint256_t *p){


    if (uint256_compare(a, &UINT256_ZERO) == 0 || uint256_compare(b, &UINT256_ZERO) == 0 || uint256_compare(p, &UINT256_ZERO) == 0){
        return UINT256_ZERO;
    }

    uint256_t result = {{0, 0, 0, 0}};

    // each time b is a 1 we double and add

    for (int i = 255; i >= 0; i--){
        result = uint256_mod_add(&result, &result, p);

        if (uint256_get_bit(b, i)){
            result = uint256_mod_add(&result, a, p);
        }

    }
    return result;

}

uint256_t uint256_mod_pow(const uint256_t *a, const uint256_t *b, const uint256_t *p){
    

    
    if (uint256_compare(p, &UINT256_ZERO) == 0){
        return UINT256_ZERO;
    }

    uint256_t result = {{0, 0, 0, 0}};

    if (uint256_compare(b, &UINT256_ZERO) == 0){
        result.limbs[0] = 1;
        return result;
    }


    for (int i = 255; i >= 0; i--){

        result = uint256_mod_multiply(&result, &result, p);

        if (uint256_get_bit(b, i) == 1){

            if (uint256_compare(&result, &UINT256_ZERO) == 0){
                memcpy(result.limbs, a->limbs, sizeof(result.limbs));
            }
            else{
                result = uint256_mod_multiply(&result, a, p);
            }

        }
    }
    return result;
}

// only works when p is prime
uint256_t uint256_mod_fermat_inverse(const uint256_t *a, const uint256_t *p){

    // inverse of a (a^-1) = a^p-2

    if (uint256_compare(a, &UINT256_ZERO) == 0 || uint256_compare(p, &UINT256_ZERO) == 0){
        return UINT256_ZERO;
    }
    else{
        uint256_t exponent = uint256_sub(p, &UINT256_TWO);
        return uint256_mod_pow(a, &exponent, p);
    }

}
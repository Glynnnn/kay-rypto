#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>


#include "uint256.h"

const uint256_t UINT256_ZERO = {{0, 0, 0, 0}};

const uint256_t UINT256_ONE = {{1, 0, 0, 0}};
const uint256_t UINT256_TWO = {{2, 0, 0, 0}};
const uint256_t UINT256_THREE = {{3, 0, 0, 0}};
const uint256_t UINT256_FOUR = {{4, 0, 0, 0}};

const uint256_t UINT256_MAX = {{
    UINT64_MAX,
    UINT64_MAX,
    UINT64_MAX,
    UINT64_MAX
}};

// TODO

// MAKE POINTERS CONST POINTERS
// MAKE ALL UINT256_INT ARGS PTRS
// PASS RESULT AS A POINTER



// a > b -> return 1
// a < b -> return -1
// a == b -> return 0
int uint256_compare(const uint256_t *a, const uint256_t *b){

    for (int i = 3; i >= 0; i--){
        if (a->limbs[i] > b->limbs[i]) return 1;
        if (a->limbs[i] < b->limbs[i])return -1;
    }
    return 0;
}

uint256_t uint256_add(const uint256_t *a, const uint256_t *b){

    uint256_t result;

    int carry = 0;

    for (int i = 0; i < 4; i++){

        uint64_t sum = (a->limbs[i] + carry) + b->limbs[i];

        carry = (sum < a->limbs[i] || sum == a->limbs[i] && carry) ? 1 : 0;

        result.limbs[i] = sum;

    }

    return result;

}


uint256_t uint256_sub(const uint256_t *a, const uint256_t *b){

    uint256_t result;
    int borrow = 0;

    for (int i = 0; i < 4; i++){

        uint64_t diff = (a->limbs[i] - borrow) - b->limbs[i];

        borrow = (diff > a->limbs[i] || (a->limbs[i] == diff && borrow));

        // borrow = (a->limbs[i] < b->limbs[i] || (a->limbs[i] == b->limbs[i] && borrow) ? 1 : 0);

        result.limbs[i] = diff;
    }


    return result;

}

uint256_t uint256_multiply(const uint256_t *a, const uint256_t *b){

    uint256_t result = {{0, 0, 0, 0}};

    for (int i = 3; i >= 0; i--){
        for (int j = 63; j >= 0; j--){

            // double
            result = uint256_add(&result, &result);

            if (b->limbs[i] & (1ULL << j)){
                // add if bit is 1
                result = uint256_add(&result, a);
            }
        }
    }

    return result;

}

uint256_t uint256_pow(const uint256_t *a, const uint256_t *b){

    uint256_t result = {{0, 0, 0, 0}};

    if (uint256_compare(b, &UINT256_ZERO) == 0){
        result.limbs[0] = 1ULL;
    }

    for (int i = 3; i >=0; i--){

        for (int j = 63; j >= 0; j--){
            //sqaure
            result = uint256_multiply(&result, &result);

            
            if (b->limbs[i] & (1ULL << j)){
                
                // reached first 1 bit so needs to be initilised
                // otherwise result will be zero forever
                if (uint256_compare(&result, &UINT256_ZERO) == 0){
                    memcpy(result.limbs, a->limbs, sizeof(result.limbs));
                }   
                else{
                    result = uint256_multiply(&result, a);
                }
                
            }

        }

    }
    return result;

}

// returns the bit value of the specified bit
// returns -1 for invalid specfied bit
int uint256_get_bit(const uint256_t *a, uint16_t target_bit){

    if (target_bit > 255 || target_bit < 0){
        return -1;
    }

    uint16_t limb = target_bit / 64;
    uint16_t bit = target_bit % 64;

    return ((a->limbs[limb] & (1ULL << bit)) >= 1) ? 1 : 0;

}

uint256_t uint256_shift_l(const uint256_t *a, uint16_t shift_amount){


    uint256_t result = {{0, 0, 0, 0}};

    // if shift amount greater than length return 0 straight away
    if (shift_amount > 255){
        return result;
    }

    uint16_t result_limb = 0;
    uint16_t result_bit = 0;

    uint16_t reference_limb = 0;
    uint16_t reference_bit = 0;

    // set all bits up to shift amount to 0
    // starting from shift amount loop through each bit untill 255 and set it to the bit in number
    
    for (int i = 0; i + shift_amount < 256; i++){

        result_limb = (i + shift_amount) / 64;
        result_bit = (i + shift_amount) % 64;

        reference_limb = i / 64;
        reference_bit = i % 64;

        if (a->limbs[reference_limb] & (1ULL << reference_bit)){

            result.limbs[result_limb] |= (1ULL << result_bit);
        
        }

    }

    return result;
}

uint256_t uint256_shift_r(const uint256_t *a, uint16_t shift_amount){

    uint256_t result = {0, 0, 0, 0};

    if (shift_amount > 255){
        return result;
    }

    uint16_t result_limb = 0;
    uint16_t result_bit = 0;

    uint16_t reference_limb = 0;
    uint16_t reference_bit = 0;

    for (int i = 255; i - shift_amount >= 0; i--){

        result_limb = (i - shift_amount) / 64;
        result_bit = (i - shift_amount) % 64;

        reference_limb = i / 64;
        reference_bit = i % 64;

        if (a->limbs[reference_limb] & (1ULL << reference_bit)){

            result.limbs[result_limb] |= (1ULL << result_bit);

        }

    }
    return result;

}

void uint256_print_hex(const uint256_t *x)
{
    printf("0x");

    for (int i = 3; i >= 0; i--) {
        printf("%016" PRIx64 " ", x->limbs[i]);
    }

    printf("\n");
}


int hex_to_val(char c){

    if (c >= '0' && c <= '9'){
        return c - '0';
    }
    if (c >= 'A' && c <= 'F'){
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f'){
        return c - 'a' + 10;
    }
    return -1;

}

// takes in a hex value formatted as either "0xABC123" or "ABC123" and returns it in uint256 form
uint256_t hex_to_uint256(char *hex){

    const int HEX_LEN = 64;
    const int LIMB_LEN = HEX_LEN / 4;

    int offset = 0;
    int hex_len = strnlen(hex, 256);

    if (hex[1] == 'x' || hex[1] == 'X'){
        offset = 2 * sizeof(char);
    }

    if (hex_len - offset > HEX_LEN){
        printf("Hex Value must be 64 bytes or smaller (64 chars)\n");
        return UINT256_ZERO; 
    }

    uint256_t result = {{0, 0, 0, 0}};
    char tmp_hex[HEX_LEN];
    memset(tmp_hex, '0', sizeof(tmp_hex));

    int dest_offset = sizeof(tmp_hex) - (hex_len - offset);

    memcpy(tmp_hex + dest_offset, hex + offset, hex_len - offset);

    for (int i = 0; i < HEX_LEN; i++){
        int limb = i / LIMB_LEN;
        int bit_offset = (i % LIMB_LEN) * 4;

        int nibble = hex_to_val(tmp_hex[(HEX_LEN - 1) - i]);
        if (nibble == -1){
            printf("Invalid Hex Character: %c\n", tmp_hex[(HEX_LEN - 1) - i]);
            return UINT256_ZERO;
        }
        result.limbs[limb] |= (uint64_t)nibble << bit_offset;
    }
    return result;

}



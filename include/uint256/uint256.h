#ifndef UINT64_T_H
#define UINT64_T_H

#include <stdint.h>

typedef struct{
    uint64_t limbs[4];  // limbs[0] is least significant
} uint256_t;

extern const uint256_t UINT256_ZERO;
extern const uint256_t UINT256_ONE;
extern const uint256_t UINT256_TWO;
extern const uint256_t UINT256_THREE;
extern const uint256_t UINT256_FOUR;
extern const uint256_t UINT256_MAX;

uint256_t uint256_add(const uint256_t *a, const uint256_t *b);
uint256_t uint256_sub(const uint256_t *a, const uint256_t *b);
uint256_t uint256_multiply(const uint256_t *a, const uint256_t *b);
uint256_t uint256_pow(const uint256_t *a, const uint256_t *b);
uint256_t uint256_shift_l(const uint256_t *a, const uint16_t shift_amount);
uint256_t uint256_shift_r(const uint256_t *a, uint16_t shift_amount);

int uint256_compare(const uint256_t *a, const uint256_t *b);
int uint256_get_bit(const uint256_t *a, uint16_t target_bit);
void uint256_print_hex(const uint256_t *x);
uint256_t hex_to_uint256(char *hex);

#endif
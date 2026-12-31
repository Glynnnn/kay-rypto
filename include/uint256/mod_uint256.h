#ifndef MOD_UINT256_H
#define MOD_UINT256_H

#include "uint256.h"

uint256_t uint256_mod_add(const uint256_t *a, const uint256_t *b, const uint256_t *p);
uint256_t uint256_mod_sub(const uint256_t *a, const uint256_t *b, const uint256_t *p);
uint256_t uint256_mod_multiply(const uint256_t *a, const uint256_t *b, const uint256_t *p);
uint256_t uint256_mod_pow(const uint256_t *a, const uint256_t *b, const uint256_t *p);
uint256_t uint256_mod_fermat_inverse(const uint256_t *a, const uint256_t *p);

#endif
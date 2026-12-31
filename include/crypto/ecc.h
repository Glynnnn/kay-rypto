#ifndef ECC_H
#define ECC_H

#include <stdbool.h>

#include "uint256.h"


typedef struct
{
    uint256_t x;
    uint256_t y;
    bool infinity;
    
} ecc_point_t;

typedef struct{

    uint256_t X;
    uint256_t Y;
    uint256_t Z;

} jacobian_point_t;

typedef struct{

    const uint256_t A;
    const uint256_t B;
    const uint256_t PRIME;
    const uint256_t N;  // curve order (num points on curve)(can be calculated via complex math)
    const ecc_point_t GENERATOR;

} curve_t;

extern const ecc_point_t INFINITY;
extern const jacobian_point_t JACOBIAN_INFINITY;
extern const curve_t SECP256K1;
extern const curve_t SECP256R1;

ecc_point_t point_double(const ecc_point_t *point, const uint256_t *prime, const uint256_t *a);
ecc_point_t point_add(const ecc_point_t *point1, const ecc_point_t *point2, const uint256_t *prime, const uint256_t *a);
ecc_point_t point_multiply(const ecc_point_t *point, const uint256_t *scalar, const uint256_t *prime, const uint256_t *curve_a);

ecc_point_t affine_point_multiply(const ecc_point_t *point, const uint256_t *scalar, const uint256_t *prime, const uint256_t *curve_a);
jacobian_point_t affine_to_jacobian( const ecc_point_t *point);
ecc_point_t jacobian_to_affine(jacobian_point_t *jacobian, const uint256_t *prime);
jacobian_point_t jacobian_point_double(jacobian_point_t *point, const uint256_t *prime, const uint256_t *curve_a);
jacobian_point_t jacobian_point_add(jacobian_point_t *point1, jacobian_point_t *point2, const uint256_t *prime, const uint256_t *curve_a);

int generate_priv_key(uint256_t *priv_key, const uint256_t *curve_n);

#endif
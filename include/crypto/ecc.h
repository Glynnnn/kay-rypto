#include <stdbool.h>

#include "uint256.h"


typedef struct
{
    uint256_t x;
    uint256_t y;
    bool infinity;
    
} ecc_point_t;

extern const ecc_point_t INFINITY;

ecc_point_t point_double(const ecc_point_t *point, const uint256_t *prime, const uint256_t *a);
ecc_point_t point_add(const ecc_point_t *point1, const ecc_point_t *point2, const uint256_t *prime, const uint256_t *a);
ecc_point_t point_multiply(const ecc_point_t *point, const uint256_t *scalar, const uint256_t *prime, const uint256_t *curve_a);



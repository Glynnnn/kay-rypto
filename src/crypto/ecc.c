#include <stdbool.h>


#include "uint256.h"
#include "mod_uint256.h"
#include "ecc.h"

const ecc_point_t INFINITY = {.x={0, 0, 0, 0}, .y={0, 0, 0, 0}, .infinity=true};

ecc_point_t point_double(const ecc_point_t *point, const uint256_t *prime, const uint256_t *a){

    if ((point->infinity || uint256_compare(&point->y, &UINT256_ZERO) == 0)){
        // point is at infinity
        // therefore curve arithmetic will not work

        return INFINITY;
    }

    ecc_point_t result;

    /*
         3x^2 + a
    m = ----------
            2y
    */


    uint256_t m = uint256_mod_pow(&point->x, &UINT256_TWO, prime);
    m = uint256_mod_multiply(&m, &UINT256_THREE, prime);

    // m is now top of gradient formula
    m = uint256_mod_add(&m, a, prime);

    uint256_t tmp = uint256_mod_multiply(&point->y, &UINT256_TWO, prime);

    // there is no division in Elliptic curve arithmetic so instead we multiply by the inverse
    // a / b ≡ a * b^-1 (mod p)
    tmp = uint256_mod_fermat_inverse(&tmp, prime);

    m = uint256_mod_multiply(&m, &tmp, prime);

    // new_x = m^2 - 2x

    uint256_t new_x = uint256_mod_pow(&m, &UINT256_TWO, prime);
    tmp = uint256_mod_multiply(&point->x, &UINT256_TWO, prime);
    new_x = uint256_mod_sub(&new_x, &tmp, prime);
    result.x = new_x;

    // new_y = m(x - new_x) - y

    tmp = uint256_mod_sub(&point->x, &new_x, prime);
    tmp = uint256_mod_multiply(&m, &tmp, prime);
    result.y = uint256_mod_sub(&tmp, &point->y, prime);
    
    result.infinity = false;

    return result;
}


ecc_point_t point_add(const ecc_point_t *point1, const ecc_point_t *point2, const uint256_t *prime, const uint256_t *a){

    // adding a point to infinity will equal the non infinity point
    if (point1->infinity){
        return *point2;
    }
    if (point2->infinity){
        return *point1;
    }

    if (uint256_compare(&point1->x, &point2->x) == 0 && uint256_compare(&point1->y, &point2->y) != 0){
        // point1 and point2 are mirrors and therefore adding them will should result in infinity
        // this is because x coor are equal and therefore will never be a 3rd intersection of the curve
        return INFINITY;
    }

    if (uint256_compare(&point1->x, &point2->x) == 0 && uint256_compare(&point1->y, &point2->y) == 0){
        // both points are the same and therefore point1 should be doubled
        return point_double(point1, prime, a);
    }

    ecc_point_t result;

    /*
        y2 - y1
    m = -------
        x2 - x1
    */

    uint256_t m = uint256_mod_sub(&point2->y, &point1->y, prime);
    uint256_t tmp = uint256_mod_sub(&point2->x, &point1->x, prime);
    tmp = uint256_mod_fermat_inverse(&tmp, prime);

    m = uint256_mod_multiply(&m, &tmp, prime);

    // new_x = m^2 - x1 - x2
    tmp = uint256_mod_pow(&m, &UINT256_TWO, prime);
    tmp = uint256_mod_sub(&tmp, &point1->x, prime);
    result.x = uint256_mod_sub(&tmp, &point2->x, prime);

    // new_y = m(x1 - new_x)-y1
    tmp = uint256_mod_sub(&point1->x, &result.x, prime);
    tmp = uint256_mod_multiply(&m, &tmp, prime);
    result.y = uint256_mod_sub(&tmp, &point1->y, prime);

    result.infinity = false;

    return result;

}


ecc_point_t point_multiply(const ecc_point_t *point, const uint256_t *scalar, const uint256_t *prime, const uint256_t *curve_a){

    // uses the double and add technique where each bit of scalar determines double or double + add

    ecc_point_t result = INFINITY;

    for (int i = 255; i >= 0; i--){

        result = point_double(&result, prime, curve_a);

        
        if (uint256_get_bit(scalar, i) == 1){
            result = point_add(&result, point, prime, curve_a);

        }

    }
    return result;

}




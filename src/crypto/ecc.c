#include <stdbool.h>

#include "uint256.h"
#include "mod_uint256.h"
#include "ecc.h"
#include "random.h"

const ecc_point_t INFINITY = {.x={0, 0, 0, 0}, .y={0, 0, 0, 0}, .infinity=true};
const jacobian_point_t JACOBIAN_INFINITY = {.X={0, 0, 0, 0}, .Y={0, 0, 0, 0}, .Z={0, 0, 0, 0}};

const curve_t SECP256K1 = {
    .A={{0, 0, 0, 0}},
    .B={{7, 0, 0, 0}},
    .PRIME={{
            0xFFFFFFFEFFFFFC2FULL,
            UINT64_MAX,
            UINT64_MAX,
            UINT64_MAX
        }},
    .N={{
        0xBFD25E8CD0364141ULL,
        0xBAAEDCE6AF48A03BULL,
        0xFFFFFFFFFFFFFFFEULL,
        0xFFFFFFFFFFFFFFFFULL
        }},
    .GENERATOR={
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
        }
};

const curve_t SECP256R1 = {
    .A={{
        0xFFFFFFFFFFFFFFFCULL,
        0x00000000FFFFFFFFULL,
        0x0000000000000000ULL,
        0xFFFFFFFF00000001ULL
    }},
    .B={{
        0x3BCE3C3E27D2604BULL,
        0x651D06B0CC53B0F6ULL,
        0xB3EBBD55769886BCULL,
        0x5AC635D8AA3A93E7ULL
    }},
    .PRIME={{
        0xFFFFFFFFFFFFFFFFULL,
        0x00000000FFFFFFFFULL,
        0x0000000000000000ULL,
        0xFFFFFFFF00000001ULL
    }},
    .N={{
        0xF3B9CAC2FC632551ULL,
        0xBCE6FAADA7179E84ULL,
        0xFFFFFFFFFFFFFFFFULL,
        0xFFFFFFFF00000000ULL
    }},
    .GENERATOR={
        .x = {{
            0xF4A13945D898C296ULL,
            0x77037D812DEB33A0ULL,
            0xF8BCE6E563A440F2ULL,
            0x6B17D1F2E12C4247ULL
        }},
        .y = {{
            0xCBB6406837BF51F5ULL,
            0x2BCE33576B315ECEULL,
            0x8EE7EB4A7C0F9E16ULL,
            0x4FE342E2FE1A7F9BULL
        }},
        .infinity = false
        }
};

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

// much slower than the jacobian equivalant because it calls the mod inverse for each point double and add
ecc_point_t affine_point_multiply(const ecc_point_t *point, const uint256_t *scalar, const uint256_t *prime, const uint256_t *curve_a){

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


jacobian_point_t affine_to_jacobian( const ecc_point_t *point){

    // init jacobian point as x=point.x, y=point.y, z=1 (or 0 if infinity)
    jacobian_point_t jacobian = {.X=point->x, .Y=point->y, .Z=point->infinity ? UINT256_ZERO : UINT256_ONE};

    return jacobian;

}


ecc_point_t jacobian_to_affine(jacobian_point_t *jacobian, const uint256_t *prime){

    /*
         X
    x = ---
        Z^2
    
         Y
    y = ---
        Z^3
    */

    ecc_point_t result;

    // Z^2
    uint256_t tmp = uint256_mod_multiply(&jacobian->Z, &jacobian->Z, prime);
    
    tmp = uint256_mod_fermat_inverse(&tmp, prime);

    // X / Z^2 or X * (Z^2)^-1
    result.x = uint256_mod_multiply(&jacobian->X, &tmp, prime);

    // Z^3
    tmp = uint256_mod_pow(&jacobian->Z, &UINT256_THREE, prime);
    
    tmp = uint256_mod_fermat_inverse(&tmp, prime);
    // Y / Z^3 or Y * (Z^3)^-1
    result.y = uint256_mod_multiply(&jacobian->Y, &tmp, prime);

    result.infinity = uint256_compare(&jacobian->Z, &UINT256_ZERO) == 0 ? 1 : 0;

    return result;

}


jacobian_point_t jacobian_point_double(jacobian_point_t *point, const uint256_t *prime, const uint256_t *curve_a){

    if (uint256_compare(&point->Y, &UINT256_ZERO) == 0 || uint256_compare(&point->Z, &UINT256_ZERO) == 0){
        // point is at infinity
        // doubling at infinity equals infinity
        return JACOBIAN_INFINITY;

    }

    // M = 3X^2 + aZ^4

    uint256_t tmp = uint256_mod_multiply(&point->X, &point->X, prime);  // x^2
    uint256_t M = uint256_mod_multiply(&tmp, &UINT256_THREE, prime);
    tmp = uint256_mod_pow(&point->Z, &UINT256_FOUR, prime);
    tmp = uint256_mod_multiply(&tmp, curve_a, prime);
    M = uint256_mod_add(&M, &tmp, prime);

    // S = 4XY^2

    uint256_t y_val = uint256_mod_multiply(&point->Y, &point->Y, prime); // Y^2
    uint256_t S = uint256_mod_multiply(&point->X, &UINT256_FOUR, prime);
    S = uint256_mod_multiply(&S, &y_val, prime);

    // new_X = M^2 - 2S

    tmp = uint256_mod_add(&S, &S, prime);  // 2S
    uint256_t new_X = uint256_mod_multiply(&M, &M, prime);  // M^2
    new_X = uint256_mod_sub(&new_X, &tmp, prime);

    // new_Y = M(S - new_X) - 8Y^4

    tmp = uint256_mod_sub(&S, &new_X, prime);  // (S - new_X) 
    uint256_t new_Y = uint256_mod_multiply(&M, &tmp, prime);  // M(S - new_X) 
    y_val = uint256_mod_multiply(&y_val, &point->Y, prime);  // Y^4
    y_val = uint256_mod_multiply(&y_val, &point->Y, prime);  // Y^4
    const uint256_t EIGHT = {{8, 0, 0, 0}};
    tmp = uint256_mod_multiply(&y_val, &EIGHT, prime);  // 8Y^4
    new_Y = uint256_mod_sub(&new_Y, &tmp, prime);


    // new_Z = 2XY

    tmp = uint256_mod_add(&point->Y, &point->Y, prime);
    tmp = uint256_mod_multiply(&tmp, &point->Z, prime);


    // result->X = new_X;
    // result->Y = new_Y;
    // result->Z= tmp;

    jacobian_point_t result = {.X = new_X, .Y = new_Y, .Z = tmp};

    return result;

}


jacobian_point_t jacobian_point_add(jacobian_point_t *point1, jacobian_point_t *point2, const uint256_t *prime, const uint256_t *curve_a){


    if (uint256_compare(&point1->Z, &UINT256_ZERO) == 0){
        
        // result->X = point2->X;
        // result->Y = point2->Y;
        // result->Z = point2->Z;
        return *point2;
    }
    if (uint256_compare(&point2->Z, &UINT256_ZERO) == 0){
        
        // result->X = point1->X;
        // result->Y = point1->Y;
        // result->Z = point1->Z;
        return *point1;
    }

    // U1 = X1 * Z2^2
    uint256_t U1 = uint256_mod_multiply(&point2->Z, &point2->Z, prime);  // Z2^2
    U1 = uint256_mod_multiply(&point1->X, &U1, prime);

    // U2 = X2 * Z1^2
    uint256_t U2 = uint256_mod_multiply(&point1->Z, &point1->Z, prime);  // Z1^2
    U2 = uint256_mod_multiply(&point2->X, &U2, prime);

    // S1 = Y1 * Z2^3
    uint256_t S1 = uint256_mod_pow(&point2->Z, &UINT256_THREE, prime);  // Z2^3
    S1 = uint256_mod_multiply(&S1, &point1->Y, prime);

    // S2 = Y2 * Z1^3
    uint256_t S2 = uint256_mod_pow(&point1->Z, &UINT256_THREE, prime);  // Z1^3
    S2 = uint256_mod_multiply(&S2, &point2->Y, prime);

    // H = U2 - U1
    uint256_t H = uint256_mod_sub(&U2, &U1, prime);

    // R = S2 - S1
    uint256_t R = uint256_mod_sub(&S2, &S1, prime);

    if (uint256_compare(&H, &UINT256_ZERO) == 0){
        
        if (uint256_compare(&R, &UINT256_ZERO) == 0){
            return jacobian_point_double(point1, prime, curve_a);
        }

        if(uint256_compare(&R, &UINT256_ZERO) != 0){
            return JACOBIAN_INFINITY;
        }
        
    }

    // V = U1 * H^2
    uint256_t V = uint256_mod_multiply(&H, &H, prime);
    V = uint256_mod_multiply(&V, &U1, prime);

    // X3 = R^2 - H^3 - 2V
    // reusue U vals 
    U1 = uint256_mod_multiply(&R, &R, prime);  // R^2
    U2 = uint256_mod_pow(&H, &UINT256_THREE, prime);  // H^3

    uint256_t X3 = uint256_mod_sub(&U1, &U2, prime);  // R^2 - H^3
    U1 = uint256_mod_add(&V, &V, prime);  // 2V
    X3 = uint256_mod_sub(&X3, &U1, prime);

    // Y3 = R(V - X3) - S1 * H^3
    U2 = uint256_mod_multiply(&S1, &U2, prime);  // S1 * H^3
    U1 = uint256_mod_sub(&V, &X3, prime);  // (V - X3)
    U1 = uint256_mod_multiply(&R, &U1, prime);  // R(V - X3)
    U1 = uint256_mod_sub(&U1, &U2, prime);  // Y3

    // Z3 = Z1 * Z2 * H
    U2 = uint256_mod_multiply(&point1->Z, &point2->Z, prime);
    U2 = uint256_mod_multiply(&U2, &H, prime);

    jacobian_point_t result = {.X=X3, .Y=U1, .Z=U2};

    // result->X = X3;
    // result->Y = U1;
    // result->Z = U2;
    return result;

}


ecc_point_t point_multiply(const ecc_point_t *point, const uint256_t *scalar, const uint256_t *prime, const uint256_t *curve_a){

    jacobian_point_t result = JACOBIAN_INFINITY;
    jacobian_point_t original_point = affine_to_jacobian(point);

    for (int i = 255; i >= 0; i--){

        result = jacobian_point_double(&result, prime, curve_a);

        if (uint256_get_bit(scalar, i) == 1){
            result = jacobian_point_add(&result, &original_point, prime, curve_a);
        }

    }

    return jacobian_to_affine(&result, prime);

}


// takes a ptr to a uint256_t priv key and generates a random value to satisfy: 1 <= priv_key < curve_n
int generate_priv_key(uint256_t *priv_key, const uint256_t *curve_n){

    // 1 <= d < n

    uint256_t n = uint256_sub(curve_n, &UINT256_ONE);
    
    while (1)
    {
        if (random_fill(priv_key, sizeof(uint256_t)) != 0){
            return -1;
        }
    
        if (uint256_compare(priv_key, &UINT256_ONE) == -1){
            continue;       
        }
        if (uint256_compare(priv_key, &n) == 1){
            continue;
        }
        break;
    }

    return 0;

}





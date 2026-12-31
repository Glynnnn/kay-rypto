
#include "ecc.h"
#include "uint256.h"

// assigns calculated pub key from point multiplication on given curve and generator point from priv key to provided ecc_point_t *ptr
void calculate_pub_key(ecc_point_t *pub_key_result, uint256_t *priv_key, curve_t *curve){
    // secret = partner_pub_key * priv_key
    *pub_key_result = point_multiply(&curve->GENERATOR, priv_key, &curve->PRIME, &curve->A);
}

// assigns calculated shared secret from point multiplication on given curve and partner pub key from priv key to provided ecc_point_t *ptr
void derive_shared_secret(ecc_point_t *secret_result, ecc_point_t *partner_pub_key, uint256_t *priv_key, curve_t *curve){
    // secret = partner_pub_key * priv_key
    *secret_result = point_multiply(partner_pub_key, priv_key, &curve->PRIME, &curve->A);
}
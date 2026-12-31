#ifndef ECDH_H
#define ECHD_H

#include "ecc.h"
#include "uint256.h"

void calculate_pub_key(ecc_point_t *pub_key_result, uint256_t *priv_key, curve_t *curve);
void derive_shared_secret(ecc_point_t *secret_result, ecc_point_t *partner_pub_key, uint256_t *priv_key, curve_t *curve);

#endif
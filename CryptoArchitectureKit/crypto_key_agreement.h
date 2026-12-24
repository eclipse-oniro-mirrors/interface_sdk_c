/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup CryptoKeyAgreementApi
 * @{
 * @brief Describes the APIs provided by OpenHarmony for key agreement.
 * @since 20
 */

/**
 * @file crypto_key_agreement.h
 * @brief Defines key agreement APIs.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_key_agreement.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 20
 */

#ifndef CRYPTO_KEY_AGREEMENT_H
#define CRYPTO_KEY_AGREEMENT_H

#include "crypto_common.h"
#include "crypto_asym_key.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a struct for key agreement, which indicates the key agreement context.
 * @since 20
 */
typedef struct OH_CryptoKeyAgreement OH_CryptoKeyAgreement;

/**
 * @brief Creates a key agreement context based on the given algorithm name.
 * @param algoName [in] Key agreement algorithm name. Cannot be NULL. Values:
 *     - ECDH ECC series since API version 20: "ECC224", "ECC256", "ECC384", "ECC521".
 *     - ECDH BrainPool series since API version 20: "ECC_BrainPoolP160r1", "ECC_BrainPoolP160t1",
 *     "ECC_BrainPoolP192r1", "ECC_BrainPoolP192t1", "ECC_BrainPoolP224r1", "ECC_BrainPoolP224t1",
 *     "ECC_BrainPoolP256r1", "ECC_BrainPoolP256t1", "ECC_BrainPoolP320r1", "ECC_BrainPoolP320t1",
 *     "ECC_BrainPoolP384r1", "ECC_BrainPoolP384t1", "ECC_BrainPoolP512r1", "ECC_BrainPoolP512t1".
 *     - "ECC_Secp256k1" supported since API version 20.
 *     - "X25519" supported since API version 20.
 *     - DH series since API version 20: "DH_modp1536", "DH_modp2048", "DH_modp3072",
 *     "DH_modp4096", "DH_modp6144", "DH_modp8192", "DH_ffdhe2048", "DH_ffdhe3072",
 *     "DH_ffdhe4096", "DH_ffdhe6144", "DH_ffdhe8192".
 *     - "ECC192" supported since API version 26.0.0.
 * @param ctx [out] Pointer to the key agreement context pointer. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if algoName or ctx is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if key agreement operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_key_agreement.h/OH_CryptoKeyAgreement_Destroy {ctx}
 * @see OH_CryptoKeyAgreement_GenerateSecret
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoKeyAgreement_Create(const char *algoName, OH_CryptoKeyAgreement **ctx);

/**
 * @brief Generates a shared secret value.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoKeyAgreement context. Call order: first call OH_CryptoKeyAgreement_Create to create a key agreement
 * context, then call OH_CryptoKeyAgreement_GenerateSecret to generate a shared secret (0 or more times), and finally
 * call OH_CryptoKeyAgreement_Destroy to destroy the key agreement context (once). Different OH_CryptoKeyAgreement
 * contexts may be used concurrently, provided they do not share key objects.
 * @param ctx [in] A pointer to the key agreement context. The value cannot be NULL.
 * @param privkey [in] A private key. The value cannot be NULL.
 * @param pubkey [in] A public key. The value cannot be NULL.
 * @param secret [out] A pointer to the **Crypto_DataBlob** struct used to store the shared secret value. The value
 *     cannot be NULL. Before calling this method, initialize the structure pointed to by **secret** to {0}.
 *     Do not pre-allocate secret->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx, privkey, pubkey, or secret is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if the key agreement operation fails.
 *     Possible causes: the public key and private key do not belong to the same curve or
 *     algorithm, or the public key data is invalid.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {secret}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoKeyAgreement_GenerateSecret(OH_CryptoKeyAgreement *ctx, OH_CryptoPrivKey *privkey,
    OH_CryptoPubKey *pubkey, Crypto_DataBlob *secret);

/**
 * @brief Destroys the key agreement context.
 * This API is not concurrency-safe for the same context. Call this API to release the context when it is no
 * longer needed. This API can be called only once. After this call, the context is destroyed and must not be used
 * again.
 * @param ctx [in] Key agreement context.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoKeyAgreement_Destroy(OH_CryptoKeyAgreement *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_KEY_AGREEMENT_H */
/** @} */

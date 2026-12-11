/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

//  From nr_fapi_p7.h
#ifndef SRS_FAPI_P7_H
#define SRS_FAPI_P7_H

#if defined(__cplusplus)
extern "C" {
#endif

#include "nfapi_srs_data.h"
#include "nfapi.h"
#include "debug.h"

size_t get_srs_indication_size(const nfapi_nr_srs_indication_t *msg);
uint8_t get_tlv_padding(uint16_t tlv_length);

int unpack_nr_srs_normalized_channel_iq_matrix(void *pMessageBuf,
                                               uint32_t messageBufLen,
                                               void *pUnpackedBuf,
                                               uint32_t unpackedBufLen);
uint8_t unpack_nr_srs_indication_body(nfapi_nr_srs_indication_pdu_t *value, uint8_t **ppReadPackedMsg, uint8_t *end);
uint8_t unpack_nr_srs_indication(uint8_t **ppReadPackedMsg, uint8_t *end, void *msg);
int fapi_nr_message_header_unpack(uint8_t **pMessageBuf,
                                  uint32_t messageBufLen,
                                  void *pUnpackedBuf,
                                  uint32_t unpackedBufLen);
int fapi_nr_p7_message_unpack(void *pMessageBuf,
                              uint32_t messageBufLen,
                              void *pUnpackedBuf,
                              uint32_t unpackedBufLen);

void free_srs_indication(nfapi_nr_srs_indication_t *msg);

#if defined(__cplusplus)
}
#endif

#endif // FAPI_P7_H

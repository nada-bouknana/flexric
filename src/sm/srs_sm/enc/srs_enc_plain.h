/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#ifndef SRS_ENCRYPTION_PLAIN_H
#define SRS_ENCRYPTION_PLAIN_H

#include "../../../util/byte_array.h"
#include "../ie/srs_data_ie.h"


// Used for static polymorphism.
// View srs_enc_generic file
typedef struct{

} srs_enc_plain_t;


byte_array_t srs_enc_event_trigger_plain(srs_event_trigger_t const* event_trigger);

byte_array_t srs_enc_ind_hdr_plain(srs_ind_hdr_t const*);

byte_array_t srs_enc_ind_msg_plain(srs_ind_msg_t const*);

byte_array_t srs_enc_func_def_plain(srs_func_def_t const*);

#endif


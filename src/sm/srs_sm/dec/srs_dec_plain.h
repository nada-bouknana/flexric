/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */


#ifndef SRS_DECRYPTION_PLAIN_H
#define SRS_DECRYPTION_PLAIN_H

#include <stddef.h>
#include "../ie/srs_data_ie.h"


srs_event_trigger_t srs_dec_event_trigger_plain(size_t len, uint8_t const ev_tr[len]);

srs_ind_hdr_t srs_dec_ind_hdr_plain(size_t len, uint8_t const ind_hdr[len]);

srs_ind_msg_t srs_dec_ind_msg_plain(size_t len, uint8_t const ind_msg[len]);

srs_func_def_t srs_dec_func_def_plain(size_t len, uint8_t const func_def[len]);


#endif



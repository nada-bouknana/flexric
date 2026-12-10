/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */


#ifndef SRS_DECRYPTION_GENERIC
#define SRS_DECRYPTION_GENERIC

#include "srs_dec_plain.h"

/////////////////////////////////////////////////////////////////////
// 9 Information Elements that are interpreted by the SM according
// to ORAN-WG3.E2SM-v01.00.00 Technical Specification
/////////////////////////////////////////////////////////////////////


#define srs_dec_event_trigger(T,U,V) _Generic ((T), \
                           srs_enc_plain_t*: srs_dec_event_trigger_plain, \
                           default: srs_dec_event_trigger_plain) (U,V)

#define srs_dec_ind_hdr(T,U,V) _Generic ((T), \
                           srs_enc_plain_t*: srs_dec_ind_hdr_plain , \
                           default:  srs_dec_ind_hdr_plain) (U,V)

#define srs_dec_ind_msg(T,U,V) _Generic ((T), \
                           srs_enc_plain_t*: srs_dec_ind_msg_plain , \
                           default:  srs_dec_ind_msg_plain) (U,V)

#define srs_dec_func_def(T,U,V) _Generic ((T), \
                           srs_enc_plain_t*: srs_dec_func_def_plain, \
                           default:  srs_dec_func_def_plain) (U,V)

#endif


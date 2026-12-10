/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */


#ifndef SRS_ENCRYPTION_GENERIC
#define SRS_ENCRYPTION_GENERIC

#include "srs_enc_plain.h"

/////////////////////////////////////////////////////////////////////
// 9 Information Elements that are interpreted by the SM according
// to ORAN-WG3.E2SM-v01.00.00 Technical Specification
/////////////////////////////////////////////////////////////////////


#define srs_enc_event_trigger(T,U) _Generic ((T), \
                           srs_enc_plain_t*: srs_enc_event_trigger_plain, \
                           default: srs_enc_event_trigger_plain) (U)

#define srs_enc_ind_hdr(T,U) _Generic ((T), \
                           srs_enc_plain_t*: srs_enc_ind_hdr_plain , \
                           default:  srs_enc_ind_hdr_plain) (U)

#define srs_enc_ind_msg(T,U) _Generic ((T), \
                           srs_enc_plain_t*: srs_enc_ind_msg_plain , \
                           default:  srs_enc_ind_msg_plain) (U)

#define srs_enc_func_def(T,U) _Generic ((T), \
                           srs_enc_plain_t*: srs_enc_func_def_plain, \
                           default:  srs_enc_func_def_plain) (U)

#endif


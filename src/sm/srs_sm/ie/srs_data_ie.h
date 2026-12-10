/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#ifndef SRS_DATA_INFORMATION_ELEMENTS_H
#define SRS_DATA_INFORMATION_ELEMENTS_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  Information Elements (IE) , RIC Event Trigger Definition, RIC Action Definition, RIC Indication Header, RIC Indication Message, RIC Call Process ID, RIC Control Header, RIC Control Message, RIC Control Outcome and RAN Function Definition defined by ORAN-WG3.E2SM-v01.00.00 at Section 5
 */


#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../../../util/byte_array.h"

//////////////////////////////////////
// RIC Event Trigger Definition
/////////////////////////////////////

// the event trigger condition is the reception of the FAPI SRS.indication message by the L2 in the E2 node
typedef struct {
  uint16_t ev_trigger_cond_id;
} srs_event_trigger_t;

void free_srs_event_trigger(srs_event_trigger_t* src);

srs_event_trigger_t cp_srs_event_trigger(srs_event_trigger_t const* src);

bool eq_srs_event_trigger(srs_event_trigger_t const* m0, srs_event_trigger_t const* m1);


//////////////////////////////////////
// RIC Indication Header
/////////////////////////////////////


typedef struct{
  uint16_t ev_trigger_cond_id;  // should match event trigger id
} srs_ind_hdr_t;

void free_srs_ind_hdr(srs_ind_hdr_t* src);

srs_ind_hdr_t cp_srs_ind_hdr(srs_ind_hdr_t const* src);

bool eq_srs_ind_hdr(srs_ind_hdr_t const* m0, srs_ind_hdr_t const* m1);

//////////////////////////////////////
// RIC Indication Message
/////////////////////////////////////

typedef struct
{
  uint32_t ue_id;
  byte_array_t srs_indication_ba;
} srs_indication_stats_impl_t;

srs_indication_stats_impl_t cp_srs_indication_stats_impl(srs_indication_stats_impl_t const* src);

typedef struct {
  srs_indication_stats_impl_t indication_stats;
  int64_t tstamp;
} srs_ind_msg_t;

void free_srs_ind_msg(srs_ind_msg_t* src);

srs_ind_msg_t cp_srs_ind_msg(srs_ind_msg_t const* src);

bool eq_srs_ind_msg(srs_ind_msg_t const* m0, srs_ind_msg_t const* m1);




//////////////////////////////////////
// RAN Function Definition
/////////////////////////////////////

typedef struct {
  size_t len;
  uint8_t* buf;
} srs_func_def_t;

void free_srs_func_def(srs_func_def_t* src);

srs_func_def_t cp_srs_func_def(srs_func_def_t const* src);

bool eq_srs_func_def(srs_func_def_t const* m0, srs_func_def_t const* m1);


/////////////////////////////////////////////////
//////////////////////////////////////////////////
/////////////////////////////////////////////////


/*
 * O-RAN defined Procedures: RIC Subscription, RIC Indication, E2 Setup and RIC Service Update
 * */


///////////////
/// RIC Subscription
///////////////

typedef struct{
  srs_event_trigger_t et;
} srs_sub_data_t;

srs_sub_data_t cp_srs_sub_data(srs_sub_data_t const* src);

void free_srs_sub_data(srs_sub_data_t* sub);

///////////////
// RIC Indication
///////////////

typedef struct{
  srs_ind_hdr_t hdr;
  srs_ind_msg_t msg;
} srs_ind_data_t;

srs_ind_data_t cp_srs_ind_data( srs_ind_data_t const* src);

void free_srs_ind_data(srs_ind_data_t* ind);


///////////////
// E2 Setup
///////////////

typedef struct{
  srs_func_def_t func_def;
} srs_e2_setup_data_t;

///////////////
// RIC Service Update
///////////////

typedef struct{
  srs_func_def_t func_def;
} srs_ric_service_update_t;

#ifdef __cplusplus
}
#endif




#endif


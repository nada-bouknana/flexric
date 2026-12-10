/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "srs_data_ie.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "../../../util/alg_ds/alg/eq_float.h"
#include "util/byte_array.h"

#include <stdio.h>
//////////////////////////////////////
// RIC Event Trigger Definition
/////////////////////////////////////

void free_srs_event_trigger(srs_event_trigger_t* src)
{
  assert(src != NULL);
  (void)src;
}

srs_event_trigger_t cp_srs_event_trigger( srs_event_trigger_t const* src)
{
  assert(src != NULL);

  srs_event_trigger_t et = {0};

  et.ev_trigger_cond_id = src->ev_trigger_cond_id;

  return et;
}

bool eq_srs_event_trigger(srs_event_trigger_t const* m0, srs_event_trigger_t const* m1)
{
  assert(m0 != NULL);
  assert(m1 != NULL);

  if(m0->ev_trigger_cond_id != m1->ev_trigger_cond_id)
    return false;

  return true;
}



//////////////////////////////////////
// RIC Indication Header
/////////////////////////////////////


void free_srs_ind_hdr(srs_ind_hdr_t* src)
{
  assert(src != NULL);
  (void)src;
}

srs_ind_hdr_t cp_srs_ind_hdr(srs_ind_hdr_t const* src)
{
  assert(src != NULL);
  srs_ind_hdr_t dst = {0};
  dst.ev_trigger_cond_id = src->ev_trigger_cond_id;
  return dst;
}

bool eq_srs_ind_hdr(srs_ind_hdr_t const* m0, srs_ind_hdr_t const* m1)
{
  assert(m0 != 0);
  assert(m1 != 0);

  if(m0->ev_trigger_cond_id != m1->ev_trigger_cond_id)
    return false;
  return true;
}


//////////////////////////////////////
// RIC Indication Message
/////////////////////////////////////


void free_srs_ind_msg(srs_ind_msg_t* src)
{
  assert(src != NULL);

  free_byte_array(src->indication_stats.srs_indication_ba);
}

srs_ind_msg_t cp_srs_ind_msg(srs_ind_msg_t const* src)
{
    assert(src != NULL);

    srs_ind_msg_t dst = {0};

    dst.indication_stats.ue_id = src->indication_stats.ue_id;
    dst.indication_stats.srs_indication_ba = copy_byte_array(src->indication_stats.srs_indication_ba);

    dst.tstamp = src->tstamp;

    return dst;
}

bool eq_srs_ind_msg(srs_ind_msg_t const* m0, srs_ind_msg_t const* m1)
{
  assert(m0 != NULL);
  assert(m1 != NULL);

  if(m0->tstamp != m1->tstamp)
    return false;
  if(
    m0->indication_stats.ue_id != m1->indication_stats.ue_id ||
    eq_byte_array(&m0->indication_stats.srs_indication_ba, &m1->indication_stats.srs_indication_ba) == false
    )
      return false;
  return true;
}



//////////////////////////////////////
// RAN Function Definition
/////////////////////////////////////

void free_srs_func_def(srs_func_def_t* src)
{
  assert(src != NULL);
  free(src->buf);
}

srs_func_def_t cp_srs_func_def(srs_func_def_t const* src)
{
  assert(src != NULL);

  srs_func_def_t dst = {.len = src->len};
  if(src->len > 0){
    dst.buf = calloc(dst.len, sizeof(uint8_t));
    assert(dst.buf != NULL && "memory exhausted");
    memcpy(dst.buf, src->buf, dst.len);
  }

  return dst;
}

bool eq_srs_func_def(srs_func_def_t const* m0, srs_func_def_t const* m1)
{
  if(m0 == m1)
    return true;

  if(m0 == NULL || m1 == NULL)
    return false;

  if(m0->len != m1->len)
    return false;

  int rc = memcmp(m0, m1, m0->len);
  return rc == 0;
}

///////////////
/// RIC Subscription
///////////////

srs_sub_data_t cp_srs_sub_data( srs_sub_data_t const* src)
{
  assert(src != NULL);

  srs_sub_data_t dst = {0};
  dst.et = cp_srs_event_trigger(&src->et);

  return dst;
}

void free_srs_sub_data(srs_sub_data_t* sub)
{
  assert(sub != NULL);
  free_srs_event_trigger(&sub->et);
}

///////////////
// RIC Indication
///////////////

srs_ind_data_t cp_srs_ind_data( srs_ind_data_t const* src)
{
  assert(src != NULL);
  srs_ind_data_t dst = {0};
  dst.hdr = cp_srs_ind_hdr(&src->hdr);
  dst.msg = cp_srs_ind_msg(&src->msg);

  return dst;
}

void free_srs_ind_data(srs_ind_data_t* ind)
{
  assert(ind != NULL);
  free_srs_ind_hdr(&ind->hdr);
  free_srs_ind_msg(&ind->msg);
}



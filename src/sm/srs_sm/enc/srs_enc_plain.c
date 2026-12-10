/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */


#include "srs_enc_plain.h"

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>


byte_array_t srs_enc_event_trigger_plain(srs_event_trigger_t const* event_trigger)
{
  assert(event_trigger != NULL);
  byte_array_t  ba = {0};
  ba.len = sizeof(event_trigger->ev_trigger_cond_id);
  ba.buf = malloc(ba.len);
  assert(ba.buf != NULL && "Memory exhausted");

  memcpy(ba.buf, &event_trigger->ev_trigger_cond_id, ba.len);

  return ba;
}

byte_array_t srs_enc_ind_hdr_plain(srs_ind_hdr_t const* ind_hdr)
{
  assert(ind_hdr != NULL);

  byte_array_t ba = {0};

  ba.len = sizeof(srs_ind_hdr_t);
  ba.buf = calloc(ba.len,  sizeof(uint8_t));
  assert(ba.buf != NULL && "memory exhausted");
  memcpy(ba.buf, ind_hdr, ba.len);

  return ba;
}

byte_array_t srs_enc_ind_msg_plain(srs_ind_msg_t const* ind_msg)
{
    assert(ind_msg != NULL);

    const srs_indication_stats_impl_t* srs_stats = &ind_msg->indication_stats;

    assert(srs_stats->srs_indication_ba.len == 0 ||
           srs_stats->srs_indication_ba.buf != NULL);

    // Compute the total size of the serialized buffer
    size_t len = sizeof(srs_stats->ue_id);
    len += sizeof(srs_stats->srs_indication_ba.len);
    len += srs_stats->srs_indication_ba.len;
    len += sizeof(ind_msg->tstamp);

    byte_array_t ba = {0};
    ba.buf = calloc(1, len);
    assert(ba.buf != NULL);

    uint8_t* ptr = ba.buf;

    // UE ID
    memcpy(ptr, &srs_stats->ue_id, sizeof(srs_stats->ue_id));
    ptr += sizeof(srs_stats->ue_id);

    // SRS indication byte array length
    memcpy(ptr, &srs_stats->srs_indication_ba.len,
           sizeof(srs_stats->srs_indication_ba.len));
    ptr += sizeof(srs_stats->srs_indication_ba.len);

    // SRS indication byte array
    if(srs_stats->srs_indication_ba.len > 0) {
        memcpy(ptr, srs_stats->srs_indication_ba.buf,
               srs_stats->srs_indication_ba.len);
        ptr += srs_stats->srs_indication_ba.len;
    }

    // Timestamp
    memcpy(ptr, &ind_msg->tstamp, sizeof(ind_msg->tstamp));
    ptr += sizeof(ind_msg->tstamp);

    assert(ptr == ba.buf + len && "Data layout mismatch");

    ba.len = len;
    return ba;
}

byte_array_t srs_enc_func_def_plain(srs_func_def_t const* func)
{
  assert(0!=0 && "Not implemented");

  assert(func != NULL);
  byte_array_t  ba = {0};
  return ba;
}


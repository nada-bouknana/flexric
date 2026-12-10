/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */


#include "srs_dec_plain.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

srs_event_trigger_t srs_dec_event_trigger_plain(size_t len, uint8_t const ev_tr[len])
{
  srs_event_trigger_t ev = {0};
  memcpy(&ev.ev_trigger_cond_id, ev_tr, sizeof(ev.ev_trigger_cond_id));
  return ev;
}

srs_ind_hdr_t srs_dec_ind_hdr_plain(size_t len, uint8_t const ind_hdr[len])
{
  assert(len == sizeof(srs_ind_hdr_t));
  srs_ind_hdr_t ret;
  memcpy(&ret, ind_hdr, len);
  return ret;
}

srs_ind_msg_t srs_dec_ind_msg_plain(size_t len, uint8_t const ind_msg[len])
{
    assert(ind_msg != NULL);

    srs_ind_msg_t ret = {0};

    srs_indication_stats_impl_t* ret_stats = &ret.indication_stats;

    const uint8_t* ptr = ind_msg;
    size_t remaining = len;

    // UE ID
    assert(remaining >= sizeof(ret_stats->ue_id));
    memcpy(&ret_stats->ue_id, ptr, sizeof(ret_stats->ue_id));
    ptr += sizeof(ret_stats->ue_id);
    remaining -= sizeof(ret_stats->ue_id);

    // SRS indication byte array length
    assert(remaining >= sizeof(ret_stats->srs_indication_ba.len));
    memcpy(&ret_stats->srs_indication_ba.len, ptr,
           sizeof(ret_stats->srs_indication_ba.len));
    ptr += sizeof(ret_stats->srs_indication_ba.len);
    remaining -= sizeof(ret_stats->srs_indication_ba.len);

    // SRS indication byte array
    assert(remaining >= ret_stats->srs_indication_ba.len);

    if(ret_stats->srs_indication_ba.len > 0) {
        ret_stats->srs_indication_ba.buf = malloc(ret_stats->srs_indication_ba.len);
        assert(ret_stats->srs_indication_ba.buf != NULL);

        memcpy(ret_stats->srs_indication_ba.buf, ptr, ret_stats->srs_indication_ba.len);

        ptr += ret_stats->srs_indication_ba.len;
        remaining -= ret_stats->srs_indication_ba.len;
    }

    // Timestamp
    assert(remaining >= sizeof(ret.tstamp));
    memcpy(&ret.tstamp, ptr, sizeof(ret.tstamp));
    ptr += sizeof(ret.tstamp);
    remaining -= sizeof(ret.tstamp);

    assert(remaining == 0 && "Data layout mismatch");

    return ret;
}

srs_func_def_t srs_dec_func_def_plain(size_t len, uint8_t const func_def[len])
{
  assert(0!=0 && "Not implemented");
  assert(func_def != NULL);
}



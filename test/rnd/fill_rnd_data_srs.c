/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "fill_rnd_data_srs.h"
#include "../../src/util/time_now_us.h"
#include "sm/srs_sm/ie/srs_data_ie.h"

#include <assert.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

srs_event_trigger_t fill_rnd_srs_event_trigger(void)
{
  srs_event_trigger_t et = {0};
  et.ev_trigger_cond_id = rand()%100;
  return et;
}

srs_sub_data_t fill_rnd_srs_subscription(void)
{
  srs_sub_data_t dst = {0};
  dst.et = fill_rnd_srs_event_trigger();

  return dst;
}

srs_ind_hdr_t fill_rnd_srs_ind_hdr(void)
{
    srs_ind_hdr_t hdr = {0};
    hdr.ev_trigger_cond_id = rand() % 100;
    return hdr;
}

srs_ind_msg_t fill_rnd_srs_ind_msg(void)
{
    srs_ind_msg_t msg = {0};

    msg.tstamp = time_now_us();
    msg.indication_stats.ue_id = rand() % 100;


    // random SRS indication byte array
    byte_array_t* ba = &msg.indication_stats.srs_indication_ba;

    ba->len = 1 + (rand() % 64);
    ba->buf = malloc(ba->len);
    assert(ba->buf != NULL && "Memory exhausted");

    for(size_t i = 0; i < ba->len; ++i) {
        ba->buf[i] = rand() % 256;
    }

   // printf("Random UE_ID in fill_rnd_srs_ind_msg: %u\n", msg.indication_stats.ue_id);
    return msg;
}

srs_ind_data_t fill_rnd_srs_ind_data(void)
{
    srs_ind_data_t ind = {0};

    ind.hdr = fill_rnd_srs_ind_hdr();
    ind.msg = fill_rnd_srs_ind_msg();

    return ind;
}

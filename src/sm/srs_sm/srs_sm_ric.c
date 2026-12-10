/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "srs_sm_ric.h"
#include "srs_sm_id.h"

#include <assert.h>
#include <stdlib.h>

#include "enc/srs_enc_generic.h"
#include "dec/srs_dec_generic.h"

typedef struct{
  sm_ric_t base;

#ifdef PLAIN
  srs_enc_plain_t enc;
#else
  static_assert(false, "No encryption type selected");
#endif
} sm_srs_ric_t;


static
sm_subs_data_t on_subscription_srs_sm_ric(sm_ric_t const* sm_ric, void* cmd)
{
  assert(sm_ric != NULL);
  assert(cmd != NULL);


  srs_sub_data_t const* src = cmd;
  sm_srs_ric_t* sm = (sm_srs_ric_t*)sm_ric;
  sm_subs_data_t dst = {0};

  // Event trigger
  const byte_array_t ba = srs_enc_event_trigger(&sm->enc, &src->et);


  // Event trigger IE
  dst.event_trigger = ba.buf;
  dst.len_et = ba.len;

  // Action Definition IE
  // Not needed for now
  dst.action_def = NULL;
  dst.len_ad = 0;

  return dst;
}

static
sm_ag_if_rd_ind_t on_indication_srs_sm_ric(sm_ric_t const* sm_ric, sm_ind_data_t const* data)
{
  assert(sm_ric != NULL);
  assert(data != NULL);
  sm_srs_ric_t* sm = (sm_srs_ric_t*)sm_ric;

  sm_ag_if_rd_ind_t rd_if = {.type =  SRS_STATS_V0};

  // Header
  rd_if.srs.hdr = srs_dec_ind_hdr(&sm->enc, data->len_hdr, data->ind_hdr);

  // Message
  rd_if.srs.msg = srs_dec_ind_msg(&sm->enc, data->len_msg, data->ind_msg);

  return rd_if;
}

static
sm_ag_if_rd_e2setup_t ric_on_e2_setup_srs_sm_ric(sm_ric_t const* sm_ric, sm_e2_setup_data_t const* setup)
{
  assert(sm_ric != NULL);
  assert(setup != NULL);

  sm_ag_if_rd_e2setup_t dst = {.type = SRS_AGENT_IF_E2_SETUP_ANS_V0 };

  dst.srs.func_def.len = setup->len_rfd;
  if(dst.srs.func_def.len > 0){
    dst.srs.func_def.buf = calloc(dst.srs.func_def.len, sizeof(uint8_t));
    assert(dst.srs.func_def.buf != NULL && "Memory exhausted");
    memcpy(dst.srs.func_def.buf, setup->ran_fun_def, setup->len_rfd);
  }

  return dst;
}


static
sm_ag_if_rd_rsu_t on_ric_service_update_srs_sm_ric(sm_ric_t const* sm_ric, sm_ric_service_update_data_t const* rsu)
{
  assert(sm_ric != NULL);
  assert(  rsu != NULL);
  //  sm_srs_ric_t* sm = (sm_srs_ric_t*)sm_ric;

  assert(0!=0 && "Not implemented");
  sm_ag_if_rd_rsu_t dst = {0};
  return dst;
}

static
void free_srs_sm_ric(sm_ric_t* sm_ric)
{
  assert(sm_ric != NULL);
  sm_srs_ric_t* sm = (sm_srs_ric_t*)sm_ric;
  free(sm);
}


//
// Allocation SM functions. The memory malloc by the SM is also freed by it.
//

static
void free_subs_data_srs_sm_ric(void* msg)
{
  assert(msg != NULL);
  assert(0!=0 && "Not implemented");
}

static
void free_ind_data_srs_sm_ric(void* msg)
{
  assert(msg != NULL);

  sm_ag_if_rd_ind_t* rd_ind  = (sm_ag_if_rd_ind_t*)msg;
  assert(rd_ind->type == SRS_STATS_V0);

  srs_ind_data_t* ind = &rd_ind->srs;

  free_srs_ind_hdr(&ind->hdr);
  free_srs_ind_msg(&ind->msg);
}


static
void free_e2_setup_srs_sm_ric(void* msg)
{
  assert(msg != NULL);
  assert(0!=0 && "Not implemented");
}

static
void free_ric_service_update_srs_sm_ric(void* msg)
{
  assert(msg != NULL);
  assert(0!=0 && "Not implemented");
}


sm_ric_t* make_srs_sm_ric(void /* sm_io_ric_t io */)
{
  sm_srs_ric_t* sm = calloc(1, sizeof(sm_srs_ric_t));
  assert(sm != NULL && "Memory exhausted");

  *((uint16_t*)&sm->base.ran_func_id) = SM_SRS_ID;

  sm->base.free_sm = free_srs_sm_ric;

  // Memory (De)Allocation
  sm->base.alloc.free_subs_data_msg = free_subs_data_srs_sm_ric;
  sm->base.alloc.free_ind_data = free_ind_data_srs_sm_ric;
  sm->base.alloc.free_e2_setup = free_e2_setup_srs_sm_ric;
  sm->base.alloc.free_ric_service_update = free_ric_service_update_srs_sm_ric;


  // O-RAN E2SM Procedures
  sm->base.proc.on_subscription = on_subscription_srs_sm_ric;
  sm->base.proc.on_indication = on_indication_srs_sm_ric;

  sm->base.proc.on_e2_setup = ric_on_e2_setup_srs_sm_ric;
  sm->base.proc.on_ric_service_update = on_ric_service_update_srs_sm_ric;
  sm->base.handle = NULL;

  assert(strlen(SM_SRS_STR) < sizeof(sm->base.ran_func_name));
  memcpy(sm->base.ran_func_name, SM_SRS_STR, strlen(SM_SRS_STR));

  return &sm->base;
}


uint16_t id_sm_srs_ric(sm_ric_t const* sm_ric)
{
  assert(sm_ric != NULL);
  sm_srs_ric_t* sm = (sm_srs_ric_t*)sm_ric;
  return sm->base.ran_func_id;
}


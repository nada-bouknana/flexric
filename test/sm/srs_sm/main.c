/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#include "../../rnd/fill_rnd_data_srs.h"
#include "../../../src/sm/srs_sm/srs_sm_agent.h"
#include "../../../src/sm/srs_sm/srs_sm_ric.h"
#include "../../../src/util/alg_ds/alg/defer.h"
#include "sm/srs_sm/ie/srs_data_ie.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

static
srs_sub_data_t cp_srs_sub;

/////
// AGENT
////


static
void free_aperiodic_subscription(uint32_t ric_req_id)
{
  (void)ric_req_id;
}

static
sm_ag_if_ans_t write_subs_srs(void const* data)
{
  assert(data != NULL);

  wr_srs_sub_data_t const* wr_srs = (wr_srs_sub_data_t const*)data;

  cp_srs_sub = cp_srs_sub_data(&wr_srs->srs);

  sm_ag_if_ans_t ans = {.type = SUBS_OUTCOME_SM_AG_IF_ANS_V0 };
  ans.subs_out.type = APERIODIC_SUBSCRIPTION_FLRC;
  ans.subs_out.aper.free_aper_subs = free_aperiodic_subscription;

  return ans;
}
/////////////////////////////
// Check Functions
// //////////////////////////

static
void check_eq_ran_function(sm_agent_t const* ag, sm_ric_t const* ric)
{
  assert(ag != NULL);
  assert(ric != NULL);
  assert(ag->info.id() == ric->ran_func_id);
}

// RIC -> E2
static
void check_subscription(sm_agent_t* ag, sm_ric_t* ric)
{
  assert(ag != NULL);
  assert(ric != NULL);

  srs_sub_data_t srs = fill_rnd_srs_subscription();
  defer({ free_srs_sub_data(&srs); });

  sm_subs_data_t data = ric->proc.on_subscription(ric, &srs);
  defer({ free_sm_subs_data(&data); });

  sm_ag_if_ans_subs_t const subs = ag->proc.on_subscription(ag, &data);
  assert(subs.type == APERIODIC_SUBSCRIPTION_FLRC);
  assert(subs.aper.free_aper_subs != NULL);

  defer({  free_srs_sub_data(&cp_srs_sub); });
  // Not yet implemented but smth like this?
  //assert(eq_srs_sub_data(&srs, &cp_srs_sub) == true);
  assert(srs.et.ev_trigger_cond_id == cp_srs_sub.et.ev_trigger_cond_id);
}

// E2 -> RIC
static
void check_indication(sm_agent_t* ag, sm_ric_t* ric)
{
  assert(ag != NULL);
  assert(ric != NULL);

  srs_ind_data_t* d = calloc(1, sizeof(srs_ind_data_t));
  assert(d != NULL && "Memory exhausted");
  *d = fill_rnd_srs_ind_data();

  srs_ind_data_t cp_ind = {0};
//  cp_ind = cp_srs_ind_data(d);
  cp_ind.hdr = cp_srs_ind_hdr(&d->hdr);
  cp_ind.msg = cp_srs_ind_msg(&d->msg);

  defer({ free_srs_ind_data(&cp_ind); });
  exp_ind_data_t exp = ag->proc.on_indication(ag, d);
  assert(exp.has_value == true);
  defer({ free_exp_ind_data(&exp); });

  sm_ag_if_rd_ind_t msg = ric->proc.on_indication(ric, &exp.data);
  assert(msg.type == SRS_STATS_V0);
  defer({ free_srs_ind_data(&msg.srs); });

  srs_ind_data_t* data = &msg.srs;

  assert(eq_srs_ind_hdr(&data->hdr, &cp_ind.hdr) == true);
  assert(eq_srs_ind_msg(&data->msg, &cp_ind.msg) == true);
}


int main()
{
  srand(1);
  sm_io_ag_ran_t io_ag = {0};
  // Write
  io_ag.write_subs_tbl[SRS_SUBS_V0] = write_subs_srs;

  sm_agent_t* sm_ag = make_srs_sm_agent(io_ag);
  sm_ric_t* sm_ric = make_srs_sm_ric();

  printf("Running SRS SM test... \n");
  for(int i =0 ; i < 1024; ++i){
  check_eq_ran_function(sm_ag, sm_ric);
  check_subscription(sm_ag, sm_ric);
  check_indication(sm_ag, sm_ric);
  }
  sm_ag->free_sm(sm_ag);
  sm_ric->free_sm(sm_ric);

  printf("Success\n");
  return EXIT_SUCCESS;
}


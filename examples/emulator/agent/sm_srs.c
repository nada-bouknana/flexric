#include "sm_srs.h"
#include "../../xApp/c/srs/srs_fapi/nfapi_srs_data.h"
#include "../../../test/rnd/fill_rnd_data_srs.h"
#include "../../../src/util/alg_ds/ds/seq_container/seq_arr.h"
#include "../../../src/util/alg_ds/alg/alg.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void init_srs_sm(void)
{
  // No data allocateds
}

void free_srs_sm(void)
{
  // No data allocated
}

void read_srs_setup_sm(void* data)
{
  assert(data != NULL);
  assert(0 !=0 && "Not supported");
}

static bool eq_int(const void* value, const void* it) {
  const uint32_t ric_req_id = *(const uint32_t *)value;
  const uint32_t arr_id = *(const uint32_t *)it;
  return ric_req_id == arr_id;
}

static pthread_mutex_t srs_mutex = PTHREAD_MUTEX_INITIALIZER;

static
seq_arr_t ric_req_id_list = {0};


static
void free_aperiodic_subscription(uint32_t ric_req_id)
{
  assert(ric_req_id_list.data != NULL);
  pthread_mutex_lock(&srs_mutex);
  void* arr_front = seq_arr_front(&ric_req_id_list);
  void* arr_end = seq_arr_end(&ric_req_id_list);
  void* it = find_if(&ric_req_id_list, arr_front, arr_end, (void *)&ric_req_id, eq_int);
  if(it != arr_end){
    void* next_it = seq_arr_next(&ric_req_id_list, it);
    seq_arr_erase(&ric_req_id_list, it, next_it);
  }
  pthread_mutex_unlock(&srs_mutex);
}

static
void* emulate_ric_ind(void* ptr){

 (void)ptr;
 for(size_t i = 0; i < 10; i++){
   usleep(rand()%5000);
   const size_t sz_ric_req_id = seq_arr_size(&ric_req_id_list);
   for(size_t j=0; j < sz_ric_req_id; j++){
     srs_ind_data_t* data = calloc(1,sizeof(srs_ind_data_t));
     assert(data != NULL && "Memory exhausted");
     data->hdr = fill_rnd_srs_ind_hdr();
     data->msg = fill_rnd_srs_ind_msg();

     pthread_mutex_lock(&srs_mutex);
     void* id_it = seq_arr_at(&ric_req_id_list, j);
     uint32_t ric_id = *(uint32_t *)id_it;
     async_event_agent_api(ric_id, data);
     printf("Event for RIC Req ID %u generated\n", ric_id);
     pthread_mutex_unlock(&srs_mutex);
   }
 }

 return NULL;
}

static
pthread_t t_srs_subs_ctrl;

sm_ag_if_ans_t write_subs_srs_sm(void const* src)
{
  assert(src != NULL);

  wr_srs_sub_data_t* wr_srs = (wr_srs_sub_data_t*)src;

  seq_arr_init(&ric_req_id_list, sizeof(uint32_t));

  pthread_mutex_lock(&srs_mutex);
  seq_arr_push_back(&ric_req_id_list, &wr_srs->ric_req_id, sizeof(uint32_t));
  pthread_mutex_unlock(&srs_mutex);
  int srs = pthread_create(&t_srs_subs_ctrl, NULL, emulate_ric_ind, NULL);
  assert(srs == 0);

  sm_ag_if_ans_t ans = {.type = SUBS_OUTCOME_SM_AG_IF_ANS_V0};
  ans.subs_out.type = APERIODIC_SUBSCRIPTION_FLRC;
  ans.subs_out.aper.free_aper_subs = free_aperiodic_subscription;


  return ans;
}

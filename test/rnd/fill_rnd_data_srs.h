/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#ifndef FILL_RND_DATA_SRS_H
#define FILL_RND_DATA_SRS_H

#include <stdint.h>
#include "../../src/sm/srs_sm/ie/srs_data_ie.h"

  srs_event_trigger_t fill_rnd_srs_event_trigger(void);

  srs_sub_data_t fill_rnd_srs_subscription(void);

  srs_ind_hdr_t fill_rnd_srs_ind_hdr(void);

  srs_ind_msg_t fill_rnd_srs_ind_msg(void);

  srs_ind_data_t fill_rnd_srs_ind_data(void);

#endif


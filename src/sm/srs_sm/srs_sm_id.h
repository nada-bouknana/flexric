/*
 * SPDX-License-Identifier: LicenseRef-CSSL-1.0
 */

#ifndef SRS_SERVICE_MODEL_ID_H
#define SRS_SERVICE_MODEL_ID_H

/*
 * Service Model ID needed for the agent as well as for the ric to ensure that they match.
 */

#include <stdint.h>

static
const uint16_t SM_SRS_ID = 141;

__attribute__((unused)) static
const char* SM_SRS_STR = "E2SM-SRS";

static
const uint16_t SM_SRS_REV = 1;

__attribute__((unused)) static
const char SM_SRS_SHORT_NAME[] = "E2SM-SRS";

//iso(0) identified-organization(0)
//dod(0) internet(0) private(0)
//enterprise(0) 53148 e2(0)
// version1 (1) e2sm(141) e2sm-RC-
// IEs (0)

__attribute__((unused)) static
const char SM_SRS_OID[] = "0.0.0.0.0.0.0.0.1.141.0";

__attribute__((unused)) static
const char SM_SRS_DESCRIPTION[] = "Custom SRS Service Model";

#endif


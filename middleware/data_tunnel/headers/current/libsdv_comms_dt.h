//
// Copyright (C) 2026 The Android Open Source Project
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//

#pragma once

#if defined(__GNUC__) || defined(__clang__)
#define SDV_DEPRECATED(msg) __attribute__((deprecated(msg)))
#else
#define SDV_DEPRECATED(msg)
#endif

#include "libsdv_comms_dt_history.h"
#include "libsdv_comms_dt_instant_reader.h"
#include "libsdv_comms_dt_publication.h"
#include "libsdv_comms_dt_subscription.h"

#include <sdv/callback.h>
#include <sdv/ctx.h>
#include <sdv/service_identity.h>
#include <sdv/status.h>
#include <sdv/unit_registration.h>

#include <stdint.h>
#include <sys/cdefs.h>

__BEGIN_DECLS
/**
 * Non blocking.
 * Thread safe.
 *
 * Get PublicationMetadata from Publisher
 *
 * Parameters:
 *    [IN] publication_handle: Publication handle
 *    [OUT] publisher_metadata: Provides the value of ASDV_PublisherUnitMetadata set for this
 *          publisher
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_GetPublisherUnitMetadata(
        const ASDV_PublicationHandle* _Nonnull publication_handle,
        ASDV_PublisherUnitMetadata* _Nonnull publisher_metadata);

/**
 * Non blocking.
 * Thread safe.
 *
 * Get PublicationMetadata from Subscriber
 *
 * Parameters:
 *    [IN] subscription_handle: Subscription handle
 *    [OUT] publisher_metadata: Provides the value of ASDV_PublisherUnitMetadata set for this
 *          publisher
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_GetPublisherUnitMetadataFromSubscriber(
        const ASDV_SubscriptionHandle* _Nonnull subscription_handle,
        ASDV_PublisherUnitMetadata* _Nonnull publisher_metadata);

/**
 * Non blocking.
 * Thread safe.
 *
 * Get PublicationMetadata from History
 *
 * Parameters:
 *    [IN] history_handle: History handle
 *    [OUT] publisher_metadata: Provides the value of ASDV_PublisherUnitMetadata set for this
 *          publisher
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_GetPublisherUnitMetadataFromHistory(
        const ASDV_HistoryHandle* _Nonnull history_handle,
        ASDV_PublisherUnitMetadata* _Nonnull publisher_metadata);

__END_DECLS

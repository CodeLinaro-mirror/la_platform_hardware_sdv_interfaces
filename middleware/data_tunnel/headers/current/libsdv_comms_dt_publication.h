//
// Copyright (C) 2026 The Android Open Project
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

#include <sdv/ctx.h>
#include <sdv/status.h>
#include <sdv/unit_registration.h>

#include <stdint.h>
#include <sys/cdefs.h>

#if !defined(__INTRODUCED_IN)
#define __INTRODUCED_IN(__api_level) /* nothing */
#endif

__BEGIN_DECLS

typedef struct ASDV_PublicationHandle ASDV_PublicationHandle;
typedef struct ASDV_SubscriptionHandle ASDV_SubscriptionHandle;
typedef struct ASDV_HistoryHandle ASDV_HistoryHandle;

typedef struct {
    void (*_Nonnull cb)(void* _Nullable cb_context,
                        ASDV_PublicationHandle* _Nonnull publication_handle, sdv_status_t status);
    void (*_Nonnull cb_context_destroy)(void* _Nullable cb_context);
    void* _Nullable cb_context;
} ASDV_Publication_CreateCallback;
typedef ASDV_Publication_CreateCallback ASDV_CallbackVTable_PublicationCreate;

/**
 * Remote blocking. This function accepts a OnceCallbackVTable that will be invoked when the
 * operation completes.
 * Thread safe.
 *
 * Creates a publication/unit with the specified unit registration arguments.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_reg_args: Unit registration arguments for the registration
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or a
 *         pointer to the a created ASDV_PublicationHandle
 *
 * #Safety
 * - `context` must be a valid pointer to the ASDV_Context instance.
 * - `unit_reg_args` must be a valid pointer to an ASDV_UnitRegistrationArgs instance.
 * - `callback_vtable` must be a valid value to valid vtable as required by OnceCallbackVTable.
 * - This function takes ownership of the provided `unit_reg_args`. That pointer must NOT be used
 *   after this call.
 * - This function provides ownership of ASDV_PublicationHandle through the callback. The caller
 *   is responsible for ensuring that the backing memory is appropriately cleared using the function
 *   ASDV_DestroyPublication.
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and a pointer to an ASDV_PublicationHandle on success, or an sdv_status_t code
 *    representing an error.
 */
void ASDV_CreatePublication(const ASDV_Context* _Nonnull context,
                            ASDV_UnitRegistrationArgs* _Nonnull unit_reg_args,
                            const ASDV_Publication_CreateCallback callbacks) __INTRODUCED_IN(34);

/**
 * Non blocking.
 * Thread safe.
 *
 * Writes messages to the publication's buffer.
 *
 * Parameters:
 *    [IN] publication_handle: Publication handle
 *    [IN] messages: Pointer to the buffer from which the data will be copied
 *    [IN] buffer_size: Size of buffer in bytes
 *    [OUT] written: Stores the number of messages that been written to the publication
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_WriteMessages(ASDV_PublicationHandle* _Nonnull publication_handle,
                                const void* _Nonnull messages, const uint32_t buffer_size,
                                /*out*/ uint32_t* _Nonnull written) __INTRODUCED_IN(34);

/**
 * Remote blocking.
 * Thread safe.
 *
 * Permanently deletes the publication and releases all associated resources.
 * After calling this function, the publication will not be reclaimed via
 * ClaimPublication().
 *
 * Parameters:
 *    [IN] publication_handle: Publication handle
 *
 * #Safety
 * - `publication_handle` must be a valid pointer to the ASDV_PublicationHandle instance created by
 *   calling ASDV_CreatePublication.
 * - This function takes ownership of the provided `publication_handle`. That pointer must NOT be
 *   used after this call.
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is returned.
 */
sdv_status_t ASDV_DestroyPublication(ASDV_PublicationHandle* _Nonnull publication_handle) __INTRODUCED_IN(34);

__END_DECLS

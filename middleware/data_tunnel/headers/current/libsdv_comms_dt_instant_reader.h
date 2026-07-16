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

#include <sdv/ctx.h>
#include <sdv/service_identity.h>
#include <sdv/status.h>
#include <sdv/unit_type.h>

#include <stdint.h>
#include <sys/cdefs.h>

#if !defined(__INTRODUCED_IN)
#define __INTRODUCED_IN(__api_level) /* nothing */
#endif

__BEGIN_DECLS

typedef struct {
    void (*_Nonnull cb)(void* _Nullable cb_context, uint32_t bytes_read, sdv_status_t status);
    void (*_Nonnull cb_context_destroy)(void* _Nullable cb_context);
    void* _Nullable cb_context;
} ASDV_Publication_GetLastMessageCallback;
typedef ASDV_Publication_GetLastMessageCallback ASDV_CallbackVTable_GetLastPublicationMessage;

/* The maximum size of a message that can be received via InstantRead is limited to 64KB
 * due to Binder limitations and overall system performance reasons.
 */
const uint32_t ASDV_MaxInstantReadMessageSize = 64 * 1024;

/**
 * Local/Remote blocking [*].
 * Thread safe.
 *
 * This function returns the last published message in the specified
 * publication without subscribing to it, or returns an error if the
 * publication is empty.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_identifier: Service Unit Identifier to read data from
 *    [IN] buffer: Pointer to the buffer where the data will be copied.
 *    [IN] buffer_size: Message buffer size in bytes. The buffer size must be at least the size
 *                      of the message. Messages exceeding the limit set by
 *                      ASDV_MaxInstantReadMessageSize cannot be received.
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or
 *         amount of bytes read
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and amount of bytes read on success, or an sdv_status_t code
 *    representing an error.
 *
 * Note: [*] This call will be blocked locally only if the publisher is local, or if this
 *           publication has local subscribers. Otherwise, each call will be remote blocking.
 */
void ASDV_GetLastPublicationMessage(const ASDV_Context* _Nonnull context,
                                    const ASDV_UnitIdentifier* _Nonnull unit_identifier,
                                    void* _Nonnull buffer, const uint32_t buffer_size,
                                    ASDV_Publication_GetLastMessageCallback callbacks) __INTRODUCED_IN(34);

/**
 * Local/Remote blocking [*].
 * Thread safe.
 *
 * This function returns the last published message in the specified
 * topic without subscribing to it, or returns an error if the
 * topic is empty.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_type: Service Unit Type to read data from
 *    [IN] topic_name: Topic name to read data from
 *    [IN] buffer: Pointer to the buffer where the data will be copied.
 *         The buffer must remain valid until the callback is invoked.
 *    [IN] buffer_size: Message buffer size in bytes. The buffer size must be at least the size
 *                      of the message. Messages exceeding the limit set by
 *                      ASDV_MaxInstantReadMessageSize cannot be received.
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or
 *         amount of bytes read
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and amount of bytes read on success, or an sdv_status_t code
 *    representing an error.
 *
 * Note: [*] This call will be blocked locally only if the publisher is local, or if this
 *           publication has local subscribers. Otherwise, each call will be remote blocking.
 */
void ASDV_GetLastMessageByTopic(const ASDV_Context* _Nonnull context,
                                const ASDV_UnitType* _Nonnull unit_type,
                                const char* _Nonnull topic_name, void* _Nonnull buffer,
                                const uint32_t buffer_size,
                                ASDV_Publication_GetLastMessageCallback callbacks) __INTRODUCED_IN(34);

__END_DECLS

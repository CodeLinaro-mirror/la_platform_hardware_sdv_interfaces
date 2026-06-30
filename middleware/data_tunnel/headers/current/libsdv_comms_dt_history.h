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

typedef struct ASDV_HistoryHandle ASDV_HistoryHandle;

typedef struct {
    void (*_Nonnull cb)(void* _Nullable cb_context, ASDV_HistoryHandle* _Nonnull history_handle,
                        sdv_status_t status);
    void (*_Nonnull cb_context_destroy)(void* _Nullable cb_context);
    void* _Nullable cb_context;
} ASDV_History_SubscribeCallback;
typedef ASDV_History_SubscribeCallback ASDV_CallbackVTable_SubscribeToHistory;

/**
 * Remote blocking.
 * Thread safe.
 *
 * Creates a "message_count"-size history aggregator for a publication with the
 * given name and subscribes to it. Stores the newly created history handle. All
 * publication properties are store as publisher's metadata and can be requested
 * from Service Discovery.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_identifier: Service Unit Identifier to subscribe
 *    [IN] history_buffer_size: Depth of the history aggregator in messages
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or a
 *         pointer to the a created ASDV_HistoryHandle
 *
 * #Safety
 * - `context` must be a valid pointer to the ASDV_Context instance.
 * - `unit_identifier` must be a valid pointer to an ASDV_UnitIdentifier instance.
 * - `callback_vtable` must be a valid value to valid vtable as required by OnceCallbackVTable.
 * - This function takes a reference to the provided `unit_identifier`.
 * - This function provides ownership of ASDV_HistoryHandle through the callback. The caller
 *   is responsible for ensuring that the backing memory is appropriately cleared using the function
 *   ASDV_UnsubscribeFromHistory.
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and a pointer to an ASDV_HistoryHandle on success, or an sdv_status_t code
 *    representing an error.
 *
 * @deprecated This function is deprecated. Use ASDV_SubscribeToHistoryByTopic instead.
 */
SDV_DEPRECATED("ASDV_SubscribeToHistory is deprecated. Use ASDV_SubscribeToHistoryByTopic instead.")
void ASDV_SubscribeToHistory(const ASDV_Context* _Nonnull context,
                             const ASDV_UnitIdentifier* _Nonnull unit_identifier,
                             uint32_t history_buffer_size,
                             ASDV_History_SubscribeCallback callbacks) __INTRODUCED_IN(34);

/**
 * Remote blocking.
 * Thread safe.
 *
 * Creates a "message_count"-size history aggregator for all publications of the
 * given unit type and topic and subscribes to it. Stores the newly created history handle. All
 * publication properties are store as publisher's metadata and can be requested
 * from Service Discovery.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_type: Unit Type to subscribe
 *    [IN] topic_name: Topic name to subscribe
 *    [IN] history_buffer_size: Depth of the history aggregator in messages
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or a
 *         pointer to the a created ASDV_HistoryHandle
 *
 * #Safety
 * - `context` must be a valid pointer to the ASDV_Context instance.
 * - `unit_type` must be a valid pointer to an ASDV_UnitType instance.
 * - `topic_name` must be a valid pointer to a null-terminated string.
 * - `callback_vtable` must be a valid value to valid vtable as required by OnceCallbackVTable.
 * - This function takes a reference to the provided `unit_type`.
 * - This function provides ownership of ASDV_HistoryHandle through the callback. The caller
 *   is responsible for ensuring that the backing memory is appropriately cleared using the function
 *   ASDV_UnsubscribeFromHistory.
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and a pointer to an ASDV_HistoryHandle on success, or an sdv_status_t code
 *    representing an error.
 */
void ASDV_SubscribeToHistoryByTopic(const ASDV_Context* _Nonnull context,
                                    const ASDV_UnitType* _Nonnull unit_type,
                                    const char* _Nonnull topic_name, uint32_t history_buffer_size,
                                    ASDV_History_SubscribeCallback callbacks) __INTRODUCED_IN(34);

/**
 * Non blocking.
 * Thread safe.
 *
 * Reports the number of messages available in the history buffer.
 *
 * Parameters:
 *    [IN] history_handle: History handle
 *    [OUT] message_count: Stores amount of messages available in the in
 *                         the history buffer.
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_AvailableInHistory(const ASDV_HistoryHandle* _Nonnull history_handle,
                                     /*out*/ uint32_t* _Nonnull message_count) __INTRODUCED_IN(34);

/**
 * Non blocking.
 * Reads "message_count" messages from the publication's history buffer.
 *
 * Parameters:
 *    [IN] history_handle: History handle
 *    [IN] messages: Pointer to the buffer where the data will be copied
 *    [IN] buffer_size: Size of buffer in bytes
 *    [OUT] read: Stores the number of messages that were read from
 *                the publication history and stored to the "messages" buffer.
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_ReadHistoryMessages(const ASDV_HistoryHandle* _Nonnull history_handle,
                                      void* _Nonnull messages, const uint32_t buffer_size,
                                      /*out*/ uint32_t* _Nonnull read) __INTRODUCED_IN(34);

/**
 * Remote blocking.
 * Thread safe.
 *
 * Unsubscribes from the history and releases all the associated resources.
 *
 * Parameters:
 *    [IN] history_handle: History handle
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_UnsubscribeFromHistory(const ASDV_HistoryHandle* _Nonnull history_handle) __INTRODUCED_IN(34);

__END_DECLS

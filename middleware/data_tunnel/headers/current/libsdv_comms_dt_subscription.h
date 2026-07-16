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

#include <stdint.h>
#include <sys/cdefs.h>

#if !defined(__INTRODUCED_IN)
#define __INTRODUCED_IN(__api_level) /* nothing */
#endif

__BEGIN_DECLS

typedef struct ASDV_SubscriptionHandle ASDV_SubscriptionHandle;

typedef enum ASDV_NotificationType : int32_t {
    DataAvailable = 0x1,
    Exception = 0x2
} ASDV_NotificationType;

typedef void (*ASDV_NotificationCallback)(int32_t /*notification_type*/,
                                          void* _Nullable /*user_data*/);

/**
 * If this flag is set, the subscriber will receive the last message that was
 * published to the topic. Otherwise, the subscriber will only receive messages
 * published after it subscribes.
 */
const uint64_t ASDV_SubscriptionFlags_None = 0x0;
const uint64_t ASDV_SubscriptionFlags_FetchLastMessage = 0x1;

typedef struct {
    void (*_Nonnull cb)(void* _Nullable cb_context, ASDV_SubscriptionHandle* _Nonnull subscription_handle,
                        sdv_status_t status);
    void (*_Nonnull cb_context_destroy)(void* _Nullable cb_context);
    void* _Nullable cb_context;
} ASDV_Subscription_SubscribeCallback;
typedef ASDV_Subscription_SubscribeCallback ASDV_CallbackVTable_SubscribeToPublication;

typedef struct {
    sdv_status_t (*_Nonnull cb)(void* _Nullable cb_context, ASDV_NotificationType notification_type);
    void (*_Nonnull cb_context_destroy)(void* _Nullable cb_context);
    void* _Nullable cb_context;
} ASDV_Subscription_NotificationCallback;
typedef ASDV_Subscription_NotificationCallback ASDV_CallbackVTable_SetNotificationHandler;

/**
 * Remote blocking. This function accepts a OnceCallbackVTable that will be invoked when the
 * operation completes.
 * Thread safe.
 *
 * Subscribes to a publication with the specified unit name using provided ASDV_UnitIdentifier and
 * returns the newly created subscription as a pointer to ASDV_SubscriptionHandle via callback. All
 * publication properties are store as publisher's metadata and can be requested from Service
 * Discovery.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_identifier: Service Unit Identifier to subscribe
 *    [IN] subscription_flags: see ASDV_SubscriptionFlags_* for details
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or a
 *         pointer to the a created ASDV_SubscriptionHandle
 *
 * #Safety
 * - `context` must be a valid pointer to the ASDV_Context instance.
 * - `unit_identifier` must be a valid pointer to an ASDV_UnitIdentifier instance.
 * - `callback_vtable` must be a valid value to valid vtable as required by OnceCallbackVTable.
 * - This function takes a reference to the provided `unit_identifier`.
 * - This function provides ownership of ASDV_SubscriptionHandle through the callback. The caller
 *   is responsible for ensuring that the backing memory is appropriately cleared using the function
 *   ASDV_UnsubscribeFromPublication.
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and a pointer to an ASDV_SubscriptionHandle on success, or an sdv_status_t code
 *    representing an error.
 */
void ASDV_SubscribeToPublication(const ASDV_Context* _Nonnull context,
                                 const ASDV_UnitIdentifier* _Nonnull unit_identifier,
                                 const uint64_t subscription_flags,
                                 ASDV_Subscription_SubscribeCallback callbacks) __INTRODUCED_IN(34);

/**
 * Remote blocking. This function accepts a OnceCallbackVTable that will be invoked when the
 * operation completes.
 * Thread safe.
 *
 * Subscribes to all the publications with the specified unit type using provided ASDV_UnitType and
 * returns the newly created subscription as a pointer to ASDV_SubscriptionHandle via callback. All
 * publication properties are store as publisher's metadata and can be requested from Service
 * Discovery.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_type: Unit Type to subscribe
 *    [IN] subscription_flags: see ASDV_SubscriptionFlags_* for details
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or a
 *         pointer to the a created ASDV_SubscriptionHandle
 *
 * #Safety
 * - `context` must be a valid pointer to the ASDV_Context instance.
 * - `unit_type` must be a valid pointer to an ASDV_UnitType instance.
 * - `callback_vtable` must be a valid value to valid vtable as required by OnceCallbackVTable.
 * - This function takes a reference to the provided `unit_type`.
 * - This function provides ownership of ASDV_SubscriptionHandle through the callback. The caller
 *   is responsible for ensuring that the backing memory is appropriately cleared using the function
 *   ASDV_UnsubscribeFromPublication.
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and a pointer to an ASDV_SubscriptionHandle on success, or an sdv_status_t code
 *    representing an error.
 *
 * @deprecated This function is deprecated. Use ASDV_SubscribeToTopic instead.
 */
SDV_DEPRECATED("ASDV_SubscribeToUnitType is deprecated. Use ASDV_SubscribeToTopic instead.")
void ASDV_SubscribeToUnitType(const ASDV_Context* _Nonnull context,
                              const ASDV_UnitType* _Nonnull unit_type,
                              const uint64_t subscription_flags,
                              ASDV_Subscription_SubscribeCallback callbacks) __INTRODUCED_IN(34);

/**
 * Non blocking.
 * Thread safe.
 *
 * This function accepts a OnceCallbackVTable that will be invoked when the
 * operation completes.
 *
 * Subscribes to all the publications with the specified unit type and topic name using provided
 * ASDV_UnitType and returns the newly created subscription as a pointer to ASDV_SubscriptionHandle
 * via callback. All publication properties are store as publisher's metadata and can be requested
 * from Service Discovery.
 *
 * Parameters:
 *    [IN] context: Pointer to the local SDV Comm Stack Context object
 *    [IN] unit_type: Unit Type to subscribe
 *    [IN] topic_name: Topic name to subscribe
 *    [IN] subscription_flags: see ASDV_SubscriptionFlags_* for details
 *    [IN] callback_vtable: A CallbackVTable that will be invoked with an error sdv_status_t or a
 *         pointer to the a created ASDV_SubscriptionHandle
 *
 * #Safety
 * - `context` must be a valid pointer to the ASDV_Context instance.
 * - `unit_type` must be a valid pointer to an ASDV_UnitType instance.
 * - `topic_name` must be a valid pointer to a null-terminated string.
 * - `callback_vtable` must be a valid value to valid vtable as required by OnceCallbackVTable.
 * - This function takes a reference to the provided `unit_type`.
 * - This function provides ownership of ASDV_SubscriptionHandle through the callback. The caller
 *   is responsible for ensuring that the backing memory is appropriately cleared using the function
 *   ASDV_UnsubscribeFromPublication.
 *
 * Return:
 *    This function does not return anything. It invokes the provided CallbackVTable with
 *    SDV_STATUS_OK, and a pointer to an ASDV_SubscriptionHandle on success, or an sdv_status_t code
 *    representing an error.
 */
void ASDV_SubscribeToTopic(const ASDV_Context* _Nonnull context,
                           const ASDV_UnitType* _Nonnull unit_type, const char* _Nonnull topic_name,
                           const uint64_t subscription_flags,
                           ASDV_Subscription_SubscribeCallback callbacks) __INTRODUCED_IN(34);

/**
 * Non blocking.
 * Thread safe.
 *
 * Reports the number of new messages available to read.
 *
 * Parameters:
 *    [IN] subscription_handle: Subscription handle
 *    [OUT] message_count: Stores number of messages available to read.
 *                         0 if no new messages are available.
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned. From the point view of a slow reader, the publication buffer
 *    is allowed to overflow; this may result ASDV_AvailableToRead()
 *    returning SDV_STATUS_OK result and set "message_count" to a value larger
 *    than the size of the queue. The first call of ReadMessages() after an
 *    overflow will return ASDV_STATUS_DATA_LOSS and result in the read pointer
 *    will be moved so that exactly half of the buffer will be available for
 *    subsequent reading.
 */
sdv_status_t ASDV_AvailableToRead(const ASDV_SubscriptionHandle* _Nonnull subscription_handle,
                                  /*out*/ uint32_t* _Nonnull message_count) __INTRODUCED_IN(34);

/**
 * Non blocking.
 * Thread safe.
 *
 * Reads "message_count" messages from the publication's buffer.
 *
 * Parameters:
 *    [IN] subscription_handle: Subscription handle
 *    [IN] messages: Pointer to the buffer where the data will be copied
 *    [IN] buffer_size: Size of buffer in bytes
 *    [OUT] read: Stores the number of messages that were read from
 *                the publication and stored to the "messages" buffer.
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned. See the description of ASDV_AvailableToRead to understand how it
 *    behaves in case of buffer overflows.
 */
sdv_status_t ASDV_ReadMessages(ASDV_SubscriptionHandle* _Nonnull subscription_handle,
                               void* _Nonnull messages, const uint32_t buffer_size,
                               /*out*/ uint32_t* _Nonnull read) __INTRODUCED_IN(34);

/**
 * Local blocking.
 * Thread safe.
 *
 * Sets callback for all notifications for the specified subscription.
 * Parameters:
 *    [IN] subscription_handle: Subscription handle
 *    [IN] cb_vtable: The specified callback vtable will be invoked
 *                   whenever there is new data to read or an error occurs.
 *                   If a callback was previously set, it will be replaced
 *                   with the new one. The old callback will be destroyed.
 *    [IN] min_interval_ms: Specifies the minimal interval between nearing
 *                          notifications in milliseconds. Using 0
 *                          meaning "notify on every message". When there are
 *                          new messages coming within the interval of last
 *                          notification, the callback will only be triggered
 *                          after the interval.
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_SetNotificationHandler(
        const ASDV_SubscriptionHandle* _Nonnull subscription_handle,
        ASDV_Subscription_NotificationCallback callbacks, const uint32_t min_interval_ms) __INTRODUCED_IN(34);

/**
 * Local blocking.
 * Thread safe.
 *
 * Disables notifications callback for the specified subscription and destroys
 * the callback object if it was previously set.
 * Parameters:
 *    [IN] subscription_handle: Subscription handle
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is
 *    returned.
 */
sdv_status_t ASDV_ClearNotificationHandler(ASDV_SubscriptionHandle* _Nonnull subscription_handle) __INTRODUCED_IN(34);

/**
 * Remote blocking.
 * Thread safe.
 *
 * * Unsubscribes from the publication and releases all resources associated
 * with this subscription.
 *
 * Parameters:
 *    [IN] subscription_handle: Subscription handle
 *
 * #Safety
 * - `subscription_handle` must be a valid pointer to the ASDV_SubscriptionHandle
 *   instance created by calling ASDV_SubscribeToPublication.
 * - This function takes ownership of the provided `subscription_handle`. That pointer must NOT be
 *   used after this call.
 *
 * Return value:
 *    Returns SDV_STATUS_OK on success, otherwise an error code is returned.
 */
sdv_status_t ASDV_UnsubscribeFromPublication(ASDV_SubscriptionHandle* _Nonnull subscription_handle) __INTRODUCED_IN(34);

__END_DECLS

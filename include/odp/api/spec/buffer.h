/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2013-2018 Linaro Limited
 * Copyright (c) 2022-2026 Nokia
 */

/**
 * @file
 *
 * ODP buffer
 */

#ifndef ODP_API_SPEC_BUFFER_H_
#define ODP_API_SPEC_BUFFER_H_
#include <odp/visibility_begin.h>

#include <odp/api/buffer_types.h>
#include <odp/api/event_types.h>
#include <odp/api/pool_types.h>
#include <odp/api/std_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @addtogroup odp_buffer
 *  Buffer event metadata and operations.
 *  @{
 */

/**
 * Get buffer handle from event
 *
 * Converts an ODP_EVENT_BUFFER type event to a buffer.
 *
 * @param ev   Event handle
 *
 * @return Buffer handle
 *
 * @see odp_event_type()
 */
odp_buffer_t odp_buffer_from_event(odp_event_t ev);

/**
 * Convert multiple buffer events to buffer handles
 *
 * All events must be of type ODP_EVENT_BUFFER.
 *
 * @param[out] buf  Buffer handle array for output
 * @param      ev   Array of event handles to convert
 * @param      num  Number of buffers and events
 */
void odp_buffer_from_event_multi(odp_buffer_t buf[], const odp_event_t ev[], int num);

/**
 * Convert buffer handle to event
 *
 * @param buf  Buffer handle
 *
 * @return Event handle
 */
odp_event_t odp_buffer_to_event(odp_buffer_t buf);

/**
 * Convert multiple buffer handles to events
 *
 * @param      buf  Array of buffer handles to convert
 * @param[out] ev   Event handle array for output
 * @param      num  Number of buffers and events
 */
void odp_buffer_to_event_multi(const odp_buffer_t buf[], odp_event_t ev[], int num);

/**
 * Buffer start address
 *
 * @param buf      Buffer handle
 *
 * @return Buffer start address
 */
void *odp_buffer_addr(odp_buffer_t buf);

/**
 * Convert buffer start address to handle
 *
 * Converts a buffer start address (from a previous odp_buffer_addr() call) to a buffer handle.
 * This allows an application to save memory as it can store only buffer addresses (instead of
 * addresses and handles) and convert those to handles when needed.
 *
 * This call can be used only for buffers of an external memory pool (see odp_pool_ext_create()).
 *
 * @param      pool     Pool the buffer originates from
 * @param      addr     Buffer start address
 *
 * @return Buffer handle on success
 * @retval ODP_BUFFER_INVALID on failure
 */
odp_buffer_t odp_buffer_from_addr(odp_pool_t pool, void *addr);

/**
 * Import buffers to a pool
 *
 * Transfers the ownership of memory buffers from the application to an external
 * memory buffer pool and outputs an allocated buffer for each. Buffer pointers
 * point to the start of a buffer, as in odp_pool_ext_populate().
 *
 * The memory buffers have the same layout as defined for the
 * odp_pool_ext_populate() function and must satisfy all the requirements
 * of the buffers passed to odp_pool_ext_populate(). See
 * odp_pool_ext_param_t::import_export for additional requirements.
 *
 * Buffer metadata is initialized to its default values. Application header,
 * including possible user area inside it, and buffer data are preserved. If
 * user area is not in the application header, then its content is undefined
 * and it may be uninitialized. The user area init function is not called.
 *
 * After import, the memory areas reserved for ODP header and ODP trailer must
 * not be accessed until the buffer is exported or the pool is destroyed.
 *
 * The call fails if the pool was not created with import_export enabled.
 *
 * Buffers that were not imported stay owned by the application and are not
 * modified.
 *
 * @param      pool     External memory buffer pool
 * @param      mem      Buffer pointers
 * @param[out] buf      Buffer handle array for output
 * @param      num      Number of buffers
 *
 * @return Number of buffers imported (0 ... num). Handles are output for
 *         the first N buffers. The remaining buffers stay owned by the
 *         application. A value less than 'num' indicates that more buffers
 *         cannot be imported at the moment but a later retry may succeed.
 * @retval <0 on failure
 */
int odp_buffer_import(odp_pool_t pool, void *mem[], odp_buffer_t buf[], int num);

/**
 * Export buffers from a pool
 *
 * Transfers the ownership of allocated buffers from an external memory buffer
 * pool to the application and outputs a pointer to the start of each buffer,
 * as in odp_pool_ext_populate(). After a successful export, the buffer handle
 * must not be referenced anymore.
 *
 * The exported memory buffers are no longer associated with ODP and do not
 * contain ODP header or trailer. The memory that used to hold ODP header and
 * trailer contains undefined data and may be uninitialized. Application
 * header, including possible user area inside it, and buffer data are
 * preserved.
 *
 * The call fails if the pool of the first buffer was not created with
 * import_export enabled. Export stops at the first buffer that is not from
 * the same pool as the first buffer.
 *
 * Buffers that were not exported stay owned by the pool and are not modified.
 * See odp_pool_ext_param_t::import_export for more details.
 *
 * @param      buf      Buffers
 * @param[out] mem      Buffer pointer array for output
 * @param      num      Number of buffers
 *
 * @return Number of buffers exported (0 ... num). Pointers are output for the
 *         first N buffers. The remaining buffers stay owned by the pool they
 *         belong to.
 * @retval <0 on failure
 */
int odp_buffer_export(const odp_buffer_t buf[], void *mem[], int num);

/**
 * Buffer maximum data size
 *
 * @param buf      Buffer handle
 *
 * @return Buffer maximum data size
 */
uint32_t odp_buffer_size(odp_buffer_t buf);

/**
 * Buffer user area
 *
 * Returns pointer to the user area associated with the buffer. Size of the area is fixed
 * and defined in buffer pool parameters.
 *
 * @param buf      Buffer handle
 *
 * @return       Pointer to the user area of the buffer
 * @retval NULL  The buffer does not have user area
 */
void *odp_buffer_user_area(odp_buffer_t buf);

/**
 * Check that buffer is valid
 *
 * This function can be used for debugging purposes to check if a buffer handle represents
 * a valid buffer. The level of error checks depends on the implementation. The call should not
 * crash if the buffer handle is corrupted.
 *
 * @param buf      Buffer handle
 *
 * @retval 1 Buffer handle represents a valid buffer.
 * @retval 0 Buffer handle does not represent a valid buffer.
 */
int odp_buffer_is_valid(odp_buffer_t buf);

/**
 * Buffer pool of the buffer
 *
 * @param buf       Buffer handle
 *
 * @return Handle of buffer pool buffer belongs to
 */
odp_pool_t odp_buffer_pool(odp_buffer_t buf);

/**
 * Buffer alloc
 *
 * Allocates a buffer from the pool. Returns ODP_BUFFER_INVALID when a buffer
 * can not be allocated.
 *
 * @param pool      Pool handle
 *
 * @return Handle of allocated buffer
 * @retval ODP_BUFFER_INVALID  Buffer could not be allocated
 */
odp_buffer_t odp_buffer_alloc(odp_pool_t pool);

/**
 * Allocate multiple buffers
 *
 * Otherwise like odp_buffer_alloc(), but allocates multiple buffers from a pool.
 *
 * @param pool      Pool handle
 * @param[out] buf  Array of buffer handles for output
 * @param num       Maximum number of buffers to allocate
 *
 * @return Number of buffers actually allocated (0 ... num)
 * @retval <0 on failure
 */
int odp_buffer_alloc_multi(odp_pool_t pool, odp_buffer_t buf[], int num);

/**
 * Buffer free
 *
 * @param buf       Buffer handle
 *
 */
void odp_buffer_free(odp_buffer_t buf);

/**
 * Free multiple buffers
 *
 * Otherwise like odp_buffer_free(), but frees multiple buffers
 * to their originating pools.
 *
 * @param buf        Array of buffer handles
 * @param num        Number of buffer handles to free
 *
 */
void odp_buffer_free_multi(const odp_buffer_t buf[], int num);

/**
 * Print buffer debug information
 *
 * Print implementation specific debug information about the buffer to the ODP
 * log.
 *
 * @param buf      Buffer handle
 *
 */
void odp_buffer_print(odp_buffer_t buf);

/**
 * Get printable value for an odp_buffer_t
 *
 * @param hdl  odp_buffer_t handle to be printed
 * @return     uint64_t value that can be used to print/display this
 *             handle
 *
 * @note This routine is intended to be used for diagnostic purposes
 * to enable applications to generate a printable value that represents
 * an odp_buffer_t handle.
 */
uint64_t odp_buffer_to_u64(odp_buffer_t hdl);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#include <odp/visibility_end.h>
#endif

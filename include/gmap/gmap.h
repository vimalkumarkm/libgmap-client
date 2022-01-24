/****************************************************************************
**
** Copyright (c) 2020 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#if !defined(__GMAP_H__)
#define __GMAP_H__

#ifdef __cplusplus
extern "C"
{
#endif

typedef enum _gmap_status_t {
    gmap_status_ok,
    gmap_status_break,
    gmap_status_unknown_error,
    gmap_status_internal_error,
    gmap_status_invalid_parameter,
    gmap_status_data_model_error,
    gmap_status_odl_error,
    gmap_status_invalid_key,
    gmap_status_invalid_expression,
    gmap_status_invalid_request,
    gmap_status_file_not_available,
    gmap_status_module_not_found,
    gmap_status_option_not_found,
    gmap_status_device_not_found,
    gmap_status_device_limit_reached,
    gmap_status_not_implemented,
} gmap_status_t;

/**
   @brief
   All possible traverse modes
 */
typedef enum _gmap_traverse_mode {
    gmap_traverse_this,               /**< Do not recurse into upper or lower devices linked to the starting device */
    gmap_traverse_down,               /**< Traverse down until no more lower devices are available, the starting device is included in the traverse */
    gmap_traverse_up,                 /**< Traverse up until no more upper devices are available, the starting device is included in the traverse */
    gmap_traverse_down_exclusive,     /**< Traverse down until no more lower devices are available, skipping the starting device */
    gmap_traverse_up_exclusive,       /**< Traverse up until no more upper devices are available, skipping the starting device */
    gmap_traverse_one_down,           /**< Traverse only devices one down starting from the starting device , the starting device is included in the traverse*/
    gmap_traverse_one_up,             /**< Traverse only devices one up starting from the starting device, the starting device is included in the traverse */
    gmap_traverse_one_down_exclusive, /**< Traverse only devices one down starting from the starting device , skipping the starting device */
    gmap_traverse_one_up_exclusive,   /**< Traverse only devices one up starting from the starting device, skipping the starting device */
    gmap_traverse_max,                /**< This is not a valid traverse mode, only used as a maximum for loops */
} gmap_traverse_mode_t;


#define GMAP_TRAVERSE_THIS_STR               "this"               /**< @brief String representation of @ref gmap_traverse_this */
#define GMAP_TRAVERSE_DOWN_STR               "down"               /**< @brief String representation of @ref gmap_traverse_down */
#define GMAP_TRAVERSE_UP_STR                 "up"                 /**< @brief String representation of @ref gmap_traverse_up */
#define GMAP_TRAVERSE_DOWN_EXCLUSIVE_STR     "down_exclusive"     /**< @brief String representation of @ref gmap_traverse_down_exclusive */
#define GMAP_TRAVERSE_UP_EXCLUSIVE_STR       "up_exclusive"       /**< @brief String representation of @ref gmap_traverse_up_exclusive */
#define GMAP_TRAVERSE_ONE_DOWN_STR           "one_down"           /**< @brief String representation of @ref gmap_traverse_one_down */
#define GMAP_TRAVERSE_ONE_UP_STR             "one_up"             /**< @brief String representation of @ref gmap_traverse_one_up */
#define GMAP_TRAVERSE_ONE_DOWN_EXCLUSIVE_STR "one_down_exclusive" /**< @brief String representation of @ref gmap_traverse_one_down_exclusive */
#define GMAP_TRAVERSE_ONE_UP_EXCLUSIVE_STR   "one_up_exclusive"   /**< @brief String representation of @ref gmap_traverse_one_up_exclusive */

gmap_traverse_mode_t gmap_traverse_mode(const char* str);
const char* gmap_traverse_string(gmap_traverse_mode_t mode);


#include <gmap/gmap_device.h>
#include <gmap/gmap_ipaddress.h>
#include <gmap/gmap_devices.h>
#include <gmap/gmap_config.h>
#include <gmap/gmap_query.h>

void gmap_client_init(amxb_bus_ctx_t* bus_ctx);
amxb_bus_ctx_t* gmap_get_bus_ctx(void);
int gmap_get_timeout(void);

#ifdef __cplusplus
}
#endif

#endif // __GMAP_H__

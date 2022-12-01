/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2022 SoftAtHome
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

#include "gmap/gmap_ipquery.h"
#include <debug/sahtrace.h>
#include <debug/sahtrace_macros.h>
#include <gmap/gmap_query.h>
#include <malloc.h>
#include <amxb/amxb_subscribe.h>
#include <gmap/gmap_main.h>
#include "gmap/gmap_ipaddress.h"
#include <string.h>

#define ME "libgmap"

struct gmap_ipquery {
    amxb_subscription_t* subscription;
    gmap_ipquery_cb_t callback;
    void* userdata;
};

static char* s_dev_key_of_path(const char* path_part1, const char* path_part2) {
    char* key = NULL;
    amxc_var_t ret;
    amxc_string_t alias_path;
    int status = -1;
    amxc_string_init(&alias_path, 0);
    amxc_var_init(&ret);

    status = amxc_string_setf(&alias_path, "%s%s", path_part1, path_part2); // WTODO unit test
    when_failed_trace(status, exit, ERROR, "Error building path to fetch device key");
    status = amxb_get(gmap_get_bus_ctx(), amxc_string_get(&alias_path, 0), 0, &ret, gmap_get_timeout());
    when_failed_trace(status, exit, ERROR, "Error on amxb_get() %s %s Alias", path_part1, path_part2);

    key = amxc_var_dyncast(cstring_t, GET_ARG(amxc_var_get_first(amxc_var_get_first(&ret)), "Alias"));

exit:
    amxc_var_clean(&ret);
    amxc_string_clean(&alias_path);

    return key;
}

static char* s_dev_key_of_ip_notif(const amxc_var_t* const notif_data) {
    const char* notification = GET_CHAR(notif_data, "notification");
    const char* notif_path = GET_CHAR(notif_data, "path");
    when_null_trace(notification, error, ERROR, "NULL");
    when_null_trace(notif_path, error, ERROR, "NULL");

    if(0 == strcmp(notification, "dm:object-changed")) {
        return s_dev_key_of_path(notif_path, "^.^.");
    } else {
        return s_dev_key_of_path(notif_path, "^.");
    }

error:
    return NULL;
}

/**
 * @implements amxp_slot_fn_t
 */
static void s_on_address_notif(const char* const sig_name UNUSED,
                               const amxc_var_t* const notif_data,
                               void* const priv) {
    char* dev_key = NULL;
    gmap_ipquery_t* ipquery = priv;
    const char* path = GET_CHAR(notif_data, "path");
    const char* notification = GET_CHAR(notif_data, "notification");
    when_null_trace(ipquery, exit, ERROR, "NULL");
    when_null_trace(path, exit, ERROR, "Failed to obtain object path");
    when_null_trace(notification, exit, ERROR, "No notification type");
    when_null(ipquery->callback, exit);

    dev_key = s_dev_key_of_ip_notif(notif_data);
    when_null_trace(dev_key, exit, ERROR, "Error getting device key");

    if(0 == strcmp(notification, "dm:instance-added")) {
        const char* address = GETP_CHAR(notif_data, "parameters.Address");
        when_null(address, exit); // something else changed
        ipquery->callback(dev_key, address, true, ipquery->userdata);
    } else if(0 == strcmp(notification, "dm:instance-removed")) {
        const char* address = GETP_CHAR(notif_data, "parameters.Address");
        when_null(address, exit);  // something else changed
        ipquery->callback(dev_key, address, false, ipquery->userdata);
    } else if(0 == strcmp(notification, "dm:object-changed")) {
        const char* address_from = GETP_CHAR(notif_data, "parameters.Address.from");
        const char* address_to = GETP_CHAR(notif_data, "parameters.Address.to");
        when_null(address_from, exit); // something else changed
        when_null_trace(address_to, exit, ERROR, "NULL");

        ipquery->callback(dev_key, address_from, false, ipquery->userdata);
        ipquery->callback(dev_key, address_to, true, ipquery->userdata);
    } else {
        SAH_TRACEZ_ERROR(ME, "Unknown notification %s", notification);
    }

exit:
    free(dev_key);
    return;
}

static void s_call_callback_on_existing_ips(const char* path_expr, gmap_ipquery_cb_t callback, void* userdata) {
    amxc_var_t ret;
    int status = -1;
    amxc_var_init(&ret);
    when_null_trace(path_expr, exit, ERROR, "NULL");
    when_null(callback, exit);

    status = amxb_get(gmap_get_bus_ctx(), path_expr, 1, &ret, gmap_get_timeout());
    when_failed(status, exit);
    amxc_htable_for_each(it, amxc_var_constcast(amxc_htable_t, amxc_var_get_first(&ret))) {
        const char* path = amxc_htable_it_get_key(it);
        const amxc_var_t* params = amxc_htable_it_get_data(it, amxc_var_t, hit);
        const char* ip = NULL;
        char* key = NULL;
        if(amxc_htable_is_empty(amxc_var_constcast(amxc_htable_t, params))) {
            // Ignore "Devices.Device.1.IPv4Address. = {}" entry.
            continue;
        }
        ip = GET_CHAR(params, "Address");
        if((ip == NULL) || (ip[0] == '\0')) {
            continue;
        }

        key = s_dev_key_of_path(path, "^.^.");
        if(key == NULL) {
            SAH_TRACEZ_ERROR(ME, "Error getting key for %s", path);
            continue;
        }

        callback(key, ip, true, userdata);
        free(key);
    }

exit:
    amxc_var_clean(&ret);
}

bool gmap_ipquery_new(gmap_ipquery_t** ipquery, uint32_t family,
                      const char* tag, const char* name, gmap_ipquery_cb_t callback, void* userdata) {

    int status = -1;
    amxp_expr_status_t status_expr = amxp_expr_status_unknown_error;
    amxc_var_t ret;
    amxp_expr_t expr;
    amxc_string_t path;
    bool retval = false;
    amxc_string_init(&path, 70);
    amxc_var_init(&ret);
    when_null_trace(ipquery, exit, ERROR, "NULL");
    when_false_trace(gmap_ip_family_is_valid(family), exit, ERROR, "Invalid IP family");
    when_str_empty_trace(tag, exit, ERROR, "NULL/Empty");

    // Enforce having a name such that when gmap_query_open supports IPs we can change the
    // implementation to just call gmap_query_open (for that we will need a name to pass to
    // gmap_query_open)
    when_str_empty_trace(name, exit, ERROR, "NULL");

    *ipquery = calloc(1, sizeof(gmap_ipquery_t));
    when_null_trace(*ipquery, exit, ERROR, "Out of mem");
    (*ipquery)->callback = callback;
    (*ipquery)->userdata = userdata;

    status_expr = amxp_expr_buildf(&expr, "'%s' in Tags && '%s' in Tags", gmap_ip_family_id2string(family), tag);
    when_failed_trace(status_expr, exit, ERROR, "Error building expression");

    status = amxc_string_setf(&path, "Devices.Device.[%s].%s.", amxp_expr_get_string(&expr), gmap_ip_family_id_to_objname(family));
    amxp_expr_clean(&expr);
    when_failed_trace(status, exit, ERROR, "Error building path");

    s_call_callback_on_existing_ips(amxc_string_get(&path, 0), callback, userdata);

    status = amxb_subscription_new(&(*ipquery)->subscription, gmap_get_bus_ctx(),
                                   amxc_string_get(&path, 0),
                                   "notification in ['dm:instance-added', 'dm:instance-removed', "
                                   "'dm:object-changed']", s_on_address_notif, *ipquery);

    when_failed_trace(status, exit, ERROR, "Error subscribing for addresses");

    retval = true;
exit:
    amxc_var_clean(&ret);
    amxc_string_clean(&path);
    if(!retval) {
        gmap_ipquery_delete(ipquery);
    }
    return retval;
}

void gmap_ipquery_delete(gmap_ipquery_t** ipquery) {
    if((ipquery == NULL) || (*ipquery == NULL)) {
        return;
    }
    amxb_subscription_delete(&(*ipquery)->subscription);
    free(*ipquery);
    *ipquery = NULL;
}
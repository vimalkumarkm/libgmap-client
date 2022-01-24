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


#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include <debug/sahtrace.h>

#include "gmap_priv.h"

#include <amxp/amxp.h>

#include <amxd/amxd_dm.h>
#include <amxd/amxd_object.h>
#include <amxd/amxd_object_expression.h>

#include <amxb/amxb.h>

#define ME "libgmap"

static amxc_llist_t queries = {NULL, NULL};


gmap_query_t* gmap_query_find(uint32_t index) {
    gmap_query_t* res = NULL;

    amxc_llist_for_each(var, &queries) {
        gmap_query_t* q = (gmap_query_t*) var;
        if(q->index == index) {
            res = q;
            break;
        }
    }

    return res;
}


static bool has_device(amxc_var_t* device, amxc_var_t* dev_list) {
    bool retv = false;

    amxc_var_for_each(var, dev_list) {
        int result = -1;
        amxc_var_compare(device, var, &result);
        if(result == 0) {
            retv = true;
        }
    }

    return retv;
}


static void update_query(gmap_query_t* query, const char* changed_device) {
    amxc_var_t* matching_devices = gmap_query_matchingDevices(query->index);

    // Check if changed device is part of the query
    if(changed_device) {
        amxc_var_t device;
        amxc_var_init(&device);
        amxc_var_set_type(&device, AMXC_VAR_ID_CSTRING);
        amxc_var_set(cstring_t, &device, changed_device);

        if(has_device(&device, matching_devices) && (query->fn != NULL)) {
            query->fn(query, amxc_var_constcast(cstring_t, &device), &device, gmap_query_device_updated);
        }

        amxc_var_clean(&device);

        goto exit;
    }

    // Check if there are new devices
    amxc_var_for_each(var, matching_devices) {
        if(has_device(var, &query->lastmatch)) {
        } else if(query->fn != NULL) {
            query->fn(query, amxc_var_constcast(cstring_t, var), var, gmap_query_expression_start_matching);
        }
    }

    // Check if there are devices missing
    amxc_var_for_each(var, &query->lastmatch) {
        if(has_device(var, matching_devices)) {
        } else if(query->fn != NULL) {
            query->fn(query, amxc_var_constcast(cstring_t, var), var, gmap_query_expression_stop_matching);
        }
    }

exit:
    amxc_var_copy(&query->lastmatch, matching_devices);
}


static void subscribe_cb(GMAP_UNUSED const char* const sig_name, GMAP_UNUSED const amxc_var_t* const data, GMAP_UNUSED void* const priv) {

    amxc_llist_for_each(var, &queries) {
        gmap_query_t* q = (gmap_query_t*) var;

        update_query(q, NULL);
    }
}

void query_subscribe(void) {
    amxb_bus_ctx_t* ctx = gmap_get_bus_ctx();
    amxb_subscribe(ctx, "Devices.Device.", NULL, subscribe_cb, NULL);
}

uint32_t gmap_query_id(gmap_query_t* query) {
    return query->id;
}

uint32_t gmap_query_index(gmap_query_t* query) {
    return query->index;
}

const char* gmap_query_name(gmap_query_t* query) {
    return query->name;
}

const char* gmap_query_expression(gmap_query_t* query) {
    return query->expression;
}

gmap_query_t* gmap_query_open(const char* expression, const char* name, gmap_query_cb_t fn) {
    return gmap_query_open_ext(expression, name, fn, NULL);
}

gmap_query_t* gmap_query_open_ext(const char* expression, const char* name, gmap_query_cb_t fn, void* user_data) {
    gmap_query_t* query = malloc(sizeof(gmap_query_t));

    query->name = name;
    query->expression = expression;
    query->fn = fn;
    query->userdata = user_data;

    amxc_var_init(&query->lastmatch);


    // Invoke create
    int status = 0;
    amxc_var_t args;
    amxc_var_t ret;
    amxc_var_t* res;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "expression", expression);
    amxc_var_add_key(cstring_t, &args, "name", name);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "openQuery",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != AMXB_STATUS_OK) {

    }

    res = amxc_var_get_first(&ret);
    query->index = amxc_var_constcast(uint32_t, amxc_var_get_key(res, "index", AMXC_VAR_FLAG_DEFAULT));
    query->id = amxc_var_constcast(uint32_t, amxc_var_get_key(res, "id", AMXC_VAR_FLAG_DEFAULT));

    amxc_llist_append(&queries, &query->it);

    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    update_query(query, NULL);

    return query;
}

void gmap_query_close(gmap_query_t* query) {

    int status = 0;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(uint32_t, &args, "index", query->index);
    amxc_var_add_key(uint32_t, &args, "id", query->id);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "closeQuery",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != AMXB_STATUS_OK) {

    }

    amxc_llist_it_take(&query->it);

    free(query);

    amxc_var_clean(&args);
    amxc_var_clean(&ret);

}

static amxc_string_t* get_query_obj_name(uint32_t index) {
    amxc_string_t* retv;
    gmap_query_t* q = gmap_query_find(index);
    amxc_string_new(&retv, 10);

    amxc_string_setf(retv, "Devices.Query.%s", q->name);

    return retv;
}

amxc_var_t* gmap_query_matchingDevices(uint32_t index) {
    amxc_var_t* retv = NULL;

    int status = 0;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_new(&retv);

    amxc_string_t* objname = get_query_obj_name(index);

    amxc_var_init(&args);
    amxc_var_init(&ret);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(uint32_t, &args, "index", index);

    status = amxb_call(gmap_get_bus_ctx(),
                       amxc_string_take_buffer(objname),
                       "matchingDevices",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != AMXB_STATUS_OK) {

    }

    amxc_var_copy(retv, amxc_var_get_first(&ret));

    return retv;
}
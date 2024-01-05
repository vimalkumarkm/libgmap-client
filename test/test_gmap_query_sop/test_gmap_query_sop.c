/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2023 SoftAtHome
**
** Redistribution and use in source and binary forms, with or without modification,
** are permitted provided that the following conditions are met:
**
** 1. Redistributions of source code must retain the above copyright notice,
** this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above copyright notice,
** this list of conditions and the following disclaimer in the documentation
** and/or other materials provided with the distribution.
**
** Subject to the terms and conditions of this license, each copyright holder
** and contributor hereby grants to those receiving rights under this license
** a perpetual, worldwide, non-exclusive, no-charge, royalty-free, irrevocable
** (except for failure to satisfy the conditions of this license) patent license
** to make, have made, use, offer to sell, sell, import, and otherwise transfer
** this software, where such license applies only to those patent claims, already
** acquired or hereafter acquired, licensable by such copyright holder or contributor
** that are necessarily infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright holders and
** non-copyrightable additions of contributors, in source or binary form) alone;
** or
**
** (b) combination of their Contribution(s) with the work of authorship to which
** such Contribution(s) was added by such copyright holder or contributor, if,
** at the time the Contribution is added, such addition causes such combination
** to be necessarily infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any copyright
** holder or contributor is granted under this license, whether expressly, by
** implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
** AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
** IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
** ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE
** LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
** DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
** SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
** CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
** OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE
** USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>
#include <unistd.h>
#include <cmocka.h>

#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxd/amxd_dm.h>
#include <amxd/amxd_object.h>
#include <amxd/amxd_object_event.h>
#include <amxd/amxd_transaction.h>
#include <amxb/amxb.h>

#include "mock.h"
#include "test_gmap_query_sop.h"
#include "gmap/gmap.h"

typedef struct _query_cb_test_data {
    gmap_query_t* q;
    uint32_t action;
    char* key;
    amxc_var_t* device;
} query_cb_test_data_t;

query_cb_test_data_t query_cb_test_data;
gmap_query_t* query1 = NULL;
gmap_query_t* query2 = NULL;

static amxd_dm_t dm;
static amxo_parser_t parser;
static unsigned int cb_count = 0;
static amxb_bus_ctx_t* bus_ctx;

int test_gmap_setup(UNUSED void** state) {
    printf("test setup\n");
    test_init_dummy_dm(&dm, &parser);
    bus_ctx = amxb_be_who_has("Devices");
    gmap_client_init(bus_ctx);

    handle_events();

    return 0;
}

int test_gmap_teardown(UNUSED void** state) {
    test_clean_dummy_dm(&dm, &parser);

    return 0;
}

static void set_query_cb_test_data(gmap_query_t* q,
                                   uint32_t action,
                                   const char* key,
                                   amxc_var_t* device) {
    query_cb_test_data.q = q;
    query_cb_test_data.action = action;
    query_cb_test_data.key = strdup(key);
    query_cb_test_data.device = device;
}

static void clean_query_cb_test_data(void) {
    free(query_cb_test_data.key);
    if(query_cb_test_data.device) {
        amxc_var_delete(&query_cb_test_data.device);
        query_cb_test_data.device = NULL;
    }
}

static void query_cb(gmap_query_t* query, const char* key, amxc_var_t* device, gmap_query_action_t action) {
    cb_count++;
    assert_non_null(query);
    printf("query_cb called\n");
    query_cb_test_data.q = query;
    assert_int_equal(query_cb_test_data.action, action);
    assert_string_equal(query_cb_test_data.key, key);
    if(action != gmap_query_expression_stop_matching) {
        assert_non_null(device);
        const char* key = GET_CHAR(device, "Key");
        assert_non_null(key);
        assert_string_equal(key, query_cb_test_data.key);
    }
}

static void test_gmap_verify_query_call(gmap_query_t* q,
                                        bool verify_cb) {
    /*check we can find the dm query object */
    assert_non_null(q);
    amxd_object_t* query_tmpl_obj = amxd_dm_findf(&dm, "Devices.Query.");
    assert_non_null(query_tmpl_obj);
    amxd_object_t* query_obj = amxd_object_get_instance(query_tmpl_obj, NULL, q->index);
    assert_non_null(query_obj);

    if(verify_cb) {
        amxc_var_t sig_data;
        amxc_var_t* query = NULL;
        amxc_var_t* device_data = NULL;
        char* notification = NULL;

        amxc_var_init(&sig_data);
        amxc_var_set_type(&sig_data, AMXC_VAR_ID_HTABLE);
        query = amxc_var_add_new_key(&sig_data, "Query");
        amxc_var_set_type(query, AMXC_VAR_ID_HTABLE);
        amxc_var_add_key(uint32_t, query, "Id", q->id);
        amxc_var_add_key(uint32_t, query, "Index", q->index);
        amxc_var_add_key(cstring_t, query, "Match", query_cb_test_data.key);
        if(query_cb_test_data.action != gmap_query_expression_stop_matching) {
            if(query_cb_test_data.device) {
                printf("add device to query event\n");
                device_data = amxc_var_add_new_key(&sig_data, "Device");
                amxc_var_copy(device_data, query_cb_test_data.device);
            }
        }

        if(query_cb_test_data.action == gmap_query_expression_start_matching) {
            notification = "query_match_start";
        } else if(query_cb_test_data.action == gmap_query_device_updated) {
            notification = "query_device_changed";
        } else if(query_cb_test_data.action == gmap_query_expression_stop_matching) {
            notification = "query_match_stop";
        }

        amxc_var_add_key(cstring_t, &sig_data, "notification", notification);
        amxd_object_emit_signal(query_obj, notification, &sig_data);
        handle_events();
        amxc_var_clean(&sig_data);
    }
}

static amxc_var_t* test_gmap_create_dummy_device_var(char* key) {
    amxc_var_t* device = NULL;
    amxc_var_new(&device);
    amxc_var_set_type(device, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, device, "Key", key);
    return device;
}

static void test_gmap_check_matching_devices(amxc_var_t* matching_devices) {
    const char* key = GETI_CHAR(matching_devices, 0);
    amxc_var_dump(matching_devices, STDOUT_FILENO);

    assert_non_null(key);
    assert_string_equal(key, query_cb_test_data.key);
}

void test_gmap_open_query(UNUSED void** state) {

    unsigned int count_cb = cb_count;
    uint32_t index = 0;
    uint32_t id = 0;
    const char* name = NULL;
    const char* expression = NULL;

    /* invalid queries */
    printf("invalid test 1\n");
    query1 = gmap_query_open_ext(NULL, "query1", query_cb, "userdata");
    assert_null(query1);

    printf("invalid test 2\n");
    query1 = gmap_query_open_ext("self", "", query_cb, "userdata");
    assert_null(query1);

    printf("invalid test 3\n");
    query1 = gmap_query_open_ext("self", "query1", NULL, "userdata");
    assert_null(query1);

    /* valid queries */
    printf("valid test 1\n");
    query1 = gmap_query_open_ext("self", "query1", query_cb, "");

    assert_non_null(query1);

    assert_true(gmap_query_index(query1, &index));
    assert_int_equal(index, query1->index);

    assert_true(gmap_query_id(query1, &id));
    assert_int_equal(id, query1->id);

    name = gmap_query_name(query1);
    assert_string_equal(name, "query1");

    expression = gmap_query_expression(query1);
    assert_string_equal(expression, "self");

    assert_int_equal(count_cb, cb_count);
    test_gmap_verify_query_call(query1, false);

    printf("create device 1\n");
    /* create matching device after open query */
    bool res = gmap_devices_createDevice("device1", "", "self", false, "");
    assert_true(res);

    amxc_var_t* device1 = test_gmap_create_dummy_device_var("device1");
    assert_non_null(device1);
    set_query_cb_test_data(query1, gmap_query_expression_start_matching, "device1", device1);
    test_gmap_verify_query_call(query1, true);
    assert_int_equal(++count_cb, cb_count);

    amxc_var_t* matching_devices = gmap_query_matchingDevices(query1);
    test_gmap_check_matching_devices(matching_devices);
    amxc_var_delete(&matching_devices);

    printf("create device 2\n");
    /* create matching device before open query */
    res = gmap_devices_createDevice("device2", "", "hgw", false, "");
    assert_true(res);

    amxc_var_t* device2 = test_gmap_create_dummy_device_var("device2");
    assert_non_null(device2);
    clean_query_cb_test_data();
    set_query_cb_test_data(NULL, gmap_query_expression_start_matching, "device2", device2);
    query2 = gmap_query_open_ext("hgw", "query2", query_cb, "device2");
    test_gmap_verify_query_call(query2, false);
    assert_ptr_equal(query2, query_cb_test_data.q);
    assert_int_equal(++count_cb, cb_count);

    /* destroy device 1 */

    clean_query_cb_test_data();
    set_query_cb_test_data(query1, gmap_query_expression_stop_matching, "device1", NULL);
    res = gmap_devices_destroyDevice("device1");
    assert_true(res);
    test_gmap_verify_query_call(query1, true);
    assert_int_equal(++count_cb, cb_count);

    /* destroy device 2 */
    clean_query_cb_test_data();
    set_query_cb_test_data(query2, gmap_query_expression_stop_matching, "device2", NULL);
    res = gmap_devices_destroyDevice("device2");
    assert_true(res);
    test_gmap_verify_query_call(query2, true);
    assert_int_equal(++count_cb, cb_count);

    gmap_query_close(query1);
    gmap_query_close(query2);

    handle_events();
}

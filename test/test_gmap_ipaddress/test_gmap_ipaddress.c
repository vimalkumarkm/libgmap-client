/****************************************************************************
**
** Copyright (c) 2021 SoftAtHome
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

#include "test_gmap_ipaddress.h"
#include <gmap/gmap.h>
#include <sys/socket.h>

static amxb_bus_ctx_t dummy;

int test_gmap_setup(UNUSED void** state) {

    gmap_client_init(&dummy);
    return 0;
}

void test_gmap_add(UNUSED void** state) {

    amxd_status_t status = amxd_status_unknown_error;
    expect_memory_count(__wrap_amxb_add, bus_ctx, &dummy, sizeof(amxb_bus_ctx_t), 1);
    expect_string_count(__wrap_amxb_add, object, "Devices.Device.testKey.IPv4Address.", 1);
    expect_value_count(__wrap_amxb_add, index, 0, 1);
    expect_value_count(__wrap_amxb_add, timeout, gmap_get_timeout(), 1);
    expect_value_count(__wrap_amxb_add, name, NULL, 1);
    will_return(__wrap_amxb_add, 0);

    status = gmap_ip_device_add_address("testKey", gmap_ip_family_string2id("ipv4"), "10.10.10.10", "global", "reachable", "testSource", true);
    assert_int_equal((int) status, (int) amxd_status_ok);
}

void test_gmap_get(UNUSED void** state) {
    amxc_var_t ip;
    amxc_var_init(&ip);

    amxd_status_t status = amxd_status_unknown_error;
    expect_memory_count(__wrap_amxb_get, bus_ctx, &dummy, sizeof(amxb_bus_ctx_t), 1);
    expect_string_count(__wrap_amxb_get, object, "Devices.Device.testKey.IPv4Address.[Address == '10.10.10.10'].", 1);
    expect_value_count(__wrap_amxb_get, depth, 0, 1);
    expect_value_count(__wrap_amxb_get, timeout, gmap_get_timeout(), 1);
    will_return(__wrap_amxb_get, 0);

    status = gmap_ip_device_get_address("testKey", gmap_ip_family_string2id("ipv4"), "10.10.10.10", &ip);
    assert_int_equal(amxc_var_type_of(&ip), AMXC_VAR_ID_HTABLE);
    assert_int_equal((int) status, (int) amxd_status_ok);

    amxc_var_clean(&ip);
}

void test_gmap_set(UNUSED void** state) {

    amxd_status_t status = amxd_status_unknown_error;
    expect_memory_count(__wrap_amxb_set, bus_ctx, &dummy, sizeof(amxb_bus_ctx_t), 1);
    expect_string_count(__wrap_amxb_set, object, "Devices.Device.testKey.IPv4Address.[Address == '10.10.10.10'].", 1);
    expect_value_count(__wrap_amxb_set, timeout, gmap_get_timeout(), 1);
    will_return(__wrap_amxb_set, 0);

    status = gmap_ip_device_set_address("testKey", gmap_ip_family_string2id("ipv4"), "10.10.10.10", "global", "reachable", "testSource", true);
    assert_int_equal((int) status, (int) amxd_status_ok);
}

void test_gmap_del(UNUSED void** state) {

    amxd_status_t status = amxd_status_unknown_error;
    expect_memory_count(__wrap_amxb_del, bus_ctx, &dummy, sizeof(amxb_bus_ctx_t), 1);
    expect_string_count(__wrap_amxb_del, object, "Devices.Device.testKey.IPv4Address.[Address == '10.10.10.10'].", 1);
    expect_value_count(__wrap_amxb_del, index, 0, 1);
    expect_value_count(__wrap_amxb_del, name, NULL, 1);
    expect_value_count(__wrap_amxb_del, timeout, gmap_get_timeout(), 1);
    will_return(__wrap_amxb_del, 0);

    status = gmap_ip_device_delete_address("testKey", gmap_ip_family_string2id("ipv4"), "10.10.10.10");
    assert_int_equal((int) status, (int) amxd_status_ok);
}

void test_ip_family(UNUSED void** state) {
    assert_int_equal(gmap_ip_family("192.159.30.38"), AF_INET);
    assert_int_equal(gmap_ip_family("2001:db8:0:1:1:1:1:1"), AF_INET6);
}
void test_ip_family_string2id(UNUSED void** state) {
    assert_int_equal(gmap_ip_family_string2id("ipv4"), AF_INET);
    assert_int_equal(gmap_ip_family_string2id("ipv6"), AF_INET6);
    assert_int_equal(gmap_ip_family_string2id("iPV4"), AF_INET);
    assert_int_equal(gmap_ip_family_string2id("IPv6"), AF_INET6);
}

void test_ip_address_scope2string(UNUSED void** state) {
    assert_string_equal(gmap_ip_address_scope2string(scope_link), "link");
    assert_string_equal(gmap_ip_address_scope2string(scope_site), "site");
    assert_string_equal(gmap_ip_address_scope2string(scope_global), "global");
    assert_string_equal(gmap_ip_address_scope2string(scope_unknown), "unknown");
    assert_string_equal(gmap_ip_address_scope2string((gmap_ip_address_scope_t) 4), "unknown");
}

void test_ip_addressScope(UNUSED void** state) {
    gmap_ip_address_scope_t ret_scope;
    amxd_status_t status = amxd_status_ok;
    status = gmap_ip_addressScope(AF_INET, "w", &ret_scope);
    assert_int_not_equal((int) status, (int) amxd_status_ok);

    status = gmap_ip_addressScope(AF_INET, "2001:db8:0:1:1:1:1:1", &ret_scope);
    assert_int_not_equal((int) status, (int) amxd_status_ok);

    status = gmap_ip_addressScope(AF_INET6, "192.169.0.195", &ret_scope);
    assert_int_not_equal((int) status, (int) amxd_status_ok);

    status = gmap_ip_addressScope(-1, "192.169.0.195", &ret_scope);
    assert_int_not_equal((int) status, (int) amxd_status_ok);

    //test different types of ipv4 scopes
    status = gmap_ip_addressScope(AF_INET, "192.169.0.195", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_global);

    status = gmap_ip_addressScope(AF_INET, "169.253.1.1", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_global);

    status = gmap_ip_addressScope(AF_INET, "169.254.1.1", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_link);

    //test different types of ipv6 scopes
    status = gmap_ip_addressScope(AF_INET6, "FE80::", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_link);

    status = gmap_ip_addressScope(AF_INET6, "FEC0::", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_site);

    status = gmap_ip_addressScope(AF_INET6, "EE80::", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_global);

    status = gmap_ip_addressScope(AF_INET6, "FF80::", &ret_scope);
    assert_int_equal((int) status, (int) amxd_status_ok);
    assert_int_equal((int) ret_scope, (int) scope_global);
}


int __wrap_amxb_add(amxb_bus_ctx_t* const bus_ctx,
                    const char* object,
                    uint32_t index,
                    const char* name,
                    amxc_var_t* values,
                    amxc_var_t* ret,
                    int timeout) {
    check_expected_ptr(bus_ctx);
    check_expected_ptr(object);
    check_expected_ptr(index);
    check_expected(timeout);
    check_expected(name);
    assert_int_equal(amxc_var_type_of(values), AMXC_VAR_ID_HTABLE);

    amxc_var_set(bool, ret, true);
    return (int) mock();
}

int __wrap_amxb_get(amxb_bus_ctx_t* const bus_ctx,
                    const char* object,
                    uint32_t depth,
                    amxc_var_t* ret,
                    int timeout) {
    check_expected_ptr(bus_ctx);
    check_expected_ptr(object);
    check_expected_ptr(depth);
    check_expected(timeout);

    amxc_var_set_type(ret, AMXC_VAR_ID_LIST);
    amxc_var_t* table = amxc_var_add(amxc_htable_t, ret, NULL);
    amxc_var_t* table2 = amxc_var_add_key(amxc_htable_t, table, "test", NULL);
    amxc_var_add_key(cstring_t, table2, "test1", "test1");
    amxc_var_add_key(cstring_t, table2, "test2", "test2");

    return (int) mock();
}

int __wrap_amxb_set(amxb_bus_ctx_t* const bus_ctx,
                    const char* object,
                    amxc_var_t* values,
                    amxc_var_t* ret,
                    int timeout) {
    check_expected_ptr(bus_ctx);
    check_expected_ptr(object);
    check_expected(timeout);

    assert_int_equal(amxc_var_type_of(values), AMXC_VAR_ID_HTABLE);

    amxc_var_set(bool, ret, true);
    return (int) mock();
}


int __wrap_amxb_del(amxb_bus_ctx_t* const bus_ctx,
                    const char* object,
                    uint32_t index,
                    const char* name,
                    amxc_var_t* ret,
                    int timeout) {
    check_expected_ptr(bus_ctx);
    check_expected_ptr(object);
    check_expected_ptr(index);
    check_expected_ptr(name);
    check_expected(timeout);

    amxc_var_set(bool, ret, true);
    return (int) mock();
}

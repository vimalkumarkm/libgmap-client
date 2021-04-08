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

#include "gmap_priv.h"

#include <ctype.h>
#include <string.h>
#include <stdlib.h>

bool gmap_devices_createDevice(const char* key,
                               const char* discovery_source,
                               const char* tags,
                               bool persistent,
                               const char* default_name) {
    return gmap_devices_createDevice_ext(key, discovery_source, tags, persistent, default_name, NULL);
}

bool gmap_devices_createDevice_ext(const char* key, const char* discovery_source, const char* tags, bool persistent, const char* default_name, amxc_var_t* values) {


    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    when_str_empty(key, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "key", key);
    amxc_var_add_key(cstring_t, &args, "discovery_source", discovery_source);
    amxc_var_add_key(cstring_t, &args, "tags", tags);
    amxc_var_add_key(bool, &args, "persistent", persistent);
    amxc_var_add_key(cstring_t, &args, "default_name", default_name);
    if(values) {
        amxc_var_set_key(&args, "values", values, AMXC_VAR_FLAG_COPY);
    }

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "createDevice",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    } else {
        retval = amxc_var_dyncast(bool, &ret);
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}

bool gmap_devices_destroyDevice(const char* key) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "key", key);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "destroyDevice",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    } else {
        retval = amxc_var_dyncast(bool, &ret);
    }

    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}

bool gmap_devices_find(const char* expression,
                       uint32_t flags,
                       amxc_var_t* ret) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;

    amxc_var_init(&args);
    amxc_var_init(ret);

    when_null(expression, exit, retval = false);
    when_null(ret, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "expression", expression);
    amxc_var_add_key(uint32_t, &args, "flags", flags);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "find",
                       &args,
                       ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    }

exit:
    amxc_var_clean(&args);

    return retval;
}

bool gmap_devices_block(const char* key) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    when_str_empty(key, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "key", key);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "block",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}

bool gmap_devices_unblock(const char* key) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    when_str_empty(key, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "key", key);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "unblock",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}

bool gmap_devices_isBlocked(const char* key) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);

    when_str_empty(key, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "key", key);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "isBlocked",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    } else {
        retval = amxc_var_dyncast(bool, &ret);
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}


char* gmap_create_valid_object_name(const char* key) {
    char* retv = NULL;
    if(isalpha(key[0])) {
        retv = (char*) malloc(strlen(key) + 1);
        strcpy(retv, key);
    } else {
        int prefix_len = strlen(GMAP_DEVICE_VALID_OBJECT_PREFIX);
        retv = (char*) malloc(prefix_len + strlen(key) + 1);
        strcpy(retv, GMAP_DEVICE_VALID_OBJECT_PREFIX);
        strcpy(retv + prefix_len, key);
    }
    return retv;
}

char* gmap_create_key_from_object_name(const char* objectname) {
    char* retv = NULL;
    int prefix_len = strlen(GMAP_DEVICE_VALID_OBJECT_PREFIX);
    if(strncmp(GMAP_DEVICE_VALID_OBJECT_PREFIX, objectname, prefix_len) == 0) {
        retv = (char*) malloc(strlen(objectname) - prefix_len + 1);
        strcpy(retv, objectname + prefix_len);
    } else {
        retv = (char*) malloc(strlen(objectname) + 1);
        strcpy(retv, objectname);
    }

    return retv;

}


bool gmap_devices_link(const char* upper, const char* lower, const char* type) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);


    when_str_empty(upper, exit, retval = false);
    when_str_empty(lower, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "upper_device", upper);
    amxc_var_add_key(cstring_t, &args, "lower_device", lower);
    amxc_var_add_key(cstring_t, &args, "type", type);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "link",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    } else {
        retval = amxc_var_dyncast(bool, &ret);
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}

bool gmap_devices_unlink(const char* upper, const char* lower) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);


    when_str_empty(upper, exit, retval = false);
    when_str_empty(lower, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "upper_device", upper);
    amxc_var_add_key(cstring_t, &args, "lower_device", lower);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "unLink",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    } else {
        retval = amxc_var_dyncast(bool, &ret);
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}

bool gmap_devices_setLink(const char* upper, const char* lower, const char* type) {
    int status = 0;
    bool retval = true;
    amxc_var_t args;
    amxc_var_t ret;

    amxc_var_init(&args);
    amxc_var_init(&ret);


    when_str_empty(upper, exit, retval = false);
    when_str_empty(lower, exit, retval = false);

    amxc_var_set_type(&args, AMXC_VAR_ID_HTABLE);
    amxc_var_add_key(cstring_t, &args, "upper_device", upper);
    amxc_var_add_key(cstring_t, &args, "lower_device", lower);
    amxc_var_add_key(cstring_t, &args, "type", type);

    status = amxb_call(gmap_get_bus_ctx(),
                       "Devices",
                       "setLink",
                       &args,
                       &ret,
                       gmap_get_timeout());

    if(status != 0) {
        retval = false;
    } else {
        retval = amxc_var_dyncast(bool, &ret);
    }

exit:
    amxc_var_clean(&args);
    amxc_var_clean(&ret);

    return retval;
}


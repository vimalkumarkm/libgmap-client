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


#if !defined(__GMAP_QUERY_H__)
#define __GMAP_QUERY_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>

#if !defined(USE_DOXYGEN)
#define GMAP_INLINE static inline
#else
#define GMAP_INLINE
#endif

typedef enum _gmap_query_action {
    gmap_query_expression_start_matching,   /**< A device started matching the expression of the query */
    gmap_query_device_updated,              /**< One or more parameters of a matching device have changed */
    gmap_query_expression_stop_matching,    /**< A device stopped matching the expression of the query */
    gmap_query_error,                       /**< An error occured for this query, this action can only occur on client side */
} gmap_query_action_t;


typedef struct _gmap_query_t gmap_query_t;

typedef void (* gmap_query_cb_t) (gmap_query_t* query, const char* key, amxc_var_t* device, gmap_query_action_t action);

typedef struct _gmap_query_t {
    amxc_llist_it_t it;
    const char* expression;
    const char* name;
    uint32_t id;
    uint32_t index;
    gmap_query_cb_t fn;
    void* userdata;
    amxc_var_t lastmatch;
} gmap_query_t;


gmap_query_t* gmap_query_open(const char* expression, const char* name, gmap_query_cb_t fn);
gmap_query_t* gmap_query_open_ext(const char* expression, const char* name, gmap_query_cb_t fn, void* user_data);
void gmap_query_close(gmap_query_t* query);

gmap_query_t* gmap_query_find(uint32_t index);

amxc_var_t* gmap_query_matchingDevices(uint32_t index);

uint32_t gmap_query_index(gmap_query_t* query);
uint32_t gmap_query_id(gmap_query_t* query);
const char* gmap_query_name(gmap_query_t* query);
const char* gmap_query_expression(gmap_query_t* query);

void query_subscribe(void);

#ifdef __cplusplus
}
#endif

#endif // __GMAP_QUERY_H__
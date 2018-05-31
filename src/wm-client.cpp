/*
 * Copyright (c) 2017 TOYOTA MOTOR CORPORATION
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <json-c/json.h>
#include "wm-client.hpp"
#include "hmi-debug.h"

#define INVALID_SURFACE_ID 0

using std::string;
using std::vector;

namespace wm
{

const vector<string> wm_events = {
    // Private event for applications
    "syncDraw", "flushDraw", "visible", "invisible", "active", "inactive", "error"};
const vector<string> error_description = {
    "unknown-error"};

static const char key_drawing_name[] = "drawing_name";
static const char key_role[] = "role";
static const char key_err[] = "error";
static const char key_err_desc[] = "error_description";

WMClient::WMClient(const string &appid, unsigned layerID, unsigned surfaceID, const string &role)
    : layer(layerID),
      id(appid),
      role2surface(0)
{
    role2surface[role] = surfaceID;
    for (auto x : wm_events)
    {
#if GTEST_ENABLED
        string ev = x;
#else
        afb_event ev = afb_daemon_make_event(x.c_str());
#endif
        event_list[x] = ev;
    }
}

WMClient::WMClient(const string &appid, const string &role)
    : id(appid),
      layer(0),
      role2surface(0),
      event_list(0)
{
    role2surface[role] = INVALID_SURFACE_ID;
    for (auto x : wm_events)
    {
#if GTEST_ENABLED
        string ev = x;
#else
        afb_event ev = afb_daemon_make_event(x.c_str());
#endif
        event_list[x] = ev;
    }
}

WMClient::~WMClient()
{
}

string WMClient::appID()
{
    return this->id;
}

unsigned WMClient::surfaceID(const string &role)
{
    if (0 == role2surface.count(role))
    {
        HMI_WARNING("wm", "invalid role");
        return INVALID_SURFACE_ID;
    }
    return role2surface.at(role);
}

unsigned WMClient::layerID()
{
    return layer;
}

void WMClient::registerLayer(unsigned layerID)
{
    this->layer = layerID;
}

bool WMClient::addSurface(const string &role, unsigned surface)
{
    HMI_DEBUG("wm", "Add role %s with surface %d", role.c_str(), surface);
    if (0 != role2surface.count(role))
    {
        HMI_NOTICE("wm", "override surfaceID %d with %d", role2surface[role], surface);
    }
    role2surface[role] = surface;
    return true;
}

bool WMClient::removeSurfaceIfExist(unsigned surfaceID)
{
    bool ret = false;
    for (auto &x : role2surface)
    {
        if (surfaceID == x.second)
        {
            role2surface.erase(x.first);
            ret = true;
            break;
        }
    }
    return ret;
}

bool WMClient::removeRole(const string &role)
{
    bool ret = false;
    if (role2surface.count(role) != 0)
    {
        role2surface.erase(role);
        ret = true;
    }
    return ret;
}

bool WMClient::subscribe(afb_req req, const string &evname)
{
    if(evname != key_err){
        HMI_DEBUG("wm", "error is only enabeled for now");
        return false;
    }
    int ret = afb_req_subscribe(req, event_list[evname]);
    if (ret)
    {
        HMI_DEBUG("wm", "Failed to subscribe %s", evname.c_str());
        return false;
    }
    return true;
}

void WMClient::emitError(WM_CLIENT_ERROR_EVENT ev)
{
    if (!afb_event_is_valid(this->event_list[key_err])){
        HMI_ERROR("wm", "event err is not valid");
        return;
    }
    json_object *j = json_object_new_object();
    json_object_object_add(j, key_err, json_object_new_int(ev));
    json_object_object_add(j, key_err_desc, json_object_new_string(error_description[ev].c_str()));
    HMI_DEBUG("wm", "error: %d, description:%s", ev, error_description[ev].c_str());

    int ret = afb_event_push(this->event_list[key_err], j);
    if (ret != 0)
    {
        HMI_DEBUG("wm", "afb_event_push failed: %m");
    }
}

void WMClient::dumpInfo()
{
    DUMP("APPID : %s", id.c_str());
    DUMP("  LAYER : %d", layer);
    for (const auto &x : role2surface)
    {
        DUMP("  ROLE  : %s , SURFACE : %d", x.first.c_str(), x.second);
    }
}

} // namespace wm
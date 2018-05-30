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
#include <iostream> // for debug
using std::cerr;    //debug
using std::cout;    //debug
using std::endl;    //debug
#include "windowmanager-client.hpp"

namespace wm
{

using std::string;

const std::vector<std::string> wm_events = {
    // Private event for applications
    "syncDraw", "flushDraw", "visible", "invisible", "active", "inactive"};

WMClient::WMClient(const string &appid, unsigned layerID, unsigned surfaceID, const string &role)
    : id(appid),
      layer(layerID),
      roles(0),
      surfaces(0)
{
    roles.push_back(role);
    surfaces.push_back(surfaceID);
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
      roles(0),
      surfaces(0),
      event_list(0)
{
    roles.push_back(role);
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

} // namespace wm
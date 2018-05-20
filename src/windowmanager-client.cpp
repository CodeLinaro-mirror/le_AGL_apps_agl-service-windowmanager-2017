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

#include "windowmanager-client.hpp"

namespace wm {

using std::string;

const std::vector<std::string> wm_events = {
    "syncDraw", "flushDraw", "visible", "invisible", "active", "inactive"
};

WMClient::WMClient(const string &appid, unsigned layerID, unsigned surfaceID, const string &role)
    :id(appid),
    layer(layerID)
{
    roles.push_back(role);
    surfaces.push_back(surfaceID);
    for(auto x: wm_events){
        afb_event ev = afb_daemon_make_event(x.c_str());
        event_list[x] = ev;
    }
}

WMClient::WMClient(const string &appid, const string &role)
    :id(appid)
{
    roles.push_back(role);
    for(auto x: wm_events){
        afb_event ev = afb_daemon_make_event(x.c_str());
        event_list[x] = ev;
    }
}

WMClient::~WMClient(){
}

/* const std::vector<optional<unsigned>> surfaceIDList(){

}

std::optional<unsigned> surfaceID(role);

} */

}
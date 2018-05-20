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

#ifndef WINDOWMANAGER_CLIENT_HPP
#define WINDOWMANAGER_CLIENT_HPP

#include <vector>
#include <string>
#include <unordered_map>

extern "C" {
#define AFB_BINDING_VERSION 2
#include <afb/afb-binding.h>
}

namespace wm {

class WMClient {
public:
    WMClient();
    WMClient(const std::string &appid, unsigned layerID, unsigned surfaceID, const std::string &role);
    WMClient(const std::string &appid, const std::string &role);
    virtual ~WMClient();
    //WMClient::WMClient(const WMClient &obj);
    /* const std::vector<optional<unsigned>> surfaceIDList();
    optional<unsigned> surfaceID(role); */

  private:
    unsigned layer;
    std::vector<unsigned> surfaces;
    std::string id;
    std::vector<std::string> roles;
    std::unordered_map<std::string, struct afb_event> event_list;
    //std::vector<Task *> requestingTask;
};
}

#endif
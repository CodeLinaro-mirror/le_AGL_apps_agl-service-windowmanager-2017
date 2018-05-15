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
#include <afb/afb-binding.h>
}

namespace wm {

class WMClient {
public:
    WMClient();
    WMClient(const char* appid, unsigned layerID, unsigned surfaceID, const char* role);
    virtual ~WMClient();
    //WMClient::WMClient(const WMClient &obj);
    const vector<optional<unsigned>> surfaceIDList();
    optional<unsigned> surfaceID(role);
    bool hasRequestingApp(appid);
    void createNewRequest(int count, const vector<std::string> &applist);

  private:
    unsigned layer;
    std::vector<unsigned> surfaces;
    std::string appid;
    std::vector<std::string> roles;
    std::unordered_map<std::string, struct afb_event> event_list;
    unsigned request_number;
    std::vector<Task *> requestingTask;
};
}

#endif
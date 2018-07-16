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

#include <string>
#include "appfw_client.hpp"
extern "C"
{
#include <afb/afb-binding.h>
#include <systemd/sd-bus.h>
}


using std::string;
const string default_address = "org.AGL.afm.user";

namespace wm {

AppFWClient::AppFWClient()
{}

AppFWClient::~AppFWClient()
{
    sd_bus_unref(this->appfw_dbus);
}

WMError AppFWClient::connect(const string &address)
{
    WMError ret = FAIL;
    if(address.size() == 0)
    {
        return FAIL;
    }

    this->appfw_dbus = afb_daemon_get_system_bus();
    int rc = sd_bus_set_address(this->appfw_dbus, address.c_str());
    if(rc < 0)
    {
        ret = FAIL;
    }
    else
    {
        ret = SUCCESS;
    }
    return ret;
}

string AppFWClient::queryAppID(unsigned pid)
{
    string ret = "";
    if(this->appfw_dbus == nullptr)
        return ret;


    return ret;
}

} // namespace wm
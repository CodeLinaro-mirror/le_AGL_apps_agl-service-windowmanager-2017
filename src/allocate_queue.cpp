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

#include "allocate_queue.hpp"
#include <algorithm>

namespace wm {

AllocateRequestList::AllocateRequestList(){}
AllocateRequestList::~AllocateRequestList(){}

bool AllocateRequestList::addClient(WMClient* client){
    return true;
}

void AllocateRequestList::removeClient(const char* appid){
    return true;
}

const WMClient* AllocateRequestList::lookUpClient(const char appid){
    std::string key = std::string(appid);
    auto itr = client_list.find(appid);
    return (itr != client_list.end()) ? itr.second() : nullptr;
}

unsigned AllocateRequestList::getSequenceNumber(appid, role, area){
    return 0;
}

bool AllocateRequestList::addAllocateRequest(WMClient &client, unsigned seq_num, std::string &task){
    return true;
}

bool AllocateRequestList::requestFinished(){
    return true;
}

unsigned AllocateRequestList::lookUpAllocatingApp(const char *appid){
    return 1;
}

unsigned AllocateRequestList::currentSequnce(const char *appid){
    return 1;
}

void AllocateRequestList::removeRequest(unsigned req_seq){

}

void AllocateRequestList::setCurrentSequence(unsigned req_seq){

}

bool AllocateRequestList::haveRequest(){
    return true;
}

}
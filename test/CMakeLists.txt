#
# Copyright (c) 2017 TOYOTA MOTOR CORPORATION
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
cmake_minimum_required(VERSION 2.8)

find_package(PkgConfig REQUIRED)
pkg_check_modules(AFB QUIET afb-daemon)
pkg_check_modules(GT REQUIRED gtest)

INCLUDE(FindThreads)
FIND_PACKAGE(Threads)

add_definitions(-DGTEST_ENABLED)

set(TARGET_TEST wmtest)
set(GTEST_ROOT /home/mitsunari/test/googletest/googletest)

include_directories(${GTEST_ROOT}/include/)

link_directories(${GTEST_ROOT}/build/)
add_executable(${TARGET_TEST}
  test.cpp
  wm_client.cpp
  wm_error.cpp
  applist.cpp
  request.cpp
)

target_include_directories(${TARGET_TEST}
    PRIVATE
        ${CMAKE_THREAD_LIBS_INIT}
        ${AFB_INCLUDE_DIRS}
        ${GT_INCLUDE_DIRS}
        ../include
        ../src)

target_link_libraries(${TARGET_TEST}
    PRIVATE
    ${AFB_LIBRARIES}
    ${GT_LIBRARIES}
    pthread
)

set_target_properties(${TARGET_TEST}
    PROPERTIES
    # INTERPROCEDURAL_OPTIMIZATION ON

        CXX_EXTENSIONS OFF
        CXX_STANDARD 14
        CXX_STANDARD_REQUIRED ON

        C_EXTENSIONS OFF
        C_STANDARD 99
        C_STANDARD_REQUIRED ON
)

#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
cmake_minimum_required(VERSION 3.15)
project(francaidl-generator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)
include(CTest)
cmake_policy(SET CMP0054 NEW)

add_compile_options("-D_SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR})

if(FRANCAIDL_SOURCE_DIR)
    add_subdirectory(${FRANCAIDL_SOURCE_DIR} ${PROJECT_BINARY_DIR}/libfrancaidl-build)
else()
    find_package(libfrancaidl CONFIG REQUIRED)
endif()

execute_process(
    COMMAND git rev-parse --short HEAD
    OUTPUT_VARIABLE COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
add_definitions(-DCOMMIT_HASH="${COMMIT_HASH}")
message(STATUS "COMMIT_HASH: ${COMMIT_HASH}")

add_subdirectory(src/generator)
add_subdirectory(src/capicxx-core-tools)
add_subdirectory(src/someipTools)
add_subdirectory(src/application)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)
    add_subdirectory(test)
endif()

install(FILES LICENSE NOTICE LICENSE-MPL-2.0 README.md
    DESTINATION bin/idl-tools/bin)
install(DIRECTORY plugin/org.genivi.commonapi.core
    DESTINATION bin/idl-tools/plugin)
install(DIRECTORY plugin/org.genivi.commonapi.someip
    DESTINATION bin/idl-tools/plugin)

#
# Copyright 2021 The Abseil Authors.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

# Most widely used distributions have cmake 3.5 or greater available as of March
# 2019.  A notable exception is RHEL-7 (CentOS7).  You can install a current
# version of CMake by first installing Extra Packages for Enterprise Linux
# (https://fedoraproject.org/wiki/EPEL#Extra_Packages_for_Enterprise_Linux_.28EPEL.29)
# and then issuing `yum install cmake3` on the command line.
cmake_minimum_required(VERSION 3.5)

project(absl-shared-bazel LANGUAGES CXX)

set(ABSEIL_INCLUDE_DIR "../abseil-cpp/install/include" CACHE PATH "abseil Include Directory")
set(ABSEIL_LIB_DIR "../abseil-cpp/install/lib" CACHE PATH "abseil Library Directory")

install(DIRECTORY "bazel/" DESTINATION ".")
install(DIRECTORY "${ABSEIL_INCLUDE_DIR}/" DESTINATION ".")
install(DIRECTORY "${ABSEIL_LIB_DIR}/" DESTINATION "lib")

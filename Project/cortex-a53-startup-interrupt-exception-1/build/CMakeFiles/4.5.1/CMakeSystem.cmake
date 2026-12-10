set(CMAKE_HOST_SYSTEM "Windows-10.0.26300")
set(CMAKE_HOST_SYSTEM_NAME "Windows")
set(CMAKE_HOST_SYSTEM_VERSION "10.0.26300")
set(CMAKE_HOST_SYSTEM_PROCESSOR "AMD64")

set(_CMAKE_INPUT_TOOLCHAIN_FILE [==[toolchain-aarch64.cmake]==])
set(_CMAKE_SYSTEM_TOOLCHAIN_FILE "C:/Note/Project/assignment-9-vivekgit84/Project/cortex-a53-startup-exception-phase2/toolchain-aarch64.cmake")
include("${_CMAKE_SYSTEM_TOOLCHAIN_FILE}")

set(CMAKE_SYSTEM "Generic")
set(CMAKE_SYSTEM_NAME "Generic")
set(CMAKE_SYSTEM_VERSION "")
set(CMAKE_SYSTEM_PROCESSOR "aarch64")

set(CMAKE_CROSSCOMPILING "TRUE")

set(CMAKE_SYSTEM_LOADED 1)

cmake_minimum_required(VERSION 3.6)
project(voip_core)

set(CMAKE_C_STANDARD 11)

# 建立 shared lib
add_library(voip_core SHARED voip_core.c)

# link 到 Android log（方便 native 用）
find_library(log-lib log)
target_link_libraries(voip_core ${log-lib})

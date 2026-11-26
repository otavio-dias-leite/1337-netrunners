cmake_minimum_required(VERSION 3.16)
project(1337_Netrunners C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
find_package(raylib REQUIRED)
add_executable(netrunners src/main.c src/game.c src/ui.c)
target_include_directories(netrunners PRIVATE include)
target_link_libraries(netrunners PRIVATE raylib)
if(EMSCRIPTEN)
  set_target_properties(netrunners PROPERTIES SUFFIX ".html")
  target_compile_options(netrunners PRIVATE -Os)
  target_link_options(netrunners PRIVATE
    "-sUSE_GLFW=3" "-sASYNCIFY" "-sALLOW_MEMORY_GROWTH=1"
    "-sMIN_WEBGL_VERSION=2" "-sMAX_WEBGL_VERSION=2"
    "--shell-file=${CMAKE_SOURCE_DIR}/web/shell.html")
endif()

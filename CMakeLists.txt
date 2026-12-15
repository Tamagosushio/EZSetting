cmake_minimum_required (VERSION 3.22)

project(ezsetting
  LANGUAGES CXX
  VERSION 1.0.1
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/arthursonzogni/ftxui.git
  GIT_TAG        v6.1.9
  GIT_PROGRESS   TRUE
  GIT_SHALLOW    TRUE
  EXCLUDE_FROM_ALL
)
FetchContent_Declare(fifo_map
  GIT_REPOSITORY https://github.com/nlohmann/fifo_map.git
  GIT_TAG        master
  EXCLUDE_FROM_ALL
)
FetchContent_Declare(json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(ftxui json fifo_map)

add_library(ezsetting_core STATIC
  src/history_manager.cpp
  src/json_document.cpp
)
target_include_directories(ezsetting_core PUBLIC src)
target_include_directories(ezsetting_core SYSTEM PUBLIC ${fifo_map_SOURCE_DIR}/src)
target_link_libraries(ezsetting_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(ezsetting
  src/main.cpp
  src/json_editor.cpp
  src/breadcrumbs.cpp
)
target_link_libraries(ezsetting
  PRIVATE ezsetting_core
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)

if(MSVC)
  target_compile_options(ezsetting_core PRIVATE /W4 /utf-8)
  target_compile_options(ezsetting PRIVATE /W4 /utf-8)
else()
  target_compile_options(ezsetting_core PRIVATE -Wall -Wextra -Wpedantic)
  target_compile_options(ezsetting PRIVATE -Wall -Wextra -Wpedantic)
endif()

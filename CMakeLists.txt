cmake_minimum_required(VERSION 3.20)

project(todolist LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

if(WIN32)
    list(APPEND CMAKE_PREFIX_PATH "C:/FLTK_install")
endif()

find_package(FLTK CONFIG QUIET)
if(NOT TARGET fltk::fltk OR NOT TARGET fltk::images)
    # Некоторые установки предоставляют только заголовки и библиотеки FLTK.
    set(FLTK_SKIP_OPENGL TRUE)
    set(FLTK_SKIP_FORMS TRUE)
    set(FLTK_SKIP_FLUID TRUE)
    find_package(FLTK MODULE REQUIRED)
endif()

set(TARGET "todolist")

add_executable(
    ${TARGET}
    src/main.cpp
    
    src/Graph_lib/Graph.cpp
    src/Graph_lib/GUI.cpp
    src/Graph_lib/Window.cpp
    src/Graph_lib/Gui_extensions.cpp

    src/day.cpp
    src/main_screen.cpp
    src/gui_storage.cpp
    src/dead_graph.cpp
    src/graphmonth.cpp

    src/backend/storage.cpp
    src/backend/Note.cpp
    src/backend/Task.cpp
    src/backend/date.cpp
    src/backend/deadlines.cpp
)

# target_include_directories для ваших исходников Graph_lib оставляем
target_include_directories(${TARGET} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

if(TARGET fltk::fltk AND TARGET fltk::images)
    target_link_libraries(${TARGET} PRIVATE fltk::fltk fltk::images)
else()
    target_include_directories(${TARGET} PRIVATE ${FLTK_INCLUDE_DIR})
    target_link_libraries(${TARGET} PRIVATE ${FLTK_LIBRARIES})
endif()

# Копирование ресурсов. Учтите: этот блок копирует ВСЁ содержимое
# исходной папки (включая .cpp, .h, CMakeLists.txt) в build-папку.
# Если нужны только ресурсы (картинки, шрифты) — укажите конкретную подпапку,
# например ${PROJECT_SOURCE_DIR}/resources

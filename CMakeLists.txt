cmake_minimum_required(VERSION 3.16)

set(EXTRA_COMPONENT_DIRS
        "./apps/main_app/tasks"
        "./modules/spi"
        "./modules/uart"
        "./modules/wifi"
        "./modules/utils"
        "./modules/i2c"
        "./apps/${APP_NAME}")

if(NOT DEFINED APP_NAME)
    set(APP_NAME "main_app")
endif()

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(${APP_NAME})

message(STATUS "ESP-IDF project root: ${CMAKE_CURRENT_LIST_DIR}")
message(STATUS "Selected app (APP_NAME) = ${APP_NAME}")

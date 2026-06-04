cmake_minimum_required(VERSION 3.10)
project(solar_system)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(renderer)

set(APP_TARGET app)
set(APP_DIR ${APP_TARGET})
file(GLOB_RECURSE APP_SRC
        ${APP_DIR}/*.cpp
        ${APP_DIR}/*.h
)

add_executable(${APP_TARGET}
        ${APP_SRC}
)

target_link_libraries(${APP_TARGET} renderer)

add_custom_command(
        TARGET ${APP_TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/${APP_DIR}/res
        $<TARGET_FILE_DIR:${APP_TARGET}>/res
)
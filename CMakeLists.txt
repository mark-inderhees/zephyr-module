cmake_minimum_required(VERSION 3.20.0)

# Add library include directories to syscall parsing
list(APPEND SYSCALL_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(SYSCALL_INCLUDE_DIRS ${SYSCALL_INCLUDE_DIRS} PARENT_SCOPE)

zephyr_library()
zephyr_include_directories(include)
zephyr_library_sources(src/hello_world_module.c)
zephyr_library_sources(src/hello_driver.c)

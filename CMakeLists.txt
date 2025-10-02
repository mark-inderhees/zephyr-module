cmake_minimum_required(VERSION 3.20.0)

zephyr_library()

zephyr_include_directories(include)
zephyr_library_sources(src/hello_world_module.c)

# Add the new driver subdirectory
add_subdirectory(drivers/hello_driver)

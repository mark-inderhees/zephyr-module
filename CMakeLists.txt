cmake_minimum_required(VERSION 3.20.0)

# Define the project as a Zephyr library
zephyr_library()

# Include the headers from the module's 'include' directory
zephyr_include_directories(include)

# Add the source files to the library
zephyr_library_sources(src/hello_world_module.c)

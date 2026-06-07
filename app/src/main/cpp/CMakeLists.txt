# Minimum CMake version required for Android NDK builds
cmake_minimum_required(VERSION 3.22.1)

# Project name - this becomes the library name
project("lab23_nativecalculator")

# Create shared library (.so file)
# This library will contain both computation AND security functions
add_library(${CMAKE_PROJECT_NAME} SHARED
        # Single source file containing all native code
        native-lib.cpp)

# Link with Android system libraries
# android: general Android native APIs
# log: Android logging system for Logcat
target_link_libraries(${CMAKE_PROJECT_NAME}
        android
        log)
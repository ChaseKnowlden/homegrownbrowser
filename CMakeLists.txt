cmake_minimum_required(VERSION 3.16)
project(HomegrownBrowser)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

# Include directories
include_directories(${PROJECT_SOURCE_DIR})
include_directories(${PROJECT_SOURCE_DIR}/browser)

# Source files
set(SOURCES
    main.cpp
    browser/browser_window.cpp
    browser/rendering_engine.cpp
    browser/network_manager.cpp
)

# Header files with Q_OBJECT
set(HEADERS
    browser/browser_window.h
)

# Create executable
add_executable(homegrownbrowser ${SOURCES} ${HEADERS})

# Link Qt6 libraries
target_link_libraries(homegrownbrowser 
    Qt6::Widgets
    Qt6::Network
)

# Optional: Add libcurl for more robust HTTP support
# find_package(CURL REQUIRED)
# target_link_libraries(homegrownbrowser CURL::libcurl)

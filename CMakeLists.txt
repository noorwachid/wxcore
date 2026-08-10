cmake_minimum_required(VERSION 3.15)

# Project name and language
project(wxcore)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
	source/WxCore/Assert.cpp
	source/WxCore/Conv.cpp
	source/WxCore/Hash.cpp
	source/WxCore/String.cpp
	source/WxCore/UTF8.cpp
)

add_library(wxcore STATIC ${SOURCES})

target_include_directories(wxcore
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/source
)



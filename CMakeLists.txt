cmake_minimum_required(VERSION 3.15)

# Project name and language
project(wxcore)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
	source/wx/core/assert.cpp
	source/wx/core/conv.cpp
	source/wx/core/hash.cpp
	source/wx/core/string.cpp
	source/wx/core/utf8.cpp
)

add_library(wxcore STATIC ${SOURCES})

target_include_directories(wxcore
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/source
)



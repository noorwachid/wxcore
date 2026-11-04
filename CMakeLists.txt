cmake_minimum_required(VERSION 3.15)

# Project name and language
project(wxcore)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
	source/wx/core/Assert.cpp
	source/wx/core/Conv.cpp
	source/wx/core/Hash.cpp
	source/wx/core/Utf8.cpp
	source/wx/core/String.cpp
	source/wx/core/Formatter.cpp
	source/wx/core/Printer.cpp
)

add_library(wxcore STATIC ${SOURCES})

target_include_directories(wxcore
	PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/source
)



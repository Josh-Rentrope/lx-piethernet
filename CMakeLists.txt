cmake_minimum_required(VERSION 2.8)
PROJECT( piEther CXX )
set(CUDA_USE_STATIC_CUDA_RUNTIME OFF)

# Setup Compiler Flags
include(CheckCXXCompilerFlag)
CHECK_CXX_COMPILER_FLAG("-std=c++11" COMPILER_SUPPORTS_CXX11)
CHECK_CXX_COMPILER_FLAG("-std=c++0x" COMPILER_SUPPORTS_CXX0X)
if(COMPILER_SUPPORTS_CXX11)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
elseif(COMPILER_SUPPORTS_CXX0X)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++0x")
else()
message(STATUS "The compiler ${CMAKE_CXX_COMPILER} has no C++11 support. Please use a different C++ compiler.")
endif()

# OpenCV
find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )

# Threading
find_package(Threads)

# Sender
add_executable( lx1-b src/sender.cpp src/functions.h)
target_link_libraries( lx1-b ${OpenCV_LIBS} )
target_link_libraries( lx1-b ${CMAKE_THREAD_LIBS_INIT} )

# Reciever
add_executable( remote_viewer src/receiver.cpp src/functions.h)
target_link_libraries( remote_viewer ${OpenCV_LIBS} )
target_link_libraries( remote_viewer ${CMAKE_THREAD_LIBS_INIT} )

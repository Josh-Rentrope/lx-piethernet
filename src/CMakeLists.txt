#find_library(MGL mgl PATHS /usr/local/lib)

ADD_EXECUTABLE( piEther main.cpp functions.h)
TARGET_LINK_LIBRARIES( piEther ${OpenCV_LIBS} )
#target_link_libraries( piEther ${MGL})
target_link_libraries( piEther ${CMAKE_THREAD_LIBS_INIT} )

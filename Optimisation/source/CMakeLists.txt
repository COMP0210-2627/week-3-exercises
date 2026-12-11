add_executable(ORBIT orbit.cpp timer.cpp planet.cpp)
target_include_directories(ORBIT PUBLIC ${CMAKE_SOURCE_DIR}/include)
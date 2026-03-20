set(PROJECT_NAME message_pack)

project(${PROJECT_NAME})
cmake_minimum_required(VERSION 3.20 FATAL_ERROR)

set(CMAKE_CXX_STANDARD 23) # Set the C++ standard (optional, adjust as needed)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE) # Ensure the specified C++ standard is used

set(SOURCES 
    main.cpp
)

set(HEADERS 
    # protocol.h
    # messages.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

add_subdirectory(messages)

target_link_libraries(${PROJECT_NAME} PUBLIC messages)


set(SOURCES 
    # main.cpp
)

set(HEADERS 
    protocol.h
    messages.h
)

add_library(messages INTERFACE ${SOURCES} ${HEADERS})
target_include_directories(messages INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})



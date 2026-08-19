cmake_minimum_required(VERSION 3.10)
project(OnlineExamSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include directories
include_directories(include)

# Sources list
set(SOURCES
    src/main.cpp
    src/Database.cpp
    src/UIHelper.cpp
    src/AuthManager.cpp
    src/AntiCheating.cpp
    src/ExamManager.cpp
)

# Header list for IDE visibility
set(HEADERS
    include/Models.h
    include/Database.h
    include/UIHelper.h
    include/AuthManager.h
    include/AntiCheating.h
    include/ExamManager.h
)

# Add Executable
add_executable(OnlineExamSystem ${SOURCES} ${HEADERS})

# For Windows build, make sure we link kernel32 and user32 for window focus check
if(WIN32)
    target_link_libraries(OnlineExamSystem PRIVATE user32 kernel32)
endif()

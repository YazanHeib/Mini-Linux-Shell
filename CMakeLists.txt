cmake_minimum_required(VERSION 3.15)
project(MyShell)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_executable(MyShellApp "")


target_include_directories(MyShellApp PRIVATE ${CMAKE_CURRENT_LIST_DIR}/MyShell/include)


target_sources(MyShellApp PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/main.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/Shell.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/Command.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/CmdExecut.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/MyHistory.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/MyJobs.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/Job.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/PipedCmdExecut.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyShell/src/MyRedirection.cpp
)

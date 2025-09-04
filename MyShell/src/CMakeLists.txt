target_sources(MyShell PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/main.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Shell.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Command.cpp
    ${CMAKE_CURRENT_LIST_DIR}/CmdExecut.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyHistory.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyJobs.cpp
    ${CMAKE_CURRENT_LIST_DIR}/Job.cpp
    ${CMAKE_CURRENT_LIST_DIR}/MyRedirection.cpp
    ${CMAKE_CURRENT_LIST_DIR}/PipedCmdExecut.cpp
)
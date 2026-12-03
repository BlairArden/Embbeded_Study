add_executable(Task_3 main.cpp
        workflow.cpp
        workflow.h
        CONSTRAIN.cpp
        CONSTRAIN.h
        Worker.cpp
        Worker.h
        Boss.cpp
        Boss.h
        Employee.cpp
        Employee.h
        Manager.cpp
        Manager.h
)
target_compile_definitions(Task_3 PRIVATE
        "TASK_3_DIRECTORY=\"${CMAKE_CURRENT_SOURCE_DIR}/outputs/\""
)
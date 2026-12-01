add_executable(Task_2 main.cpp
        Candidate.cpp
        Candidate.h
        CONSTRAIN.cpp
        CONSTRAIN.h
        file_io.h
        workflow.cpp
        workflow.h
        sequence_util.h
)
target_compile_definitions(Task_2 PRIVATE
        "TASK_2_OUTPUT_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}\""
)
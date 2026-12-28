# Renders once without threads, then ten times with them. Every image has to match
execute_process(COMMAND ${PLAIN} plain.bmp COMMAND_ERROR_IS_FATAL ANY)
foreach(i RANGE 1 10)
    execute_process(COMMAND ${THREADED} threaded.bmp COMMAND_ERROR_IS_FATAL ANY)
    execute_process(COMMAND ${CMAKE_COMMAND} -E compare_files plain.bmp threaded.bmp RESULT_VARIABLE differs)
    if(differs)
        message(FATAL_ERROR "Run ${i} with threads gave a different image")
    endif()
endforeach()

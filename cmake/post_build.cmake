
if(NOT DEFINED ROOT_SRC OR NOT DEFINED DEST_DIR)
    message(FATAL_ERROR "post_build.cmake: не заданы ROOT_SRC и/или DEST_DIR")
endif()

set(root_dest "${DEST_DIR}/root_install")
find_program(ROBOCOPY_EXECUTABLE robocopy)
if(ROBOCOPY_EXECUTABLE)
    execute_process(
        COMMAND "${ROBOCOPY_EXECUTABLE}" "${ROOT_SRC}" "${root_dest}"
                /E                       # копировать подкаталоги, включая пустые
                /XD ".git"               # НЕ копировать вложенный git-репозиторий
                /NFL /NDL /NJH /NJS /NP  # тихий вывод, без прогресса
                /R:1 /W:1                # не зависать на заблокированных файлах
        RESULT_VARIABLE robocopy_result
        OUTPUT_QUIET
        ERROR_QUIET
    )
    if(robocopy_result GREATER 7)
        message(FATAL_ERROR "robocopy завершился с кодом ${robocopy_result}")
    endif()
    message(STATUS "root_install синхронизирован (robocopy, код ${robocopy_result})")
else()
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy_directory "${ROOT_SRC}" "${root_dest}"
        RESULT_VARIABLE copy_result
        OUTPUT_QUIET
    )
    if(NOT copy_result EQUAL 0)
        message(FATAL_ERROR "copy_directory завершился с кодом ${copy_result}")
    endif()
endif()

if(DEFINED SCINTILLA_DLL AND EXISTS "${SCINTILLA_DLL}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${SCINTILLA_DLL}" "${DEST_DIR}"
        RESULT_VARIABLE dll_result
        OUTPUT_QUIET
    )
    if(NOT dll_result EQUAL 0)
        message(WARNING "Не удалось скопировать scintilla-qt-edit.dll (код ${dll_result})")
    endif()
endif()

set(NETMANAGER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Models/Lib/NetManager")
foreach(DLL_NAME libcrypto-3-x64.dll zlib1.dll libssl-3-x64.dll)
    set(DLL_PATH "${NETMANAGER_DIR}/${DLL_NAME}")
    if(EXISTS "${DLL_PATH}")
        execute_process(
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${DLL_PATH}" "${DEST_DIR}"
            RESULT_VARIABLE dll_result
            OUTPUT_QUIET
        )
    endif()
endforeach()
if(EXISTS "${NETMANAGER_DIR}/libcrypto-3-x64.dll")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${NETMANAGER_DIR}/libcrypto-3-x64.dll" "${DEST_DIR}"
        RESULT_VARIABLE dll_result
        OUTPUT_QUIET
    )
endif()

if(DEFINED WINDEPLOYQT AND WINDEPLOYQT AND NOT EXISTS "${DEST_DIR}/Qt6Core.dll")
    message(STATUS "Qt-рантайм не найден рядом с exe — запускаю windeployqt")
    execute_process(
        COMMAND "${WINDEPLOYQT}" --no-compiler-runtime "${TARGET_FILE}"
        RESULT_VARIABLE deploy_result
        WORKING_DIRECTORY "${DEST_DIR}"
    )
    if(NOT deploy_result EQUAL 0)
        message(WARNING "windeployqt вернул код ${deploy_result}")
    endif()
endif()

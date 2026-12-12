if(CONFIG STREQUAL "Profile")
	execute_process(
		COMMAND ${CMAKE_COMMAND} -E copy_if_different "${SRC}" "${DST}"
		COMMAND_ERROR_IS_FATAL ANY
	)
endif()

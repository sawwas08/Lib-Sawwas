target_sources(
	libsawwas	#target
	PRIVATE		#visibility
	"${CMAKE_CURRENT_SOURCE_DIR}/global.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/global.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/main.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/main.h"
)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/log-util")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/types")
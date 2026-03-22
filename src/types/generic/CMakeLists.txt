target_sources(
	libsawwas	#target
	PRIVATE		#visibility
	"${CMAKE_CURRENT_SOURCE_DIR}/lookup-table.h"
)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/template")
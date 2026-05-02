
file(GLOB TEST_SOURCES 
	unit/*.c
	rand.c
	main.c
)

add_executable(0xtest
  ${TEST_SOURCES}
)
target_include_directories(0xtest PUBLIC .)
target_compile_definitions(0xtest PRIVATE TARGET_0XTEST)
target_link_libraries(0xtest PUBLIC 0xc)

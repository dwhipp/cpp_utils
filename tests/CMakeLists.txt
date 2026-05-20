include(GoogleTest)

file(GLOB SUBDIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *)
list(APPEND SUBDIRS ".")

foreach(DIR ${SUBDIRS})
  if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${DIR})

    if(DIR STREQUAL ".")
      file(GLOB TEST_FILES CONFIGURE_DEPENDS "*_test.cpp")
      set(EXE_NAME "test_${MY_MODULE}")
    else()
      file(GLOB_RECURSE TEST_FILES CONFIGURE_DEPENDS "${DIR}/*_test.cpp")
      set(EXE_NAME "test_${MY_MODULE}_${DIR}")
    endif()

    if(TEST_FILES)
      add_executable(${EXE_NAME} ${TEST_FILES})
      target_link_libraries(${EXE_NAME} PRIVATE ${MY_MODULE} gmock_main)
      gtest_discover_tests(${EXE_NAME})
    endif()     
  
  endif()
endforeach()
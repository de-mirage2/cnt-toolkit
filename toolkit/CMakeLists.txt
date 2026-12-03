add_library(cnt_toolkit
  src/Toolkit.cpp
)

target_include_directories(cnt_toolkit PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(BUILD_TESTING)
  file( GLOB TOOLKIT_TESTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
  add_executable(toolkit_tests "${TOOLKIT_TESTS}")

  target_link_libraries(toolkit_tests PRIVATE
    cnt_toolkit
    GTest::gtest_main
  )

  gtest_discover_tests(toolkit_tests)
endif()

if(MSVC)
  target_compile_options(cnt_toolkit PRIVATE /W4 /permissive-)
else()
  target_compile_options(cnt_toolkit PRIVATE -Wall -Wextra -Wpedantic)
endif()

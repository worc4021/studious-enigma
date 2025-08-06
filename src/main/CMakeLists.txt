add_executable(main main.cpp)
target_link_libraries(main)


find_package(Matlab REQUIRED)

include(FetchContent)

FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG        11.2.0
  EXCLUDE_FROM_ALL
  )
FetchContent_MakeAvailable(fmt)

include($ENV{CMAKE_INSTALL_PREFIX}/cmake/MexUtilities.cmake)

matlab_add_mex(NAME tester SRC mex.cpp LINK_TO MexUtilities::MexUtilities R2018a)

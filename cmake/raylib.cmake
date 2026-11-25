include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 6.2
  GIT_SHALLOW TRUE
  SYSTEM
)
FetchContent_MakeAvailable(raylib)

set_target_properties(raylib PROPERTIES COMPILE_WARNING_AS_ERROR OFF)
if(TARGET glfw)
    set_target_properties(glfw PROPERTIES COMPILE_WARNING_AS_ERROR OFF)
endif()

# Configuration de CMake pour TP C++ Moderne esimed
cmake_minimum_required(VERSION 3.29)

# Nom du projet et de l'exécutable généré
project(CarrotRide)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
message("CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
# Forcer l'utilisation de C++ 23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Tout doit être parfait
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)
# Ne pas utiliser les extensions de CMake
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    set(USE_STATIC_MSVC_RUNTIME_LIBRARY OFF)
endif()

# Pour "import std"
include(cmake/std.cmake)
include(cmake/compile_options.cmake)
include(cmake/raylib.cmake)

# Répertoire contenant les sources des exercices
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
# Répertoire contenant les sources des tests unitaires
set(TESTS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tests)

# Découvrir les sources et relancer CMake lors de leur ajout ou suppression
# Note : en cas d'ajout de sous répertoire, mettre ci-dessous
file(GLOB SRC_FILES CONFIGURE_DEPENDS
        "${SRC_DIR}/*.cpp"
        "${SRC_DIR}/core/*.cpp"
        "${SRC_DIR}/core/menu/*.cpp"
        "${SRC_DIR}/core/level/*.cpp"
        "${SRC_DIR}/core/obstacles/*.cpp"
        "${SRC_DIR}/core/boss/*.cpp"
        "${SRC_DIR}/platform/*.cpp"
        "${SRC_DIR}/view/*.cpp"
        "${SRC_DIR}/view/ui/*.cpp"
)
file(GLOB MODULE_FILES CONFIGURE_DEPENDS
        "${SRC_DIR}/*.ixx"
        "${SRC_DIR}/core/*.ixx"
        "${SRC_DIR}/core/menu/*.ixx"
        "${SRC_DIR}/core/level/*.ixx"
        "${SRC_DIR}/core/obstacles/*.ixx"
        "${SRC_DIR}/core/boss/*.ixx"
        "${SRC_DIR}/platform/*.ixx"
        "${SRC_DIR}/view/*.ixx"
        "${SRC_DIR}/view/ui/*.ixx"
)
file(GLOB TEST_FILES CONFIGURE_DEPENDS
        "${TESTS_DIR}/*.cpp"
)

# Les tests utilisent le main fourni par Catch2
set(TEST_SRC_FILES ${SRC_FILES} ${TEST_FILES})
list(FILTER TEST_SRC_FILES EXCLUDE REGEX "(^|/)main\\.cpp$")

# Exécutable principal
add_executable(${PROJECT_NAME} ${SRC_FILES})
target_sources(${PROJECT_NAME}
        PUBLIC
        FILE_SET CXX_MODULES
        FILES
        ${MODULE_FILES}
)
compile_options(${PROJECT_NAME})
target_link_libraries(${PROJECT_NAME} raylib)

add_custom_target(assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
        VERBATIM
)
add_dependencies(${PROJECT_NAME} assets)

# Exécutable et liste des fichiers sources des tests unitaires
add_executable(tests ${TEST_SRC_FILES})
target_sources(tests
        PUBLIC
        FILE_SET CXX_MODULES
        FILES
        ${MODULE_FILES}
)

# bibliothèque pour les tests unitaires
include(cmake/catch2.cmake)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain std-cxx-modules raylib)
add_dependencies(tests assets)
include(CTest)
include(Catch)
catch_discover_tests(tests)


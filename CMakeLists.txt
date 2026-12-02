cmake_minimum_required(VERSION 4.0)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "Minimum policy version for all subprojects")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_library(common INTERFACE)
target_compile_features(common INTERFACE cxx_std_17)
target_compile_options(common INTERFACE
  $<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>: -Wall>
  $<$<CXX_COMPILER_ID:MSVC>: /W4>
)


# DoukutsuClone
add_executable(Tappa01 Cartella-Tappa01/doukutsu.cpp Cartella-Tappa01/movement.cpp Cartella-Tappa01/textures.cpp Cartella-Tappa01/entity.cpp)
target_link_libraries(Tappa01 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(Tappa02 Cartella-Tappa02/doukutsu.cpp Cartella-Tappa02/movement.cpp Cartella-Tappa02/textures.cpp Cartella-Tappa02/entity.cpp Cartella-Tappa02/bullet.cpp
  Cartella-Tappa02/sound.cpp)
target_link_libraries(Tappa02 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(Tappa03 Cartella-Tappa03/doukutsu.cpp Cartella-Tappa03/movement.cpp Cartella-Tappa03/textures.cpp Cartella-Tappa03/entity.cpp Cartella-Tappa03/bullet.cpp
  Cartella-Tappa03/sound.cpp Cartella-Tappa03/tiles.cpp)
target_link_libraries(Tappa03 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(Tappa04 Cartella-Tappa04/doukutsu.cpp Cartella-Tappa04/movement.cpp Cartella-Tappa04/textures.cpp Cartella-Tappa04/entity.cpp Cartella-Tappa04/bullet.cpp
  Cartella-Tappa04/sound.cpp Cartella-Tappa04/tiles.cpp)
target_link_libraries(Tappa04 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(Tappa05 Cartella-Tappa05/doukutsu.cpp Cartella-Tappa05/movement.cpp Cartella-Tappa05/textures.cpp Cartella-Tappa05/entity.cpp Cartella-Tappa05/bullet.cpp
  Cartella-Tappa05/sound.cpp Cartella-Tappa05/tiles.cpp)
target_link_libraries(Tappa05 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(Tappa06 Cartella-Tappa06/doukutsu.cpp Cartella-Tappa06/movement.cpp Cartella-Tappa06/textures.cpp Cartella-Tappa06/entity.cpp Cartella-Tappa06/bullet.cpp
  Cartella-Tappa06/sound.cpp Cartella-Tappa06/tiles.cpp)
target_link_libraries(Tappa06 PRIVATE SFML::Graphics SFML::Audio common)

add_executable(Tappa07 Cartella-Tappa07/doukutsu.cpp Cartella-Tappa07/movement.cpp Cartella-Tappa07/textures.cpp Cartella-Tappa07/entity.cpp Cartella-Tappa07/bullet.cpp
  Cartella-Tappa07/sound.cpp Cartella-Tappa07/tiles.cpp)
target_link_libraries(Tappa07 PRIVATE SFML::Graphics SFML::Audio common)
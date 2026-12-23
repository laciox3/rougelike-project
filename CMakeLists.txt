cmake_minimum_required(VERSION 3.24)
project(rougelike)

set(CMAKE_CXX_STANDARD 26)

include(FetchContent)

set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.2
)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

add_executable(rougelike main.cpp
    src/core/Game.cpp
    src/world/Room.cpp
    src/ui/RoomRenderer.cpp
    src/world/DungeonFloor.cpp
    src/entities/Character.cpp
    src/entities/Hero.cpp
    src/entities/Enemy.cpp
    src/entities/Enemies.cpp
    src/core/CombatSystem.cpp
    src/ui/CombatRenderer.cpp
    src/ui/ItemSwapRenderer.cpp
    src/ui/HudRenderer.cpp
    src/items/Abilities.cpp
    src/items/Consumables.cpp
    src/items/Inventory.cpp
    src/items/Relic.cpp
    src/items/AbilityScroll.cpp
    src/items/RandomLootFactory.cpp
    src/core/AssetManager.cpp
)

target_include_directories(rougelike PRIVATE include)

target_link_libraries(rougelike PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)

enable_testing()

add_executable(rougelike_tests
    tests/WorldTests.cpp
    tests/EntityTests.cpp
    tests/CombatTests.cpp
    tests/AbilityTests.cpp
    tests/ItemTests.cpp
    src/world/Room.cpp
    src/world/DungeonFloor.cpp
    src/entities/Character.cpp
    src/entities/Hero.cpp
    src/entities/Enemy.cpp
    src/entities/Enemies.cpp
    src/core/CombatSystem.cpp
    src/items/Abilities.cpp
    src/items/Consumables.cpp
    src/items/Inventory.cpp
    src/items/Relic.cpp
    src/items/AbilityScroll.cpp
    src/items/RandomLootFactory.cpp
)

target_include_directories(rougelike_tests PRIVATE include)

target_link_libraries(rougelike_tests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(rougelike_tests)

add_custom_command(TARGET rougelike POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:rougelike>/assets)
cmake_minimum_required(VERSION 3.16)
project(05_TKB_Scheduler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tkb_core
    src/models.cpp
    src/data_loader.cpp
    src/validator.cpp
)
target_include_directories(tkb_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(tkb_app
    src/greedy_scheduler.cpp
    src/display_and_report.cpp
    src/backtracking_scheduler.cpp
    src/improved_scheduler.cpp
    src/benchmark.cpp
    src/main.cpp
)
target_link_libraries(tkb_app PRIVATE tkb_core)

add_executable(test_loader_validator tests/test_loader_validator.cpp)
target_link_libraries(test_loader_validator PRIVATE tkb_core)

add_executable(test_greedy src/greedy_scheduler.cpp tests/test_greedy.cpp)
target_link_libraries(test_greedy PRIVATE tkb_core)

add_executable(test_backtracking src/backtracking_scheduler.cpp tests/test_backtracking.cpp)
target_link_libraries(test_backtracking PRIVATE tkb_core)

add_executable(test_improved src/improved_scheduler.cpp tests/test_improved.cpp)
target_link_libraries(test_improved PRIVATE tkb_core)

enable_testing()
add_test(NAME LoaderAndValidatorTests COMMAND test_loader_validator WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME GreedyTests             COMMAND test_greedy           WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME BacktrackingTests       COMMAND test_backtracking     WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
add_test(NAME ImprovedTests           COMMAND test_improved         WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

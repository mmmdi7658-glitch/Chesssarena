cmake_minimum_required(VERSION 3.22)
project(chessarena_native_tests LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_library(chessarena_core STATIC
    app/src/main/cpp/src/chess.cpp
    app/src/main/cpp/src/network.cpp
    app/src/main/cpp/src/mcts.cpp
    app/src/main/cpp/src/trainer.cpp
    app/src/main/cpp/src/eval.cpp
    app/src/main/cpp/src/search.cpp
)
target_include_directories(chessarena_core PUBLIC app/src/main/cpp/include)
target_compile_options(chessarena_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
add_executable(chessarena_native_tests app/src/main/cpp/tests/perft_test.cpp)
target_link_libraries(chessarena_native_tests PRIVATE chessarena_core)
enable_testing()
add_test(NAME chessarena_native_tests COMMAND chessarena_native_tests)
# Keep test assertions active even when the suite is compiled with Release optimizations.
target_compile_options(chessarena_native_tests PRIVATE -UNDEBUG)

# Classic engine: search tests + stand-alone UCI executable (for Arena / Cute Chess / lichess-bot).
add_executable(chessarena_search_tests app/src/main/cpp/tests/search_test.cpp)
target_link_libraries(chessarena_search_tests PRIVATE chessarena_core)
target_compile_options(chessarena_search_tests PRIVATE -UNDEBUG)
add_test(NAME chessarena_search_tests COMMAND chessarena_search_tests)
find_package(Threads REQUIRED)
add_executable(chessarena-uci app/src/main/cpp/src/uci_main.cpp)
target_link_libraries(chessarena-uci PRIVATE chessarena_core Threads::Threads)

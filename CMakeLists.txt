cmake_minimum_required(VERSION 3.10)
project(ChessEngine)

set(CMAKE_CXX_STANDARD 17)

# This automatically finds and gathers all .cpp and .h files in your directory
file(GLOB SOURCES "*.cpp" "*.h")

add_executable(chess_engine ${SOURCES})
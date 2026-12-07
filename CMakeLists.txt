cmake_minimum_required(VERSION 4.2)
project(CIS_17A_Fall_2026)

set(CMAKE_CXX_STANDARD 26)
add_compile_definitions(rsize_t=size_t)

add_executable(CIS_17A_Fall_2026 Project/Project2/main.cpp
        Project/Project2/Array/Array.cpp
        Project/Project2/Coord/Coord.cpp
        Project/Project2/Board/Board.cpp
        Project/Project2/Piece/Piece.cpp
        Project/Project2/Player/Player.cpp
        Project/Project2/FileUtil/FilUtil.cpp
        Project/Project2/Screen/Screen.cpp
        Project/Project2/ASCII/ASCII.cpp
        Project/Project2/MoveCalculations/MoveCalculations.cpp
        Project/Project2/Piece/King/King.cpp
        Project/Project2/Piece/Queen/Queen.cpp
        Project/Project2/Piece/Bishop/Bishop.cpp
        Project/Project2/Piece/Knight/Knight.cpp
        Project/Project2/Piece/Pawn/Pawn.cpp
        Project/Project2/Piece/Rook/Rook.cpp)

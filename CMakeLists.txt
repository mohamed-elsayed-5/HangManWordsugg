cmake_minimum_required(VERSION 3.19)

project(Hangman1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Hangman1
    main.cpp
    trie.cpp
    trie.h
)

target_link_libraries(Hangman1 PRIVATE Qt6::Widgets)

add_custom_command(TARGET Hangman1 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/words.txt"
    "$<TARGET_FILE_DIR:Hangman1>/words.txt"
)
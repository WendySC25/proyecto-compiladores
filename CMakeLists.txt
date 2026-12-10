cmake_minimum_required(VERSION 3.10)
project(compilador_gatos C)

find_package(BISON REQUIRED)
find_package(FLEX REQUIRED)

BISON_TARGET(parser parser.y ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.c
             DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.h
             COMPILE_FLAGS "-Wall")

FLEX_TARGET(scanner scanner.l ${CMAKE_CURRENT_BINARY_DIR}/lex.yy.c)
ADD_FLEX_BISON_DEPENDENCY(scanner parser)

add_executable(catc
    main.c tokens.c semantica.c
    ${BISON_parser_OUTPUTS} ${FLEX_scanner_OUTPUTS})

foreach(t catc)
    target_include_directories(${t} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
endforeach()
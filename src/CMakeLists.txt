add_executable(sfc
    main.cpp
    cli/ArgParser.cpp
    io/FileReader.cpp
)

target_include_directories(sfc PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)
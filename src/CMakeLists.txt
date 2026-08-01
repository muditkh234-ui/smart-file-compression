add_executable(sfc
    main.cpp
)

target_include_directories(sfc PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

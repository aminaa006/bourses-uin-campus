add_library(uin_bourses STATIC
    src/montant.cpp
    src/attribution.cpp
    src/versement.cpp
)

target_include_directories(uin_bourses PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(uin_bourses PUBLIC
    uincampus_options
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/essais/essai_bourses.cpp")
    add_executable(essai_bourses essais/essai_bourses.cpp)
    target_link_libraries(essai_bourses PRIVATE uin_bourses)
endif()

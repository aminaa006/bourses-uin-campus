add_library(uin_bourses STATIC
    src/montant.cpp
    src/programme.cpp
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

target_sources(uin_bourses PRIVATE src/menu_bourses.cpp)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/essais/essai_menu.cpp")
    add_executable(essai_menu essais/essai_menu.cpp)
    target_link_libraries(essai_menu PRIVATE uin_bourses)
endif()

target_sources(uin_bourses PRIVATE src/csv_bourses.cpp)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/essais/essai_csv.cpp")
    add_executable(essai_csv essais/essai_csv.cpp)
    target_link_libraries(essai_csv PRIVATE uin_bourses)
endif()
target_sources(uin_bourses PRIVATE src/criteres.cpp)
target_sources(uin_bourses PRIVATE src/conversion_csv.cpp)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/essais/essai_conversion_csv.cpp")
    add_executable(essai_conversion_csv essais/essai_conversion_csv.cpp)
    target_link_libraries(essai_conversion_csv PRIVATE uin_bourses)
endif()

add_executable(verification tests/verification.cpp)
target_link_libraries(verification PRIVATE uin_bourses)

add_executable(uin-bourses app/main.cpp)
target_link_libraries(uin-bourses PRIVATE uin_bourses)

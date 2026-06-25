include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4
)
FetchContent_MakeAvailable(Catch2)

add_executable(unit_tests test_order_book.cpp)
target_link_libraries(unit_tests PRIVATE engine_lib Catch2::Catch2WithMain)

include(CTest)
add_test(NAME unit_tests COMMAND unit_tests)

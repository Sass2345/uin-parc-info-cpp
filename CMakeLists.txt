cmake_minimum_required(VERSION 3.28)
project(uin_campus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(UIN_ACTIVER_SANITIZERS "Active Asan et UBsan" OFF)
if(UIN_ACTIVER_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

enable_testing()

add_library(uin_parc
    src/Reservation.cpp
    src/GestionnaireReservations.cpp)
target_include_directories(uin_parc PUBLIC include)
target_compile_options(uin_parc PRIVATE -Wall -Wextra)

add_executable(test_reservation_parc tests/test_reservation_parc.cpp)
target_link_libraries(test_reservation_parc PRIVATE uin_parc)
add_test(NAME test_reservation_parc COMMAND test_reservation_parc)

add_subdirectory(modules/laboratoires)
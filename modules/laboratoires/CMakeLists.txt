cmake_minimum_required(VERSION 3.28)
project(uin_laboratoires LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(uin_laboratoires src/incident.cpp
src/registre_incidents.cpp  src/commandes_incident.cpp)
target_include_directories(uin_laboratoires PUBLIC include)
target_compile_options(uin_laboratoires PRIVATE -Wall -Wextra)

add_executable(test_incident tests/test_incident.cpp)
target_link_libraries(test_incident PRIVATE uin_laboratoires)
target_compile_options(test_incident PRIVATE -Wall -Wextra)

enable_testing()
add_test(NAME test_incident COMMAND test_incident)
cmake_minimum_required(VERSION 3.15)
project(smo)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавление tabulate
include(FetchContent)
message(STATUS "Downloading tabulate library...")

FetchContent_Declare(
        tabulate
        GIT_REPOSITORY https://github.com/p-ranav/tabulate.git
        GIT_TAG        master
)

# Используем MakeAvailable (доступно с CMake 3.14+)
FetchContent_MakeAvailable(tabulate)

# Проверка что библиотека доступна
if(TARGET tabulate)
    message(STATUS "✓ Tabulate library successfully configured")
else()
    message(WARNING "Tabulate target not found, but continuing...")
endif()

# Создание исполняемого файла
add_executable(smo
        example/arguments_parser.cc
        example/main.cc
        example/print.cc
        example/simulator.cc
        example/simulator_config.cc
        simulator_base.cc
        smo_components.cc
        var22.cc
        var22.hpp
)

# Включение заголовочных файлов
target_include_directories(smo PRIVATE
        .
        example
)

# Связывание с tabulate (если библиотека найдена)
if(TARGET tabulate)
    target_link_libraries(smo PRIVATE tabulate)
    message(STATUS "Linked with tabulate library")
else()
    message(WARNING "Not linking with tabulate - library not available")
endif()

# Опционально: настройки компилятора
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(smo PRIVATE -Wall -Wextra -O2)
endif()
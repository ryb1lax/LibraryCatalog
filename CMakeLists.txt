cmake_minimum_required(VERSION 3.20)

project(LibraryCatalog LANGUAGES CXX)

# Не перевстановлювати завантажені архіви (прибирає попередження CMake 3.24+).
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(LAB_BUILD_TESTS "Збирати тести (потребує завантаження GoogleTest)" ON)

# Санітайзери: на Linux/macOS увімкнені за замовчуванням.
# На Windows (clang-cl, MSVC) вимкнені: вмикайте -DLAB_ENABLE_SANITIZERS=ON.
if(WIN32)
    option(LAB_ENABLE_SANITIZERS "Збирати з санітайзерами" OFF)
else()
    option(LAB_ENABLE_SANITIZERS "Збирати з санітайзерами" ON)
endif()

# ---- Спільні прапорці для наших цілей (але не для GoogleTest) ----
add_library(project_options INTERFACE)

if(MSVC)
    # MSVC і clang-cl: максимальні попередження, UTF-8 для коментарів.
    target_compile_options(project_options INTERFACE /W4 /utf-8)
    if(LAB_ENABLE_SANITIZERS)
        # Для MSVC-подібних компіляторів доступний лише AddressSanitizer.
        target_compile_options(project_options INTERFACE /fsanitize=address)
    endif()
else()
    target_compile_options(project_options INTERFACE -Wall -Wextra)
    if(LAB_ENABLE_SANITIZERS)
        target_compile_options(project_options INTERFACE
            -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(project_options INTERFACE
            -fsanitize=address,undefined)
    endif()
endif()

# ---- Бібліотека з класами каталогу (її збирають і програма, і тести) ----
add_library(catalog_core STATIC
    src/Book.h
    src/Book.cpp
    src/film.h
    src/film.cpp
)
target_include_directories(catalog_core PUBLIC src)
target_link_libraries(catalog_core PUBLIC project_options)

# ---- Консольна програма з першої лабораторної ----
add_executable(LibraryCatalog src/main.cpp)
target_link_libraries(LibraryCatalog PRIVATE catalog_core)

# ---- Тести (ЛР №2) ----
if(LAB_BUILD_TESTS)
    enable_testing()

    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
    )
    # Потрібно для Windows: однакова збірка C-бібліотеки в тестах і в GoogleTest.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(film_tests tests/film_test.cpp)
    target_link_libraries(film_tests PRIVATE catalog_core GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(film_tests)
endif()

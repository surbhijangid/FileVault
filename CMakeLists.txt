

cmake_minimum_required(VERSION 3.20)

project(FileVault LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core library
add_library(FileVaultCore
    src/core/FileMetadata.cpp
    src/indexing/FileScanner.cpp
    src/indexing/InvertedIndex.cpp
    src/core/FileVaultEngine.cpp
)

target_include_directories(FileVaultCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Main application
add_executable(FileVault
    src/main.cpp
)

target_link_libraries(FileVault PRIVATE FileVaultCore)

# Testing
include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    FetchContent_MakeAvailable(googletest)

    add_executable(FileVaultTests
        tests/core/FileMetadataTests.cpp
        tests/indexing/FileScannerTests.cpp
        tests/indexing/InvertedIndexTests.cpp
        tests/core/FileVaultEngineTests.cpp
    )

    target_link_libraries(FileVaultTests
        PRIVATE
        FileVaultCore
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(FileVaultTests)

endif()

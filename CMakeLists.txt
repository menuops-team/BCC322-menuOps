cmake_minimum_required(VERSION 3.16)
project(MenuOps LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MENUOPS_BUILD_DESKTOP "Build the Qt desktop application" ON)

file(GLOB_RECURSE MENUOPS_CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/domain/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/application/*.cpp")
add_library(menuops_core ${MENUOPS_CORE_SOURCES})
target_include_directories(menuops_core PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")
target_compile_features(menuops_core PUBLIC cxx_std_17)

find_package(SQLite3 3.35 REQUIRED)
find_package(Threads REQUIRED)
if(TARGET SQLite3::SQLite3)
    set(MENUOPS_SQLITE_TARGET SQLite3::SQLite3)
else()
    set(MENUOPS_SQLITE_TARGET SQLite::SQLite3)
endif()
set(MENUOPS_INITIAL_SCHEMA "${CMAKE_CURRENT_SOURCE_DIR}/db/migrations/001_create_schema.sql")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${MENUOPS_INITIAL_SCHEMA}")
file(READ "${MENUOPS_INITIAL_SCHEMA}" MENUOPS_INITIAL_SCHEMA_SQL)
configure_file(src/persistence/SqliteSchema.h.in generated/SqliteSchema.h @ONLY)

add_library(menuops_sqlite src/persistence/SqliteInventoryRepository.cpp)
target_include_directories(menuops_sqlite PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_link_libraries(menuops_sqlite PUBLIC menuops_core PRIVATE "${MENUOPS_SQLITE_TARGET}" Threads::Threads)

if(MENUOPS_BUILD_DESKTOP)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(menuops_desktop
        app/main.cpp
        src/presentation/qt/MainWindow.cpp
        src/presentation/qt/MainWindow.h
        src/presentation/qt/SupplierPage.cpp
        src/presentation/qt/SupplierPage.h
        src/presentation/qt/ReceivingPage.cpp
        src/presentation/qt/ReceivingPage.h
        src/presentation/qt/InventoryPage.cpp
        src/presentation/qt/InventoryPage.h)
    target_include_directories(menuops_desktop PRIVATE src/presentation/qt)
    set_target_properties(menuops_desktop PROPERTIES AUTOMOC ON OUTPUT_NAME menuops)
    target_link_libraries(menuops_desktop PRIVATE menuops_sqlite Qt6::Widgets)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(test_sqlite_inventory test/integration/sqlite_inventory.cpp)
    target_link_libraries(test_sqlite_inventory PRIVATE menuops_sqlite "${MENUOPS_SQLITE_TARGET}")
    add_test(NAME sqlite_inventory COMMAND test_sqlite_inventory)
endif()

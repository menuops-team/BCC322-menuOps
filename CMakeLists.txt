cmake_minimum_required(VERSION 3.16)
project(MenuOps LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MENUOPS_BUILD_DESKTOP "Build the Qt desktop application" ON)

# Bibliotecas dinamicas: LN (negocio), DA (dados) e GUI (apresentacao).
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

file(GLOB_RECURSE MENUOPS_CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/domain/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/application/*.cpp")
add_library(LN SHARED ${MENUOPS_CORE_SOURCES} src/persistence/InMemoryInventoryRepository.cpp)
set_target_properties(LN PROPERTIES PREFIX "")
target_include_directories(LN PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")
target_include_directories(LN PRIVATE src)
target_compile_features(LN PUBLIC cxx_std_17)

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

add_library(DA SHARED src/persistence/SqliteInventoryRepository.cpp)
set_target_properties(DA PROPERTIES PREFIX "")
target_include_directories(DA PRIVATE src)
target_include_directories(DA PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/generated")
target_link_libraries(DA PUBLIC LN PRIVATE "${MENUOPS_SQLITE_TARGET}" Threads::Threads)

if(MENUOPS_BUILD_DESKTOP)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_library(GUI SHARED
        src/presentation/qt/MainWindow.cpp
        src/presentation/qt/MainWindow.h
        src/presentation/qt/MainWindowComposition.cpp
        src/presentation/qt/MainWindowComposition.h
        src/presentation/qt/ResourcesPage.cpp
        src/presentation/qt/ResourcesPage.h
        src/presentation/qt/SupplierPage.cpp
        src/presentation/qt/SupplierPage.h
        src/presentation/qt/ReceivingPage.cpp
        src/presentation/qt/ReceivingPage.h
        src/presentation/qt/InventoryPage.cpp
        src/presentation/qt/InventoryPage.h
        src/presentation/qt/ReportsPage.cpp
        src/presentation/qt/ReportsPage.h)
    target_include_directories(GUI PUBLIC src/presentation/qt)
    set_target_properties(GUI PROPERTIES AUTOMOC ON PREFIX "")
    target_link_libraries(GUI PUBLIC LN Qt6::Widgets)

    add_executable(menuops_desktop app/main.cpp)
    set_target_properties(menuops_desktop PROPERTIES OUTPUT_NAME menuops)
    target_link_libraries(menuops_desktop PRIVATE GUI DA LN Qt6::Widgets)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(test_sqlite_inventory test/integration/sqlite_inventory.cpp)
    target_link_libraries(test_sqlite_inventory PRIVATE DA LN "${MENUOPS_SQLITE_TARGET}")
    add_test(NAME sqlite_inventory COMMAND test_sqlite_inventory)
endif()

if(BUILD_TESTING AND MENUOPS_BUILD_DESKTOP)
    find_package(Qt6 REQUIRED COMPONENTS Test)
    add_executable(test_qt_gui test/qt/qt_gui_tests.cpp)
    set_target_properties(test_qt_gui PROPERTIES AUTOMOC ON)
    target_link_libraries(test_qt_gui PRIVATE GUI Qt6::Widgets Qt6::Test)
    add_test(NAME qt_gui_interaction COMMAND test_qt_gui)
    set_tests_properties(qt_gui_interaction PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()


cmake_minimum_required(VERSION 3.16)
project(MenuOps VERSION 0.5.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(MENUOPS_BUILD_DESKTOP "Build the Qt desktop application" ON)
option(MENUOPS_BUILD_GUI "Build the Qt library without the desktop executable" OFF)
option(MENUOPS_BUILD_SQLITE "Build the SQLite adapter" ON)
option(MENUOPS_BUILD_INMEMORY "Build the in-memory adapter" ON)
if(MENUOPS_BUILD_DESKTOP AND NOT MENUOPS_BUILD_SQLITE)
    message(FATAL_ERROR "MENUOPS_BUILD_DESKTOP requires MENUOPS_BUILD_SQLITE")
endif()

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
# Installed shared libraries and the desktop executable find their sibling libraries.
if(APPLE)
    set(CMAKE_INSTALL_RPATH "@loader_path;@loader_path/../${CMAKE_INSTALL_LIBDIR}")
elseif(UNIX)
    set(CMAKE_INSTALL_RPATH "$ORIGIN;$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")
endif()
file(GLOB_RECURSE MENUOPS_CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/domain/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/application/*.cpp")
add_library(LN SHARED ${MENUOPS_CORE_SOURCES})
add_library(MenuOps::LN ALIAS LN)
set_target_properties(LN PROPERTIES PREFIX "")
target_include_directories(LN PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/menuops>")
target_include_directories(LN PRIVATE src)
target_compile_features(LN PUBLIC cxx_std_17)

if(MENUOPS_BUILD_INMEMORY)
    add_library(InMemory SHARED src/persistence/InMemoryInventoryRepository.cpp)
    add_library(MenuOps::InMemory ALIAS InMemory)
    set_target_properties(InMemory PROPERTIES PREFIX "")
    target_link_libraries(InMemory PUBLIC LN)
endif()

if(MENUOPS_BUILD_SQLITE)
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
    add_library(MenuOps::DA ALIAS DA)
    set_target_properties(DA PROPERTIES PREFIX "")
    target_include_directories(DA PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}/generated")
    target_link_libraries(DA PUBLIC LN PRIVATE "${MENUOPS_SQLITE_TARGET}" Threads::Threads)
endif()

if(MENUOPS_BUILD_DESKTOP OR MENUOPS_BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    add_library(GUI SHARED
        src/presentation/qt/MainWindow.cpp src/presentation/qt/MainWindow.h
        src/presentation/qt/MainWindowComposition.cpp src/presentation/qt/MainWindowComposition.h
        src/presentation/qt/ResourcesPage.cpp src/presentation/qt/ResourcesPage.h
        src/presentation/qt/SupplierPage.cpp src/presentation/qt/SupplierPage.h
        src/presentation/qt/ReceivingPage.cpp src/presentation/qt/ReceivingPage.h
        src/presentation/qt/InventoryPage.cpp src/presentation/qt/InventoryPage.h
        src/presentation/qt/ReportsPage.cpp src/presentation/qt/ReportsPage.h)
    add_library(MenuOps::GUI ALIAS GUI)
    target_include_directories(GUI PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/presentation/qt>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/menuops/qt>")
    set_target_properties(GUI PROPERTIES AUTOMOC ON PREFIX "")
    target_link_libraries(GUI PUBLIC LN Qt6::Widgets)
endif()

if(MENUOPS_BUILD_DESKTOP)
    add_executable(menuops_desktop app/main.cpp)
    set_target_properties(menuops_desktop PROPERTIES OUTPUT_NAME menuops)
    target_link_libraries(menuops_desktop PRIVATE GUI DA LN Qt6::Widgets)
endif()

if(BUILD_TESTING)
    # Some existing tests perform operations inside assert(), including in Release.
    function(menuops_enable_assertions target)
        if(MSVC)
            target_compile_options(${target} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${target} PRIVATE -UNDEBUG)
        endif()
    endfunction()
    if(MENUOPS_BUILD_INMEMORY)
        find_package(Threads REQUIRED)
        file(GLOB MENUOPS_UNIT_SOURCES CONFIGURE_DEPENDS test/unit/*.cpp)
        file(GLOB MENUOPS_FUNC_SOURCES CONFIGURE_DEPENDS test/func/*.cpp)
        add_executable(test_unit ${MENUOPS_UNIT_SOURCES})
        target_include_directories(test_unit PRIVATE src)
        target_link_libraries(test_unit PRIVATE InMemory Threads::Threads)
        menuops_enable_assertions(test_unit)
        add_test(NAME unit COMMAND test_unit)
        add_executable(test_func ${MENUOPS_FUNC_SOURCES})
        target_include_directories(test_func PRIVATE src)
        target_link_libraries(test_func PRIVATE InMemory Threads::Threads)
        menuops_enable_assertions(test_func)
        add_test(NAME functional COMMAND test_func)
        add_executable(test_in_memory_inventory test/integration/in_memory_inventory.cpp)
        target_link_libraries(test_in_memory_inventory PRIVATE InMemory)
        add_test(NAME in_memory_inventory COMMAND test_in_memory_inventory)
    endif()
    if(MENUOPS_BUILD_SQLITE)
        add_executable(test_sqlite_inventory test/integration/sqlite_inventory.cpp)
        target_link_libraries(test_sqlite_inventory PRIVATE DA "${MENUOPS_SQLITE_TARGET}")
        menuops_enable_assertions(test_sqlite_inventory)
        add_test(NAME sqlite_inventory COMMAND test_sqlite_inventory)
    endif()
    if(TARGET GUI AND MENUOPS_BUILD_INMEMORY)
        find_package(Qt6 REQUIRED COMPONENTS Test)
        add_executable(test_qt_gui test/qt/qt_gui_tests.cpp)
        set_target_properties(test_qt_gui PROPERTIES AUTOMOC ON)
        target_link_libraries(test_qt_gui PRIVATE GUI InMemory Qt6::Test)
        menuops_enable_assertions(test_qt_gui)
        add_test(NAME qt_gui_interaction COMMAND test_qt_gui)
        set_tests_properties(qt_gui_interaction PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    endif()
endif()

set(MENUOPS_CMAKE_INSTALL_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/MenuOps")
foreach(component LN DA GUI InMemory)
    if(TARGET ${component})
        install(TARGETS ${component} EXPORT MenuOps${component}Targets
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
        install(EXPORT MenuOps${component}Targets NAMESPACE MenuOps::
            DESTINATION ${MENUOPS_CMAKE_INSTALL_DIR})
    endif()
endforeach()
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/menuops FILES_MATCHING PATTERN "*.h")
if(TARGET GUI)
    install(DIRECTORY src/presentation/qt/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/menuops/qt FILES_MATCHING PATTERN "*.h")
endif()
if(MENUOPS_BUILD_DESKTOP)
    install(TARGETS menuops_desktop RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
configure_package_config_file(cmake/MenuOpsConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/MenuOpsConfig.cmake"
    INSTALL_DESTINATION ${MENUOPS_CMAKE_INSTALL_DIR})
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/MenuOpsConfigVersion.cmake"
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/MenuOpsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/MenuOpsConfigVersion.cmake"
    DESTINATION ${MENUOPS_CMAKE_INSTALL_DIR})

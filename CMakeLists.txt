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

if(MENUOPS_BUILD_DESKTOP)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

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
    set_target_properties(menuops_desktop PROPERTIES OUTPUT_NAME menuops)
    target_link_libraries(menuops_desktop PRIVATE menuops_core Qt6::Widgets)
endif()

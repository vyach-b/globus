cmake_minimum_required(VERSION 3.16)
project(Globus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets Test)

add_library(geometry STATIC
    src/lib/geometry/spheregenerator.cpp
    src/lib/geometry/orbitgenerator.cpp
    src/lib/geometry/markergenerator.cpp
)
target_include_directories(geometry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/lib/geometry)

add_library(geometry_qt STATIC
    src/lib/geometry_qt/camera.cpp
    src/lib/geometry_qt/globusrenderer.cpp
    src/lib/geometry_qt/orbitrenderer.cpp
    src/lib/geometry_qt/markerrenderer.cpp
)
target_include_directories(geometry_qt PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/lib/geometry_qt)
target_link_libraries(geometry_qt PUBLIC geometry Qt6::OpenGL Qt6::OpenGLWidgets)

add_executable(GeometryWorkbench
    src/apps/GeometryWorkbench/main.cpp
    src/apps/GeometryWorkbench/mainwindow.cpp
    src/apps/GeometryWorkbench/globuswidget.cpp
    resources.qrc
)
target_include_directories(GeometryWorkbench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/apps/GeometryWorkbench)
target_link_libraries(GeometryWorkbench PRIVATE geometry_qt Qt6::Widgets)

add_executable(test_geometry tests/geometry/test_geometry.cpp)
target_link_libraries(test_geometry PRIVATE geometry Qt6::Test)
add_test(NAME GeometryTests COMMAND test_geometry)

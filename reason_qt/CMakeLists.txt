cmake_minimum_required(VERSION 3.16)
project(reason LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGL OpenGLWidgets)
find_package(Qt6 QUIET COMPONENTS Charts)

set(NUMERICS_SOURCES
    src/numerics/blas.cpp
    src/numerics/blas.h
    src/numerics/linpack.cpp
    src/numerics/linpack.h
    src/numerics/linreg.cpp
    src/numerics/linreg.h
    src/numerics/nrutil.c
    src/numerics/nrutil.h
    src/numerics/Sobol.h
    src/numerics/ColorMapManager.h
    src/numerics/lut/autumn.cpp
    src/numerics/lut/autumn.h
    src/numerics/lut/blue.cpp
    src/numerics/lut/blue.h
    src/numerics/lut/bone.cpp
    src/numerics/lut/bone.h
    src/numerics/lut/cool.cpp
    src/numerics/lut/cool.h
    src/numerics/lut/copper.cpp
    src/numerics/lut/copper.h
    src/numerics/lut/gray.cpp
    src/numerics/lut/gray.h
    src/numerics/lut/green.cpp
    src/numerics/lut/green.h
    src/numerics/lut/hot.cpp
    src/numerics/lut/hot.h
    src/numerics/lut/jet.cpp
    src/numerics/lut/jet.h
    src/numerics/lut/pink.cpp
    src/numerics/lut/pink.h
    src/numerics/lut/rainbow.cpp
    src/numerics/lut/rainbow.h
    src/numerics/lut/red.cpp
    src/numerics/lut/red.h
    src/numerics/lut/spring.cpp
    src/numerics/lut/spring.h
    src/numerics/lut/summer.cpp
    src/numerics/lut/summer.h
    src/numerics/lut/winter.cpp
    src/numerics/lut/winter.h
)

set(PROJECT_SOURCES
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/QtChartsCompat.h
    src/GLSurfaceWidget.h
    src/GLSurfaceWidget.cpp
    src/ReasonData.h
    src/ReasonData.cpp
    src/ReasonSolver.h
    src/ReasonSolver.cpp
    src/dialogs/AboutDialog.h
    src/dialogs/AboutDialog.cpp
    src/dialogs/SolverSettingsDialog.h
    src/dialogs/SolverSettingsDialog.cpp
    src/dialogs/CorrelationDialog.h
    src/dialogs/CorrelationDialog.cpp
    src/dialogs/EqualizerDialog.h
    src/dialogs/EqualizerDialog.cpp
    src/neural/NeuralNetModel.h
    src/neural/NeuralNetModel.cpp
    src/neural/OnnxIO.h
    src/neural/OnnxIO.cpp
    src/neural/GLNeuralNetWidget.h
    src/neural/GLNeuralNetWidget.cpp
    src/resources/reason.qrc
    ${NUMERICS_SOURCES}
)

if (WIN32)
    list(APPEND PROJECT_SOURCES src/reason.rc)
endif()


add_executable(reason ${PROJECT_SOURCES})


target_include_directories(reason PRIVATE
    src
    src/neural
    src/numerics
    src/numerics/lut
    src/dialogs
)

target_link_libraries(reason PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    opengl32
    glu32
)

if (TARGET Qt6::Charts)
    target_link_libraries(reason PRIVATE Qt6::Charts)
endif()

if (WIN32)
    set_target_properties(reason PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

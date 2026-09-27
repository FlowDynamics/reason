QT += core gui widgets charts opengl openglwidgets

CONFIG += c++17

TARGET = reason
TEMPLATE = app

LIBS += -lopengl32 -lglu32

INCLUDEPATH += src \
               src/numerics \
               src/numerics/lut \
               src/dialogs

SOURCES += \
    src/main.cpp \
    src/MainWindow.cpp \
    src/GLSurfaceWidget.cpp \
    src/ReasonData.cpp \
    src/ReasonSolver.cpp \
    src/dialogs/AboutDialog.cpp \
    src/dialogs/SolverSettingsDialog.cpp \
    src/dialogs/CorrelationDialog.cpp \
    src/dialogs/EqualizerDialog.cpp \
    src/numerics/blas.cpp \
    src/numerics/linpack.cpp \
    src/numerics/linreg.cpp \
    src/numerics/nrutil.c \
    src/numerics/lut/autumn.cpp \
    src/numerics/lut/blue.cpp \
    src/numerics/lut/bone.cpp \
    src/numerics/lut/cool.cpp \
    src/numerics/lut/copper.cpp \
    src/numerics/lut/gray.cpp \
    src/numerics/lut/green.cpp \
    src/numerics/lut/hot.cpp \
    src/numerics/lut/jet.cpp \
    src/numerics/lut/pink.cpp \
    src/numerics/lut/rainbow.cpp \
    src/numerics/lut/red.cpp \
    src/numerics/lut/spring.cpp \
    src/numerics/lut/summer.cpp \
    src/numerics/lut/winter.cpp

HEADERS += \
    src/MainWindow.h \
    src/GLSurfaceWidget.h \
    src/ReasonData.h \
    src/ReasonSolver.h \
    src/numerics/ColorMapManager.h \
    src/dialogs/AboutDialog.h \
    src/dialogs/SolverSettingsDialog.h \
    src/dialogs/CorrelationDialog.h \
    src/dialogs/EqualizerDialog.h \
    src/numerics/blas.h \
    src/numerics/linpack.h \
    src/numerics/linreg.h \
    src/numerics/nrutil.h \
    src/numerics/Sobol.h \
    src/numerics/lut/autumn.h \
    src/numerics/lut/blue.h \
    src/numerics/lut/bone.h \
    src/numerics/lut/cool.h \
    src/numerics/lut/copper.h \
    src/numerics/lut/gray.h \
    src/numerics/lut/green.h \
    src/numerics/lut/hot.h \
    src/numerics/lut/jet.h \
    src/numerics/lut/pink.h \
    src/numerics/lut/rainbow.h \
    src/numerics/lut/red.h \
    src/numerics/lut/spring.h \
    src/numerics/lut/summer.h \
    src/numerics/lut/winter.h

RESOURCES += \
    src/resources/reason.qrc

RC_ICONS = src/resources/reason.ico

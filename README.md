# Reason — DoE, Surrogate Modeling & ONNX Neural Network Workbench

**Official Website & Installer Download:** [https://flowdynamics.github.io/reason/](https://flowdynamics.github.io/reason/)  
**Direct Windows 64-bit Installer (NSIS):** [`Reason_Setup_0.82_win64.exe`](https://github.com/FlowDynamics/reason/releases/latest/download/Reason_Setup_0.82_win64.exe)

---

**Reason** (developed by **Prof. Dr.-Ing. Frank U. Rückert**, htw saar) is a scientific engineering calculation, Design of Experiments (DoE), surrogate modeling, and AI workbench. Companion software to the textbook ***Introduction to Simcenter Amesim***, it enables students, researchers, and engineers to analyze multi-parameter simulation tables, explore 3D response surfaces, and **read, inspect, train, and export standardized `.onnx` (ON) neural network files** directly for *Simcenter Amesim*.

*(Deutsch: **Reason** ist ein technisch-wissenschaftliches Berechnungs-, Analyse- und Optimierungswerkzeug zur Auswertung von Kennfeldern, Sensitivitätsanalysen, DoE-Verfahren und ONNX-Neuronalen-Netzen für Simcenter Amesim.)*

## Quick Download & Installation (Windows 10/11 64-bit)

Readers of ***Introduction to Simcenter Amesim*** and any interested user can install Reason directly without administrator privileges or external dependencies:

1. Download **[`Reason_Setup_0.82_win64.exe`](https://github.com/FlowDynamics/reason/releases/latest/download/Reason_Setup_0.82_win64.exe)** from our [Website](https://flowdynamics.github.io/reason/) or [GitHub Releases](https://github.com/FlowDynamics/reason/releases/latest).
2. Run the Nullsoft (NSIS) installer — Qt 6, OpenGL libraries, user manual (`Reason_Benutzerhandbuch.pdf`), and example `.rsn` / `.onnx` datasets are bundled out of the box.

## Key Features & Methods

* **ON / ONNX Neural Network Interoperability (`reason_qt/src/neural/`):**
  * Zero-dependency binary ONNX (Opset 13) reader (`OnnxIO::load`) & exporter (`OnnxIO::save`).
  * Interactive **3D OpenGL Neural Network Topology Viewer** displaying excitatory (blue) and inhibitory (red) weights, biases, and live activations.
  * Multi-Layer Perceptron (MLP) training with Adam optimizer and **Embedded Engineering Unit Scaling** so *Simcenter Amesim*'s *Neural Network Import* accepts raw physical units directly.
* **Design of Experiments (DoE) & Surrogate Numerics:**
  * Quasi-random Sobol sequences (`Sobol.h`) & Latin Hypercube Sampling datasets (`.rsn`).
  * Modified Shepard Inverse Distance Weighting (IDW / Distance Method), linear regression (`linreg`, `linpack`, `blas`), and exhaustive Leave-One-Out Cross-Validation (LOOCV).
* **Interactive Visualization:**
  * 3D OpenGL response surfaces (`GLSurfaceWidget`) with 15 scientific colormaps (`lut/`), Multi-Parameter Equalizer dashboard, Sensitivity bar charts, Anthill plots, Distributions, and Rate Shaping.

## Repository Structure

```text
reason/
├── CMakeLists.txt                  # Root CMake Workspace
├── README.md                       # Project overview & download links
├── Reason_Benutzerhandbuch.pdf     # User manual (PDF)
├── docs/                           # GitHub Pages website (https://flowdynamics.github.io/reason/)
├── installer/                      # Nullsoft NSIS installer script (reason_installer.nsi) & LICENSE
├── reason_qt/                      # Modern 64-bit Qt 6 / C++17 Edition
│   ├── CMakeLists.txt              # CMake build configuration (works with or without QtCharts)
│   └── src/                        # MainWindow, ReasonSolver, OpenGL 3D & ONNX Neural Network engine
├── src_082/                        # Legacy Embarcadero C++ Builder VCL source code
└── optiflowNeuralNetwork/          # Classic Optiflow Neural Network (ONN) Qt tool
```

## Building from Source (Qt 6.9+ / MinGW 64-bit)

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Qt\6.9.0\mingw_64\bin;" + $env:PATH
cmake -B reason_qt/build -S reason_qt -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build reason_qt/build
```

To rebuild the NSIS installer (`Reason_Setup_0.82_win64.exe`), run `makensis installer/reason_installer.nsi`.

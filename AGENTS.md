# AGENTS.md - Development & Architecture Guidelines for Reason

## Project Overview

**Reason** is a scientific application for Design of Experiments (DoE), surrogate modeling, n-dimensional interpolation, multi-parameter optimization, and sensitivity analysis originally developed by **Prof. Dr. Frank Rückert** (htw saar) in Borland C++ Builder 6 / VCL (Version 0.82).

The repository contains:
1. `src_082/`: Original C++ Builder 6 / VCL source code and forms (`.dfm`, `.cpp`, `.h`). This serves as the **ground truth** for numerical algorithms, UI layout, formulas, and visual appearance.
2. `reason_qt/`: The modern cross-platform **Qt 6 (Qt 6.9+ / C++17)** port.
3. `Screenshoots/`: Historical and verification screenshots comparing the original application with the Qt 6 build.
4. `*.rsn`, `*.xlsx`, `*.prn`: Example Design of Experiments datasets (e.g. `Sacklochopt_100mu_DSA06_latinhypercube.rsn`).

---

## Build Environment & Toolchain

The build environment on Windows uses MinGW 13.1.0 64-bit with Qt 6.9.0, CMake, and Ninja:

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Qt\6.9.0\mingw_64\bin;" + $env:PATH
```

### Build Commands

From the workspace root:

```powershell
# Configure (if build directory does not exist or CMakeLists.txt changed)
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Qt\6.9.0\mingw_64\bin;" + $env:PATH
C:\Qt\Tools\CMake_64\bin\cmake.exe -B reason_qt/build -S reason_qt -G Ninja -DCMAKE_BUILD_TYPE=Release

# Build executable
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;C:\Qt\6.9.0\mingw_64\bin;" + $env:PATH
C:\Qt\Tools\CMake_64\bin\cmake.exe --build reason_qt/build
```

The resulting executable is `reason_qt/build/reason.exe`.

### Automated Visual Verification / Screenshots

`reason.exe` supports CLI arguments for automated rendering and screenshots without manual UI interaction:

```powershell
Start-Process -FilePath "reason_qt/build/reason.exe" -ArgumentList `
  "Sacklochopt_100mu_DSA06_latinhypercube.rsn", `
  "--tab", "<tab-index>", `
  "--screenshot", "<output-image.png>" `
  -Wait
```

Tab Indices:
- `0`: Anthill Plot
- `1`: Distribution
- `2`: Parameter Variation (1-Parameter & 2-Parameter 3D OpenGL Surface)
- `3`: Optimisation (Equalizer / Multi-parameter mini-cards)
- `4`: Sensitivity
- `5`: Validation (Leave-One-Out)
- `6`: Rate Shaping
- `7`: Neural Network (ONNX)

CLI Flags:
- `--tab <index>`: Selects tab index on launch.
- `--screenshot <path>`: Headless capture of window to image file.
- `--train-nn`: Automatically executes neural network training on loaded dataset.
- `--export-onnx <path>`: Exports trained neural network to ONNX format (with physical unit scaling embedded).

---

## Visual Fidelity Guidelines (Matching Original VCL v0.82)

Any changes to UI controls, charts, or dialogs must adhere to the original VCL styling and behavior documented in `src_082/` and `Screenshoots/`:

### 1. Global Window Styling
- **Window Title:** Format ` :: Reason ::  <Native-Path>` (two colons with spaces, two spaces before native `\` path, e.g. ` :: Reason ::  c:\...\file.rsn`).
- **Tab Widget:** Classic rectangular VCL tabs with 1px border (`#7f9db9`), active tab pure white (`#ffffff`) seamlessly joining the pane, font `Segoe UI` 11px.
- **Bottom Console (`Memo1`):** Fixed height 65px, pure black background (`#000000`), lime-green text (`#00ff00`), monospace font (`Courier New`, 11px).

### 2. Tab 1: Anthill Plot
- **Chart Area:** Pure white plot area, solid 1px black border frame (`QPen(Qt::black, 1)`), no gridlines.
- **Markers & Line:** Red square scatter markers (`size 5.0`, no border), black dashed regression line (`Qt::DashLine`).
- **Typography:** Bold Arial labels and titles (e.g. 13pt title, 9pt tick labels).
- **Default Selection:** X-Axis: `LSA` (Param 1), Y-Axis: `DeltaLE` (Param 7).

### 3. Tab 2: Distribution
- **Chart Area:** Pure white background, 1px solid black border frame, no gridlines.
- **Histogram:** Solid red area fill (`QAreaSeries`, `QColor(230, 0, 0)`) with dark-red top boundary line.
- **Y-Axis:** Integer ticks with title `"Anzahl"`.
- **Bottom Controls:** Min/Max-Values group box with 3 line edits (`Min`, `Max`, `Schubladen`) plus `Use` button.
- **Default Selection:** Boundary: `LSA`, Plot: `DeltaLE`.

### 4. Tab 3: Parameter Variation & 3D OpenGL Surface
- **Default View Angles:** Camera rotation defaults to `rotX = 30.0f` and `rotZ = -20.0f`.
- **Colorbar Legend:** Rendered directly onto the canvas in OpenGL with a 1.5px black border, bold black parameter name at top, and values formatted with German decimal commas.
- **3D Ticks & Labels:** Projected 3D ticks for X and Y axes formatted with German decimal commas (e.g. `14,183`, `21,237`).
- **Default Selection:** 2-Parameter mode active; Opti: `STEGBREITE` (Param 9), X-Axis: `WSA` (Param 2), Y-Axis: `DeltaLE` (Param 7).

### 5. Tab 4: Sensitivity
- **Original Algorithm:** Sensitivity bars represent the delta to the baseline mean solution ($y_{min} - y_{mean}$ for red `min-value`, $y_{max} - y_{mean}$ for blue `max-value`), evaluated via `ReasonSolver::evaluateDistanceMethod`.
- **Chart Styling:** 50% bar width, black 1px bar borders, top-aligned legend (`■ min-value`, `■ max-value`), Y-axis range `-0.2` to `+0.2`.
- **Authentic Legend Memo:** Monospace text memo formatted as:
  ```text
  Legend:
  =======

    Nr.:   Sens.-Para.    Output-Para.        mean(In)      min(In)       max(In)
    --------------------------------------------------------------------------------------
    0      LSA            DeltaLE             0,61172       0,405         0,798
    1      WSA            DeltaLE             16,6726       0,075         42,4
    ...
  ```
- **Bottom Bar:** `Mean/Min/Max-Values` with `Use` and bold red `Reset` button; `Y-Axis Min/Max-Values` with `Use` button; `Accuracy` box with mini-plot.
- **Default Selection:** Sensitivity-In: `WSA`, Output: `DeltaLE`.

### 6. Tab 5: Optimisation (Equalizer)
- **Mini Plot Cards:** Pure white plot area, 1px solid black border frame, light-gray dotted gridlines (`#bebebe`, 1px `Qt::DotLine`), red square data points, dark-green model curve, green focus crosshair.
- **Sliders:** Horizontal sliders with `TicksBelow`.
- **Target Output:** Large bold blue label (`DeltaLE = <val>`).

### 7. About Dialog (`InfoUnit.dfm`)
- **Title:** `Info`
- **Layout:** Sunken 2px inset white panel on the left containing `reason.ico`, bold `Arial Black` title `"Reason"`, version string `"V 0.82 (Qt 6 Edition)"`, copyright notice `"Copyright by Frank Rückert (frank.rueckert@htwsaar.de)"`, and red cursive quote `"No reason, no rhyme."`.

### 8. Tab 8: Neural Network (ONNX) & Interactive 3D OpenGL Topology
- **Layout:** Horizontal splitter separating left control / training dashboard from right 3D OpenGL network view.
- **Left Panel:**
  - Architecture & Training Settings: Target output selector, configurable hidden layers (e.g. `16, 16`), activation function (`ReLU`, `Tanh`, `Sigmoid`, `LeakyReLU`), epochs, learning rate.
  - Model Performance & Loss: Live $R^2$, $\text{RMSE}$, $\text{MaxErr}$, and dynamic MSE loss convergence chart.
  - Live Calculation & Comparison: Dual prediction labels comparing Neural Network prediction with Reason's classic Distance Method at identical inputs in real-time, accompanied by parameter sliders and numerical edit boxes.
- **Right Panel (Interactive OpenGL):**
  - Full 3D camera controls: Left-mouse drag (pitch & yaw rotation), right/middle drag (pan), wheel (zoom).
  - 3D/2D toggle button, reset view, and weight threshold slider to filter weak synaptic connections.
  - Synaptic connection rendering: Color-coded by weight sign (blue/cyan for positive, red for negative) and scaled in line width and opacity by weight magnitude.
  - Interactive neuron hovering: Highlights connected weights, displays neuron identifier, layer index, bias, and live activation.
- **Simcenter Amesim ROM Compatibility:**
  - Zero-dependency binary ONNX serialization compliant with ONNX opset 13.
  - Physical unit scaling embedding: Folds input min-max normalization into layer 0 weights and biases, and folds output denormalization into the final layer weights and biases. When imported into Simcenter Amesim's Neural Network Import tool, the ROM block accepts raw physical engineering units directly.
  - Full bidirectional support: Export `.onnx` and Import `.onnx` models.

---

## Numerical Algorithms Reference

- **Distance Method (`Abstandsmethode`):** Weighted kernel surrogate model calculating prediction based on distance metrics to supporting points with Gaussian/Gabriel/Epanechnikov kernels.
- **Leave-One-Out (LoO):** Exhaustive cross-validation evaluating surrogate model error per point and generating $R^2$, $\sigma$, and error statistics.
- **Input Equalizer:** Baseline input vector setting custom working points for 1D parameter variation slices and sensitivity perturbations.
- **Neural Network Surrogate (MLP):** Multi-Layer Perceptron trained via Adam optimizer with mini-batch / full-batch gradient descent, backpropagation, and optional L2 regularization. Supports Xavier/He initialization and exact forward activation tracking for visualization.


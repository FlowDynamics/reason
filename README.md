# reason

**reason** ist ein technisch-wissenschaftliches Berechnungs-, Analyse- und Optimierungswerkzeug zur Auswertung von Kennfeldern, Sensitivitätsanalysen, DoE-Verfahren (Design of Experiments) und Optimierungen von Einspritzdüsen und hydraulischen Komponenten (z. B. Common-Rail-Injektoren, Windokan-Messungen, Sacklochdüsen, Kavitationsmodelle).

## Funktionen & Methoden

* **Versuchsplanung & Abtastung (DoE):**
  * Quasi-Zufallssequenzen / Sobol-Sequenzen (`Sobol.h`)
  * Latin-Hypercube-Sampling
* **Numerik & Datenanalyse:**
  * Sensitivitäts- und Korrelationsanalysen (`CorA_Unit1`)
  * Lineare Regression und Gleichungssysteme (`linreg`, `linpack`, `blas`)
  * Leave-One-Out (LoO) Validierung zur Modellgüteprüfung (`LoODlgUnit`, `LoOAllDlgUnit`)
  * Equalizer-Funktionen zur Parameteranpassung (`InputEqualizerUnit`)
* **Visualisierung & Auswertung:**
  * 2D- und 3D-Schnittkurven und Antwortflächen (TeeChart)
  * Farbpaletten / Colorbars (`lut/`) für Kennfeldansichten

## Projektstruktur

```
reason/
├── .gitignore                                 # Git-Ignore für RAD Studio, Qt & Windows
├── CMakeLists.txt                             # Root CMake Workspace (bindet reason_qt ein)
├── README.md                                  # Projektbeschreibung
├── *.rsn, *.xlsx, *.txt, *.prn                # Referenz- und Messdatensätze (z. B. Windokan, Sackloch)
├── reason_qt/                                 # Moderne Portierung auf Qt 6 & Qt Creator
│   ├── CMakeLists.txt                         # CMake Projektdatei (empfohlen für Qt Creator 16)
│   ├── reason.pro                             # QMake Projektdatei (Alternative)
│   └── src/
│       ├── main.cpp                           # Applikationseinstiegspunkt
│       ├── MainWindow.h / .cpp                # Hauptfenster (Anthill, Verteilung, Variation etc.)
│       ├── ReasonData.h / .cpp                # Datenmodell (TDimPara) & RSN-Dateiparser
│       ├── ReasonSolver.h / .cpp              # Abstandsmethode, Regression, Validierung
│       ├── dialogs/                           # About-, SolverSettings-, Correlation-, EqualizerDialog
│       ├── numerics/                          # BLAS, LINPACK, LinReg, Sobol, LUT Colorbars
│       └── resources/                         # Icons & Qt Resource-Datei
├── src_082/                                   # Legacy C++ Quellcode & VCL-Formulare (C++ Builder)
│   ├── Project2.cbproj / Reason.bpr           # C++ Builder Projektdateien
│   ├── Reason.cpp                             # Applikationseinsprungpunkt
│   ├── mcp_Unit1.*                            # Hauptformular und Steuerungslogik
│   ├── CorA_Unit1.*                           # Korrelationsanalyse
│   ├── LoODlgUnit.*, LoOAllDlgUnit.*          # Validierungsdialoge
│   └── ...
└── optiflowNeuralNetwork/                     # Neuronales Netzwerk Tool (Qt)
    ├── NeuralNetwork.pro                      # Qt Projektdatei
    ├── neuralnetwork.cpp / .h / .ui           # Qt GUI & Hauptfenster
    └── ...
```

## Entwicklungsumgebung & Start in Qt Creator

* **reason_qt (Modern, 64-Bit Qt 6):**
  * Entwickelt und getestet für **Qt Creator 16.0.0 (Enterprise)** mit **Qt 6.9.0 (MinGW 64-bit)**.
  * Unterstützt sowohl **CMake** (`reason_qt/CMakeLists.txt` oder Hauptordner `CMakeLists.txt`) als auch **QMake** (`reason_qt/reason.pro`).
  * In Qt Creator einfach über `Datei -> Datei oder Projekt öffnen...` die `CMakeLists.txt` oder `reason.pro` auswählen.
* **reason (src_082, Legacy):** Entwickelt mit **Embarcadero C++ Builder** (VCL-Framework, 32-Bit Windows Application).
* **optiflowNeuralNetwork:** Entwickelt mit **Qt Creator** (C++ / Qt-Framework).



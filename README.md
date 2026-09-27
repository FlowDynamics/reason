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
├── .gitignore                                 # Git-Ignore für RAD Studio / C++ Builder
├── README.md                                  # Projektbeschreibung
├── *.rsn, *.xlsx, *.txt, *.prn                # Referenz- und Messdatensätze (z. B. Windokan, Sackloch)
└── src_082/                                   # C++ Quellcode & VCL-Formulare
    ├── Project2.cbproj / Reason.bpr           # C++ Builder Projektdateien
    ├── Reason.cpp                             # Applikationseinsprungpunkt
    ├── mcp_Unit1.*                            # Hauptformular und Steuerungslogik
    ├── CorA_Unit1.*                           # Korrelationsanalyse
    ├── LoODlgUnit.*, LoOAllDlgUnit.*          # Validierungsdialoge
    ├── InputEqualizerUnit.*                   # Parameterequalizer
    ├── pdata.h                                # Zentrale Datenstrukturen (TFullPara, TDimPara etc.)
    ├── linpack.cpp, blas.cpp, linreg.cpp      # Numerik- und Regressionsroutinen
    ├── Sobol.h                                # Sobol-Zufallszahlengenerator
    └── lut/                                   # Color Look-Up Tables
```

## Entwicklungsumgebung

* Entwickelt mit **Embarcadero C++ Builder** (VCL-Framework, 32-Bit Windows Application).

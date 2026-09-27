#if !defined (__PDATA_H__)
#define __PDATA_H__

const unsigned int dim  = 100;
const unsigned int length_001  = 64000;
const unsigned int length_002  = 100;

int index_output_para[100];


// TPickListe
typedef struct
{
    int NumberofPicks;

    int Index[length_001];
}TPickListe;


// TSolutionListe
typedef struct
{
    int    NumberofValues;
    int    DNummer [length_001];  // Nummer von DueSLE File
}TSolutionListe;


// TFullPara
typedef struct
{
    int NumberofValues;

    int    Index      [length_001];  // Position in der Liste
    int    DNummer    [length_001];  // Nummer von DueSLE File

    // Eingangsparameter
    // -----------------
    double cAktor     [length_001];  // Aktorsteifigkeit
    double hAktor     [length_001];  // Aktor-Leerlaufhub
    double Dsteuer2   [length_001];  // Steuerventil Sitzdurchmesser 2 (Bypass)
    double Hsteuer    [length_001];  // Max. Steuerventilhub
    double Qz         [length_001];  // Z-Drossel
    double VSteuer    [length_001];  // Steuerraumvolumen
    double F0Duese    [length_001];  // Vorspannkraft Düsenfeder
    double DNfuehr    [length_001];  // quivalenter hydraulisch wirksamer Durchmesser im Bereich der Nadelfhrung
    double az         [length_001];  // A/Z-Verhaeltnis

    double SitzD      [length_001];
    double Dshyd      [length_001];
    double SiWi       [length_001];
    double SpiWi      [length_001];
    double KoeWi      [length_001];
    double ZylAns     [length_001];
    double Qhyd       [length_001];
    double DSA        [length_001];

    // Einspritzmengen
    // ----------------
    double LL         [length_001];
    double EM         [length_001];
    double VE         [length_001];
    double VL         [length_001];

} TFullPara;


// TDimPara
typedef struct
{
    int NumberofParameters;
    AnsiString  Names[dim];
    bool   OutFlag[dim];
    bool   DataThereFlag[dim];
    bool   SimpleLife;

    int    NumberofValues;
    int    DNummer [length_001];  // Nummer von DueSLE File
    double Value   [dim][length_001];

    double mean      [dim];
    double EquiValue [dim];
    double deviation [dim];
    double min       [dim];
    double max       [dim];

    bool   EquiFlag  [dim];

    double sigma     [dim];    
} TDimPara;



// T2DResPlot
typedef struct
{
    int max_X;
    int max_Y;

    double AxisX[length_002];
    double AxisY[length_002];

    double Value[length_002][length_002];
    double Error[length_002][length_002];    
} T2DResPlot;



// THistoResult
typedef struct
{
    int NumberofValues;

    double x_value    [length_001];  // Histogramm Result-File
    double frequency  [length_001];
} THistoResult;

double a__[50000], a_hilf__[50000];
double b__[50000], x_hilf__[50000];
int    ipvt__[50000];

#endif

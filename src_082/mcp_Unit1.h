//---------------------------------------------------------------------------
#ifndef mcp_Unit1H
#define mcp_Unit1H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Dialogs.hpp>
#include <Menus.hpp>
//#include <Chart.hpp>
#include <ExtCtrls.hpp>
//#include <TeEngine.hpp>
//#include <TeeProcs.hpp>
//#include <Series.hpp>
//---------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <iostream.h>
#include <fstream.h>
#include <utilcls.h>
#include <math.h>
//---------------------------------------------------------------------------
#include "pdata.h"
#include "CorA_Unit1.h"
#include "InputEqualizerUnit.h"
#include "ViewGeometryUnit.h"
#include "SolverSettingsUnit.h"
#include "CopyDlgUnit.h"
#include "LoODlgUnit.h"
#include "LoOAllDlgUnit.h"
#include "ShowReferenceCurveUnit.h"
#include "CheckNSupPUnit.h"
#include "InfoUnit.h"
#include <ComCtrls.hpp>
//---------------------------------------------------------------------------
#include <stddef.h>
//#include "TOpenGLAPPanel.h"
#include "PowerPoint_2K_SRVR.h"
#include <OleServer.hpp>
#include <Buttons.hpp>
#include <VclTee.TeeGDIPlus.hpp>
#include <VCLTee.Chart.hpp>
#include <VCLTee.TeEngine.hpp>
#include <VCLTee.TeeProcs.hpp>
#include <VCLTee.Series.hpp>
#define NR_END 1
#define FREE_ARG char*
//---------------------------------------------------------------------------

#include "lut/green.h"
#include "lut/winter.h"
#include "lut/red.h"
#include "lut/rainbow.h"
#include "lut/copper.h"
#include "lut/spring.h"
#include "lut/gray.h"
#include "lut/autumn.h"
#include "lut/summer.h"
#include "lut/pink.h"
#include "lut/cool.h"
#include "lut/blue.h"
#include "lut/hot.h"
#include "lut/bone.h"
#include "lut/jet.h"

//---------------------------------------------------------------------------
#include <float.h>;
#include "linreg.h"
//---------------------------------------------------------------------------
#include "linpack.h"
//---------------------------------------------------------------------------
class TReasonsForm : public TForm
{
__published:	// Von der IDE verwaltete Komponenten
        TOpenDialog *OpenDialog1;
        TMainMenu *MainMenu1;
        TMenuItem *Files1;
        TMenuItem *LoadData1;
        TMenuItem *N1;
        TMenuItem *Exit1;
        TMenuItem *Results1;
        TMenuItem *CopytoClipboard1;
        TMenuItem *Help1;
        TMenuItem *About1;
        TMemo *Memo1;
        TMenuItem *Fire;
        TMenuItem *Ice;
        TMenuItem *Grass;
        TMenuItem *N3;
        TMenuItem *Statistics1;
        TMenuItem *Grenzeanwenden1;
        TMenuItem *N2;
        TMenuItem *Verteilungsdicht1;
        TMenuItem *KeepMinMax1;
        TMenuItem *KeepMinMaxValues1;
        TMenuItem *Mittelwertangeben1;
        TMenuItem *WhichFile1;
        TMenuItem *N4;
        TMenuItem *CorrelationAnalysis1;
        TPageControl *PageControl1;
        TTabSheet *Distribution;
        TTabSheet *Sensitivity;
        TGroupBox *GroupBox4;
        TLabel *Label3;
        TLabel *Label4;
        TLabel *MittelwertLabel1;
        TLabel *StandardabwLabel1;
        TPanel *Panel2;
        TLabel *Label2;
        TPanel *Panel1;
        TLabel *Label1;
        TRadioGroup *RadioGroup1;
        TRadioGroup *RadioGroup2;
        TGroupBox *GroupBox1;
        TGroupBox *GroupBox7;
        TEdit *Edit4;
        TGroupBox *GroupBox6;
        TEdit *Edit2;
        TGroupBox *GroupBox2;
        TEdit *Min_Wert;
        TEdit *Max_Wert;
        TButton *UseMinMax;
        TEdit *Max_Schubladen;
        TChart *Chart1;
        TAreaSeries *Series2;
        TAreaSeries *Series3;
        TAreaSeries *Series4;
        TRadioGroup *RadioGroupSensitivityParameters;
        TRadioGroup *RadioGroupOutputParameters;
        TTabSheet *AnthillPlot;
        TGroupBox *GroupBox3;
        TRadioGroup *RadioGroup5;
        TChart *AnthillChart1;
        TRadioGroup *RadioGroup6;
        TGroupBox *GroupBox10;
        TGroupBox *GroupBox13;
        TEdit *Min_Wert_XAxis;
        TEdit *Max_Wert_XAxis;
        TButton *UseMinMaxXAxis;
        TPointSeries *AnthillSeries1;
        TGroupBox *GroupBox11;
        TEdit *Min_Wert_YAxis;
        TEdit *Max_Wert_YAxis;
        TButton *UseMinMaxYAxis;
        TGroupBox *GroupBox12;
        TButton *ReplotSensitivity;
        TGroupBox *GroupBox14;
        TPanel *Panel5;
        TLabel *Label15;
        TPanel *Panel6;
        TLabel *Label16;
        TMenuItem *N5;
        TMenuItem *CutCorrelation1;
        TGroupBox *GroupBox15;
        TEdit *NumberofRaster;
        TMenuItem *Test1;
        TLineSeries *AnthillSeries2;
        TPanel *Panel3;
        TChart *SensitivityChart1;
        TBarSeries *SensitivitySeries2;
        TBarSeries *SensitivitySeries1;
        TMemo *SensitivityMemo1;
        TButton *ClearSensitivity;
        TGroupBox *GroupBox5;
        TEdit *Sens_Min_Wert_YAxis;
        TEdit *Sens_Max_Wert_YAxis;
        TButton *Button1;
        TMenuItem *Test2;
        TTabSheet *ParameterVariation;
        TPanel *Panel4;
        TMemo *Memo2;
        TRadioGroup *Parameter_Y_Achse;
        TGroupBox *GroupBox9;
        TButton *Button2;
        TButton *Button3;
        TRadioGroup *Parameter_X_Achse;
        TGroupBox *GroupBox16;
        TGroupBox *GroupBox18;
        TEdit *Opti_YAxis_Min;
        TEdit *Opti_YAxis_Max;
        TGroupBox *GroupBox17;
        TEdit *Opti_XAxis_Min;
        TEdit *Opti_XAxis_Max;
        TRadioGroup *Optimization_Parameter;
        TSaveDialog *SaveDialog1;
        TGroupBox *GroupBox19;
        TEdit *Opti_Plane_Min;
        TEdit *Opti_Plane_Max;
        TButton *Set_min_max;
        TButton *Copy4;
        TMenuItem *N7;
        TMenuItem *ShowError1;
        TButton *DoButton;
        TButton *SensitivityButton2;
        TMenuItem *N8;
        TMenuItem *autumn1;
        TMenuItem *blue1;
        TMenuItem *bone1;
        TMenuItem *cool1;
        TMenuItem *copper1;
        TMenuItem *gray1;
        TMenuItem *green1;
        TMenuItem *hot1;
        TMenuItem *jet1;
        TMenuItem *pink1;
        TMenuItem *rainbow1;
        TMenuItem *red1;
        TMenuItem *spring1;
        TMenuItem *summer1;
        TMenuItem *winter1;
        TMenuItem *Results2;
        TGroupBox *Accuracy;
        TScrollBar *ScrollBar11;
        TScrollBar *ScrollBar12;
        TGroupBox *Zoom;
        TScrollBar *ScrollBar10;
        TScrollBar *ScrollBar9;
        TGroupBox *Legend;
        TScrollBar *ScrollBar3;
        TScrollBar *ScrollBar4;
        TScrollBar *ScrollBar7;
        TScrollBar *ScrollBar8;
        TScrollBar *ScrollBar13;
        TScrollBar *ScrollBar14;
        TScrollBar *ScrollBar1;
        TScrollBar *ScrollBar2;
        TScrollBar *ScrollBar5;
        TScrollBar *ScrollBar6;
        TMenuItem *CorrelationAnalysis2;
        TMenuItem *nDimInterpolation1;
        TGroupBox *GroupBox20;
        TScrollBar *ScrollBar15;
        TGroupBox *GroupBox21;
        TEdit *Min_Value_Sensi;
        TEdit *Max_Value_Sensi;
        TButton *UseMeanSensi;
        TEdit *Mean_Value_Sensi;
        TButton *ResetMeanSensi;
        TEdit *Toler_Value_Sensi;
        TRadioGroup *AnzahlParameterRadioGroup;
        TChart *Chart2;
        TButton *CalculateButton;
        TPointSeries *Series7;
        TCheckBox *PlotValuesCheckBox;
        TMenuItem *Bars1;
        TAreaSeries *Series5;
        TAreaSeries *Series6;
        TChart *AccuracyChart;
        TPointSeries *AccuracySeries1;
        TChart *AccuracyChart2;
        TPointSeries *AccuracySeries2;
        TCheckBox *PlotValueCheckBox2;
        TMenuItem *N9;
        TMenuItem *InputEqualizer1;
        TCheckBox *UseEqualizerCheckBox1;
        TMenuItem *ParetoAnalysis1;
        TPointSeries *Series8;
        TCheckBox *ValidateCheckBox;
        TRadioGroup *OutputYAxisRadioGroup;
        TRadioGroup *OutputXAxisRadioGroup;
        TPointSeries *Series9;
        TPointSeries *Series10;
        TMenuItem *Bars2;
        TAreaSeries *Series1;
        TBarSeries *Series11;
        TBarSeries *Series12;
        TBarSeries *Series13;
        TBarSeries *Series14;
        TBarSeries *Series15;
        TBarSeries *Series16;
        TButton *Copy2;
        TButton *Copy1;
        TButton *DistributionReplot;
        TButton *Copy3;
        TButton *ReplotAnthill;
        TButton *Correlation;
        TMenuItem *N6;
        TMenuItem *CopytoFile1;
        TMenuItem *N10;
        TMenuItem *ChangePositionofLegend1;
        TMenuItem *PlotAdditionalInformation;
        TTabSheet *Optimisation;
        TPanel *DOELeftPanel;
        TGroupBox *ExperimenceResultsGroupBox;
        TRadioGroup *ExperimenceParaGroupBox;
        TPanel *Panel7;
        TLabel *ExPLabel;
        TLabel *ExPValue;
        TGroupBox *GroupBox22;
        TScrollBar *ExAccuracyScrollBar;
        TChart *AccuracyChart3;
        TPointSeries *ExAccuracySeries;
        TGroupBox *GroupBox8;
        TButton *Copy5;
        TButton *ExReplot;
        TButton *ClearAll;
        TLabel *LoOValue;
        TLabel *LoOLabel;
        TMenuItem *LeaveOneOutSingle;
        TTabSheet *RateShaping;
        TGroupBox *GroupBox23;
        TButton *Copy6;
        TButton *Button5;
        TButton *LoadRates;
        TChart *RatesChart;
        TLineSeries *LineSeries1;
        TMenuItem *LoadRates1;
        TEdit *FromEdit1;
        TEdit *NumberEdit1;
        TButton *Button4;
        TButton *ClearRates;
        TEdit *RateEdit1;
        TEdit *iEdit1;
        TButton *PlotEquaRate;
        TButton *UseEqua;
        TMenuItem *Solver1;
        TMenuItem *SolverSettings1;
        TEdit *StepEdit1;
        TEdit *iColorEdit;
        TEdit *AnzahlColorEdit;
        TMenuItem *ShowValues1;
        TMenuItem *N11;
        TMenuItem *LoadTestData;
        TTabSheet *ValidateTestParameters;
        TGroupBox *GroupBox24;
        TButton *Copy7;
        TButton *ValidateReplot;
        TPanel *ValiLeftPanel;
        TRadioGroup *ValiParaGroupBox;
        TGroupBox *GroupBox25;
        TScrollBar *ValiAccuracyScrollBar;
        TChart *ValiAccuracyChart;
        TPointSeries *ValiAccuracySeries;
        TButton *ClearAll7;
        TPageControl *PageControl2;
        TTabSheet *CompareDataTabSheet1;
        TTabSheet *DifferenceTabSheet1;
        TTabSheet *LearningProgressTabSheet1;
        TChart *ValidateChart1;
        TLineSeries *ValiSeries1;
        TLineSeries *ValiSeries2;
        TChart *ValidateChart2;
        TLineSeries *DiffSeries1;
        TChart *ValidateChart3;
        TLineSeries *LearnSeries1;
        TMenuItem *ShowRecalcData1;
        TMenuItem *ShowFocus1;
        TCheckBox *HoldCheckBox;
        TCheckBox *ShowGridCheckBox1;
        TButton *ScaleAxes;
        TMenuItem *LoadGeometrries1;
        TGroupBox *NumberOfTrainingDataGroupBox;
        TEdit *NumberOfTrainingData;
        TButton *LearnProgressButton;
        TProgressBar *ValidationProgressBar1;
        TGroupBox *OptimisationProgressGroupBox;
        TProgressBar *OptimisationProgressBar;
        TGroupBox *InputParaGroupBox;
        TChart *LegendenChart;
        TLineSeries *ReferenceLearnSeries1;
        TSpeedButton *KeepReferenceButton;
        TCheckBox *PlotSuppPointsCheckBox1;
        TMenuItem *LeaveOneOutAll;
        TMenuItem *CheckNumberOfSupportingPoints;
        TRadioGroup *ErrorType;
        TMenuItem *HelpContext1;
        TMenuItem *N12;
        TLineSeries *Series17;
        TLineSeries *Series18;
        TMenuItem *N13;
        TMenuItem *ShowReferenceCurve1Para;
        TMenuItem *N14;
        TMenuItem *SaveResults1;
        TLineSeries *Series19;
        TMenuItem *CalculateReference1Para1;
        TMenuItem *ClearReference1Para1;
        TMenuItem *GenerateGrid1;
        TMenuItem *N15;
        TGroupBox *LoadingDataGroupBox;
        TProgressBar *LoadingDataProgressBar;

        void __fastcall LoadData1Click(TObject *Sender);
        void __fastcall Exit1Click(TObject *Sender);
        void __fastcall CopytoClipboard1Click(TObject *Sender);
        void __fastcall HistogrammReplotClick(TObject *Sender);

        void __fastcall CalculateHistogram(THistoResult *HistRes_, TDimPara *DPara_, int iParameter, int GrenzParameter, double Grenze,
                                           double *mean, double *deviation, double *min_val, double *max_val);

        void __fastcall CalculateCut(TDimPara *CutPara_, TDimPara *DPara_, int xParameter, int yParameter, double AnzahlRaster);

        void __fastcall About1Click(TObject *Sender);
        void __fastcall UseMinMaxClick(TObject *Sender);
        void __fastcall Mittelwertangeben1Click(TObject *Sender);
        void __fastcall WhichFile1Click(TObject *Sender);
        void __fastcall CorrelationAnalysis1Click(TObject *Sender);

        void __fastcall Copy2Click(TObject *Sender);
        void __fastcall Copy3Click(TObject *Sender);
        void __fastcall ReplotAnthillClick(TObject *Sender);
        void __fastcall UseMinMaxXAxisClick(TObject *Sender);
        void __fastcall UseMinMaxYAxisClick(TObject *Sender);
        void __fastcall Test1Click(TObject *Sender);
        void __fastcall ClearSensitivityClick(TObject *Sender);
        void __fastcall Button1Click(TObject *Sender);
        void __fastcall CorrelationClick(TObject *Sender);

        void __fastcall SensitivityWithCutCorrelation(TObject *Sender);
        void __fastcall SensitivityWithCorrelationAnalysis(TObject *Sender);
        void __fastcall SingleSensitivityWithNDimInterpolation(TObject *Sender);

        void __fastcall ReplotSensitivityClick(TObject *Sender);

        void __fastcall OpenGLAPPanelInit(TObject *Sender);
        void __fastcall OpenGLAPPanelResize(TObject *Sender);

        void __fastcall PlotLoadSlipBtnClick(TObject *Sender);
        void __fastcall ResPlotPaint(TObject *Sender);
        void __fastcall OptimizationWithCorrelationAnalysis(TObject *Sender);
        void __fastcall Optimization_ParameterClick(TObject *Sender);
        void __fastcall Copy4Click(TObject *Sender);
        void __fastcall Set_min_maxClick(TObject *Sender);
        void __fastcall CorrelationWithInterpolationOneParameter(TObject *Sender);
        void __fastcall CorrelationWithInterpolationTwoParameter(TObject *Sender);
        void __fastcall CorrelationWithInterpolationForParetoAnalysis(TObject *Sender);
        void __fastcall DoButtonClick(TObject *Sender);
        void __fastcall SensitivityWithInterpolation(TObject *Sender);

        void __fastcall mlPalette(double color, double rgb[], TObject *Sender);
        void __fastcall SetMinMaxMeanSensiClick(TObject *Sender);
        void __fastcall ResetMeanSensiClick(TObject *Sender);
        void __fastcall UseMeanSensiClick(TObject *Sender);
        void __fastcall Toler_Value_SensiChange(TObject *Sender);
        void __fastcall InputEqualizer1Click(TObject *Sender);
        void __fastcall AnzahlParameterRadioGroupClick(TObject *Sender);
        void __fastcall OutputYAxisRadioGroupClick(TObject *Sender);
        void __fastcall OutputXAxisRadioGroupClick(TObject *Sender);
        void __fastcall ShowError1Click(TObject *Sender);

        void __fastcall DoError(AnsiString msgString);
        void __fastcall ChangePositionofLegend1Click(TObject *Sender);
        void __fastcall PlotAdditionalInformationClick(TObject *Sender);
        void __fastcall GenerateDOEMonitor(TObject *Sender);
        void __fastcall Copy5Click(TObject *Sender);

        void __fastcall CorrelationWithInterpolationForExperiencePara(TObject *Sender);
        void __fastcall ExReplotClick(TObject *Sender);
        void __fastcall ClearAllClick(TObject *Sender);
        void __fastcall ExperienceParaGroupBoxClick(TObject *Sender);
        void __fastcall InitExArrayPointerClick(TObject *Sender);
        void __fastcall LeaveOneOutSingleClick(TObject *Sender);
        void __fastcall LeaveOneOutAllClick(TObject *Sender);
        void __fastcall LoadRates1Click(TObject *Sender);
        void __fastcall Copy6Click(TObject *Sender);
        void __fastcall LoadRates2Click(TObject *Sender);
        void __fastcall ClearRatesClick(TObject *Sender);

        void __fastcall RateEinlesen(int IntRate, AnsiString RatesBaseName, TDimPara *IntRatePara, TObject *Sender);
        void __fastcall DimRatesClick(int AnzahlRaten, TObject *Sender);

        void __fastcall ColorBerechnen(int Blau, int Gruen, int Rot, TColor *RColor);
        void __fastcall RatePlotten(int nRate, int IntRate, int AnzahlRaten, TDimPara *IntRatePara, TObject *Sender);
        void __fastcall RatePlotten(int nRate, int IntRate, int AnzahlRaten, TDimPara *IntRatePara, int nRateColor, int AnzahlRateColor, TObject *Sender);
        void __fastcall PlotEquaRateClick(TObject *Sender);
        void __fastcall UseEquaClick(TObject *Sender);
        void __fastcall SolverSettings1Click(TObject *Sender);
        void __fastcall ShowValues1Click(TObject *Sender);
        int  __fastcall ReadParaDataClick(TDimPara *IntPara_, AnsiString Intfilename_, TObject *Sender);
        int  __fastcall GenerateParaDataClick(TDimPara *IntPara_, AnsiString Intfilename_, TObject *Sender);        
        void __fastcall LoadTestDataClick(TObject *Sender);
        void __fastcall Copy7Click(TObject *Sender);
        void __fastcall ValidateReplotClick(TObject *Sender);
        void __fastcall ClearAll7Click(TObject *Sender);
        void __fastcall ScaleAxesClick(TObject *Sender);
        void __fastcall LoadGeometrries1Click(TObject *Sender);
        void __fastcall AnthillSeries1Click(TChartSeries *Sender, int ValueIndex, TMouseButton Button, TShiftState Shift, int X, int Y);
        void __fastcall LearnProgressButtonClick(TObject *Sender);
        void __fastcall KeepReferenceButton1Click(TObject *Sender);
        void __fastcall KeepReferenceButtonClick(TObject *Sender);
        void __fastcall ChangeTrackBarPosition(TObject *Sender);
        void __fastcall ChangeLValueField(TObject *Sender);
        void __fastcall DeleteExArrayPointerClick(TObject *Sender);
        void __fastcall CheckNumberOfSupportingPointsClick(TObject *Sender);
        void __fastcall HelpContext1Click(TObject *Sender);
        void __fastcall ShowReferenceCurve1ParaClick(TObject *Sender);
        void __fastcall SaveResults1Click(TObject *Sender);
        void __fastcall ClearReference1Para1Click(TObject *Sender);
        void __fastcall GenerateGrid1Click(TObject *Sender);

private:	// Anwender-Deklarationen

       // Dynamische Arrays fuer DOE

       typedef DynamicArray< TTrackBar* > TrackDinam;
       TrackDinam s_array;
       int actualTrackBarIndex;


       typedef DynamicArray< TLabel* > LabelDinam;
       LabelDinam lname_array;

       typedef DynamicArray< TEdit* > EditDinam;
       EditDinam lvalue_array;

       typedef DynamicArray< TLabel* > LabelDinam;
       LabelDinam lmin_array;

       typedef DynamicArray< TLabel* > LabelDinam;
       LabelDinam lmax_array;

       typedef DynamicArray< TLabel* > LabelDinam;
       LabelDinam lmean_array;

       typedef DynamicArray< TChart* > ChartDinam;
       ChartDinam lchart_array;

       typedef DynamicArray< TPointSeries* > PSeries;
       PSeries lpointseries_array;

       typedef DynamicArray< TPointSeries* > PSeries;
       PSeries lpointrecalcseries_array;

       typedef DynamicArray< TPointSeries* > PSeries;
       PSeries lfocusseries_array;

       typedef DynamicArray< TPointSeries* > PSeries;
       PSeries lcrossseries_array;

       typedef DynamicArray< TLineSeries* > LSeries;
       LSeries llineseries_array;

       typedef DynamicArray< TLineSeries* > LSeries;
       LSeries llineseries_array_VarPlus;

       typedef DynamicArray< TLineSeries* > LSeries;
       LSeries llineseries_array_VarMinus;

       typedef DynamicArray< TLineSeries* > LSeries;
       LSeries lfocuslineseries_array_X;

       typedef DynamicArray< TLineSeries* > LSeries;
       LSeries lfocuslineseries_array_Y;

       typedef DynamicArray< TLineSeries* > LSeries;
       LSeries lRatenseries_array;


       typedef DynamicArray< TDimPara* > DParaAra;
       DParaAra lDPara_array;

       TDimPara *InternalPara_;



public:		// Anwender-Deklarationen

       int LeafOneOutIndex;
       int min_index_abstandsv;
       int Neue_Anzahl_Raten;

       bool ShowReferenceCurve;
       int  ShowCurveFrom;
       int  ShowCurveTo;

       double Result;       

       int    Kern_Funktion__, solution_resolution__;
       double sigma_Gabriel__;
       bool   recalc_sigma__;


        __fastcall TReasonsForm(TComponent* Owner);

        TDimPara     *CutPara_;
        TDimPara     *MeanPara_;
        TDimPara     *SensiPara_;

        T2DResPlot   *ResPlot;

        TFullPara    *Para_;
        TDimPara     *DPara_;
        TDimPara     *NormPara_;
        TDimPara     *TestPara_;        
        THistoResult *HistRes_;
        TStringList  *MittelwertStrList;
        TDimPara     *Rate_;
        TDimPara     *RecalcValiPara_;
        TDimPara     *LoOValiPara_;
        TDimPara     *CsPValiPara_;
        TSolutionListe *Stuetzpunkte_;

        AnsiString filename;
        AnsiString RatesBaseName;
        AnsiString GeometryBaseName;

        char version_no[20];        //version number
        char version_date[20];      //version date

        int PickFormHeight;
        int PickFormWidth;
        int AnzahlPicks;

        TPickListe *Liste_;
};
//---------------------------------------------------------------------------
extern PACKAGE TReasonsForm *ReasonsForm;
//---------------------------------------------------------------------------
extern AnsiString convertToDecSep(AnsiString slStr);
//---------------------------------------------------------------------------
extern void GaussElimination(double A[][7], double b[], double x[], int n);
//---------------------------------------------------------------------------
extern void polyfit(double x[], double y[], double p[2], int n);
//---------------------------------------------------------------------------
extern void polcoe(float x[], float y[], int n, float cof[]);
extern float *vector(long nl, long nh);
extern void free_vector(float *v, long nl, long nh);
extern void nrerror(char error_text[]);
//---------------------------------------------------------------------------
#endif

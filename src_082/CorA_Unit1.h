//----------------------------------------------------------------------------
#ifndef CorA_Unit1H
#define CorA_Unit1H
//----------------------------------------------------------------------------
//#include <vcl\System.hpp>
//#include <vcl\Windows.hpp>
//#include <vcl\SysUtils.hpp>
//#include <vcl\Classes.hpp>
//#include <vcl\Graphics.hpp>
//#include <vcl\StdCtrls.hpp>
//#include <vcl\Forms.hpp>
//#include <vcl\Controls.hpp>
//#include <vcl\Buttons.hpp>
//#include <vcl\ExtCtrls.hpp>
//----------------------------------------------------------------------------
#include <math.h>
//----------------------------------------------------------------------------
#include "pdata.h"
//#include <Chart.hpp>
//#include <Series.hpp>
//#include <TeEngine.hpp>
//#include <TeeProcs.hpp>
//----------------------------------------------------------------------------
#include "linpack.h"
#include <VclTee.TeeGDIPlus.hpp>
#include <System.Classes.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <VCLTee.Chart.hpp>
#include <VCLTee.Series.hpp>
#include <VCLTee.TeEngine.hpp>
#include <VCLTee.TeeProcs.hpp>
//---------------------------------------------------------------------------
class TCorrelationAnalysisDlg : public TForm
{
__published:        
	TButton *OKBtn;
	TButton *CancelBtn;
	TBevel *Bevel1;
        TGroupBox *FromToGroupBox;
        TEdit *FromParaEdit;
        TEdit *ToParaEdit;
        TLabel *Label1;
        TMemo *Memo1;
        TButton *StartAnalysisButton;
        TChart *Chart1;
        TAreaSeries *Series1;
        TAreaSeries *Series2;
        TAreaSeries *Series3;
        TAreaSeries *Series4;
        TAreaSeries *Series5;
        TAreaSeries *Series6;
        void __fastcall StartAnalysisButtonClick(TObject *Sender);
        void __fastcall OKBtnClick(TObject *Sender);
private:
        int    GrenzParameter;
        double Grenze;
public:
        TDimPara *DPara_;
        TDimPara *NormPara_;
        THistoResult *HistRes_;        

        TDimPara *DParaIn_;
        TDimPara *DParaOut_;

	virtual __fastcall TCorrelationAnalysisDlg(TDimPara* DPara_, int GrenzParameter_, double Grenze_, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TCorrelationAnalysisDlg *CorrelationAnalysisDlg;
//----------------------------------------------------------------------------
extern void normParameter(TDimPara *NormPara_, int NormIndex, TDimPara *DPara_, int iParameter1, double *mean1, int iParameter2, double *mean2);
extern void resetStatistics(TDimPara *DPara_);
extern void getStatistics(TDimPara *DPara_, int PlotParameter, double *mean, double *deviation, double *min_val, double *max_val);
extern void ColumnMinusValue(TDimPara *DParaIn_, int iInParameter, TDimPara *DParaOut_, int iOutParameter, double Value);
extern void MatrixAddOnes(TDimPara *DPara_);
extern void ExtraktMatrix(TDimPara *DPara_, double a[]);
//----------------------------------------------------------------------------
extern void ExtractVector(TDimPara *DPara_, double b[], int *n, int iPara);
extern void ExtractMatrix(TDimPara *DPara_, double a[], int *lda, int *n);
extern void LoeseGleichungssystem(double a[], double b[], double x[], int lda, int n);
extern void KorrelationsAnalyse1(TDimPara *DPara_, int Index_rechteSeite, TDimPara *MeanPara_, TDimPara *SensiPara_, double steigung[], double *axenabschnitt, double *rquadrat, double EinzelFehler[], double schaetzer[], TPointSeries *Series1);
extern void KorrelationsAnalyse2(TDimPara *DPara_, int Index_rechteSeite, TDimPara *MeanPara_, TDimPara *SensiPara_, double steigung[], double *axenabschnitt, double *rquadrat, double EinzelFehler[], double schaetzer[]);

extern void DoOptimization(TDimPara *DPara_, int Index_rechteSeite, TDimPara *MeanPara_, TDimPara *SensiPara_, double steigung[], double schaetzer[],
                           int OptiPara1Index, double OptiPara1Value, int OptiPara2Index, double OptiPara2Value );

extern double Abstandsmethode( int Index_rechteSeite, TDimPara *DPara_, TDimPara *SensiPara_, int SensiIndex, TDimPara *NormPara_, TDimPara *MeanPara_, int anzahl_stuetzstellen, double *mittlereEntfernung, int LeaveOutParaFrom, int LeaveOutParaTo, int *min_index_abstandsv, int Kern_Funktion, double sigma_Gabriel, TSolutionListe *Stuetzpunkte_ );
extern double Normieren( double Value, double min_val, double max_val);
extern int CopyDimParameter( TDimPara *OutPara_, TDimPara *InPara_);
extern int CopyDimParameterWithoutValues( TDimPara *OutPara_, TDimPara *InPara_);
//----------------------------------------------------------------------------
#endif    

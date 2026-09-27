//---------------------------------------------------------------------------

#ifndef LoOAllDlgUnitH
#define LoOAllDlgUnitH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//#include <Chart.hpp>
//#include <ExtCtrls.hpp>
//#include <Series.hpp>
//#include <TeEngine.hpp>
//#include <TeeProcs.hpp>
//---------------------------------------------------------------------------
#include "pdata.h"
#include "math.h"
#include <Vcl.ExtCtrls.hpp>
#include <VCLTee.Chart.hpp>
#include <VCLTee.Series.hpp>
#include <VclTee.TeeGDIPlus.hpp>
#include <VCLTee.TeEngine.hpp>
#include <VCLTee.TeeProcs.hpp>
//---------------------------------------------------------------------------
class TLoOAllDlg : public TForm
{
__published:	// Von der IDE verwaltete Komponenten
        TGroupBox *GroupBox1;
        TChart *LoOChart1;
        TPointSeries *LoOSeries1;
        TGroupBox *GroupBox2;
        TButton *OKBtn;
        TButton *CancelBtn;
        TLineSeries *DiagonaleSeries1;
        TButton *ButtonCopy;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall CopyBtnClick(TObject *Sender);
private:	// Anwender-Deklarationen
        TStringList *StrList;
public:		// Anwender-Deklarationen
        __fastcall TLoOAllDlg( int OptiPara1Index, TDimPara *DPara_, TDimPara *LoOValiPara_, TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLoOAllDlg *LoOAllDlg;
//---------------------------------------------------------------------------
#endif

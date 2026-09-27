//---------------------------------------------------------------------------

#ifndef CheckNSupPUnitH
#define CheckNSupPUnitH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//#include <Chart.hpp>
#include <ExtCtrls.hpp>
//#include <Series.hpp>
//#include <TeEngine.hpp>
//#include <TeeProcs.hpp>
//---------------------------------------------------------------------------
#include "pdata.h"
#include <math.h>
#include <VCLTee.Chart.hpp>
#include <VclTee.TeeGDIPlus.hpp>
#include <VCLTee.Series.hpp>
#include <VCLTee.TeEngine.hpp>
#include <VCLTee.TeeProcs.hpp>
//---------------------------------------------------------------------------
class TCheckNSupPDlg : public TForm
{
__published:	// Von der IDE verwaltete Komponenten
        TGroupBox *GroupBox1;
        TGroupBox *GroupBox2;
        TButton *OKBtn;
        TButton *CancelBtn;
        TButton *ButtonCopy;
        TChart *CsPChart1;
        TBarSeries *CsPSeries1;
        void __fastcall ButtonCopyClick(TObject *Sender);
private:	// Anwender-Deklarationen
public:		// Anwender-Deklarationen
        __fastcall TCheckNSupPDlg( int OptiPara1Index, TDimPara *CsPValiPara_, TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TCheckNSupPDlg *CheckNSupPDlg;
//---------------------------------------------------------------------------
#endif

//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "CheckNSupPUnit.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TCheckNSupPDlg *CheckNSupPDlg;
//---------------------------------------------------------------------------
__fastcall TCheckNSupPDlg::TCheckNSupPDlg( int OptiPara1Index, TDimPara *CsPValiPara_, TComponent* Owner)
        : TForm(Owner)
{
    int IndexSupportingPoints;

    CsPSeries1->AddBar(0,"",clRed); // 0-Saeule hinzufuegen
    double mini, maxi, div_min_max;

    mini = +1.e+6;
    maxi = -1.e+6;
    for (IndexSupportingPoints=0; IndexSupportingPoints<CsPValiPara_->NumberofValues; IndexSupportingPoints++)
    {
       if (CsPValiPara_->Value[OptiPara1Index][IndexSupportingPoints]<mini)
       mini = CsPValiPara_->Value[OptiPara1Index][IndexSupportingPoints];

       if (CsPValiPara_->Value[OptiPara1Index][IndexSupportingPoints]>maxi)
       maxi = CsPValiPara_->Value[OptiPara1Index][IndexSupportingPoints];
    };
    div_min_max = maxi-mini;

    CsPChart1->LeftAxis->Minimum = mini-(div_min_max*0.1);
    CsPChart1->LeftAxis->Maximum = maxi+(div_min_max*0.1);
    CsPChart1->LeftAxis->Title->Caption   = CsPValiPara_->Names[OptiPara1Index] + " (Leave-One-Out Error)";

    CsPChart1->BottomAxis->Minimum = 0;
    CsPChart1->BottomAxis->Maximum = CsPValiPara_->NumberofValues + 2;
    CsPChart1->BottomAxis->Title->Caption = "number of supporting points /-";

    for (IndexSupportingPoints=0; IndexSupportingPoints<CsPValiPara_->NumberofValues; IndexSupportingPoints++)
    {
       CsPSeries1->AddBar(CsPValiPara_->Value[OptiPara1Index][IndexSupportingPoints],"",clRed);
    };

};

//---------------------------------------------------------------------------
void __fastcall TCheckNSupPDlg::ButtonCopyClick(TObject *Sender)
{
    CsPChart1->CopyToClipboardMetafile(true);
}
//---------------------------------------------------------------------------

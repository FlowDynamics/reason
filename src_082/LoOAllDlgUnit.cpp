//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "LoOAllDlgUnit.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TLoOAllDlg *LoOAllDlg;
//---------------------------------------------------------------------------
__fastcall TLoOAllDlg::TLoOAllDlg( int OptiPara1Index, TDimPara *DPara_, TDimPara *LoOValiPara_, TComponent* Owner)
        : TForm(Owner)
{
    StrList = new TStringList;

    int LeafOneOutIndex, abw_index;
    double abw_value;

    DiagonaleSeries1->AddXY(DPara_->min[OptiPara1Index], DPara_->min[OptiPara1Index]);
    DiagonaleSeries1->AddXY(DPara_->max[OptiPara1Index], DPara_->max[OptiPara1Index]);

    LoOChart1->LeftAxis->Maximum = 1.E+8;
    LoOChart1->LeftAxis->Minimum = DPara_->min[OptiPara1Index];
    LoOChart1->LeftAxis->Maximum = DPara_->max[OptiPara1Index];
    LoOChart1->BottomAxis->Maximum = 1.E+8;
    LoOChart1->BottomAxis->Minimum = DPara_->min[OptiPara1Index];
    LoOChart1->BottomAxis->Maximum = DPara_->max[OptiPara1Index];

    LoOChart1->LeftAxis->Title->Caption = DPara_->Names[OptiPara1Index] + " (Sim.)";
    LoOChart1->BottomAxis->Title->Caption = DPara_->Names[OptiPara1Index] + " (Meas.)";

    abw_index = 0;
    abw_value = 0;
    for (LeafOneOutIndex=0; LeafOneOutIndex<DPara_->NumberofValues; LeafOneOutIndex++)
    {
       LoOSeries1->AddXY(DPara_->Value[OptiPara1Index][LeafOneOutIndex], LoOValiPara_->Value[OptiPara1Index][LeafOneOutIndex]);

       abw_value += fabs(DPara_->Value[OptiPara1Index][LeafOneOutIndex]-LoOValiPara_->Value[OptiPara1Index][LeafOneOutIndex]);
       abw_index++;
    };

    if (abw_index>0)
    {
       StrList->Clear();
       StrList->Add("Leave-One-Out Error: " + FloatToStrF(abw_value/(double)abw_index,ffGeneral,6,6 ));      // String zu Liste hinzufuegen

       LoOChart1->Title->Text = StrList;
    };
};

//---------------------------------------------------------------------------

void __fastcall TLoOAllDlg::OKBtnClick(TObject *Sender)
{
    LoOSeries1->Clear();
    DiagonaleSeries1->Clear();

    delete StrList;
};

//---------------------------------------------------------------------------
void __fastcall TLoOAllDlg::CopyBtnClick(TObject *Sender)
{
    LoOChart1->CopyToClipboardMetafile(true);
}
//---------------------------------------------------------------------------

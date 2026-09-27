//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "ShowReferenceCurveUnit.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TShowReferenceCurveDlg *ShowReferenceCurveDlg;
//---------------------------------------------------------------------------
__fastcall TShowReferenceCurveDlg::TShowReferenceCurveDlg(bool *ShowReferenceCurve,
                                                          int  *ShowCurveFrom,
                                                          int  *ShowCurveTo,
                                                          TComponent* Owner) : TForm(Owner)
{
   InternalShowReferenceCurve = ShowReferenceCurve;
   InternalShowCurveFrom      = ShowCurveFrom;
   InternalShowCurveTo        = ShowCurveTo;

   ShowReferenceCurveCheckBox1->Checked = *InternalShowReferenceCurve;
   ShowCurveFromEdit->Text  = IntToStr(*InternalShowCurveFrom+1);
   ShowCurveToEdit->Text    = IntToStr(*InternalShowCurveTo+1);
};
//---------------------------------------------------------------------------
void __fastcall TShowReferenceCurveDlg::OKBtnClick(TObject *Sender)
{
   *InternalShowReferenceCurve = ShowReferenceCurveCheckBox1->Checked;
   *InternalShowCurveFrom      = StrToInt(ShowCurveFromEdit->Text)-1;
   *InternalShowCurveTo        = StrToInt(ShowCurveToEdit->Text  )-1;
}
//---------------------------------------------------------------------------
void __fastcall TShowReferenceCurveDlg::CancelBtnClick(TObject *Sender)
{
  *InternalShowReferenceCurve = false;
  *InternalShowCurveFrom      = StrToInt(ShowCurveFromEdit->Text)-1;
  *InternalShowCurveTo        = StrToInt(ShowCurveToEdit->Text  )-1;
}
//---------------------------------------------------------------------------

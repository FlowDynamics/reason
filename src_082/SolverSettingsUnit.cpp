//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "SolverSettingsUnit.h"
//---------------------------------------------------------------------
#pragma resource "*.dfm"
TSolverSettingsDlg *SolverSettingsDlg;
//---------------------------------------------------------------------
__fastcall TSolverSettingsDlg::TSolverSettingsDlg(int *Kern_Funktion, double *sigma_Gabriel, int *solution_resolution, TComponent* AOwner)
	: TForm(AOwner)
{
   SigmaGabrielEdit1->Text = FloatToStr(*sigma_Gabriel);
   SolutionResolutionEdit1->Text = IntToStr(*solution_resolution);
   SolutionResolutionScrollBar1->Position = *solution_resolution;

   KFunctionRadioGroup1->Items->Add("distance-methode");
   KFunctionRadioGroup1->Items->Add("gauss-methode");
   KFunctionRadioGroup1->ItemIndex = *Kern_Funktion;

   Kern_Funktion___ = Kern_Funktion;
   sigma_Gabriel___ = sigma_Gabriel;

   solution_resolution___ = solution_resolution;
};

//---------------------------------------------------------------------

void __fastcall TSolverSettingsDlg::OKBtnClick(TObject *Sender)
{
   *Kern_Funktion___       = KFunctionRadioGroup1->ItemIndex;
   *sigma_Gabriel___       = StrToFloat(SigmaGabrielEdit1->Text);
   *solution_resolution___ = StrToInt(SolutionResolutionEdit1->Text);
};

//---------------------------------------------------------------------------

void __fastcall TSolverSettingsDlg::SolutionResolutionScrollBar1Change(
      TObject *Sender)
{
   SolutionResolutionEdit1->Text = IntToStr(SolutionResolutionScrollBar1->Position);
}
//---------------------------------------------------------------------------


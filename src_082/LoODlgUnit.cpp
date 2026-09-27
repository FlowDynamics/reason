//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "LoODlgUnit.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TLoODlg *LoODlg;
//---------------------------------------------------------------------
__fastcall TLoODlg::TLoODlg(int *LeaveOutParameter, TComponent* AOwner)
	: TForm(AOwner)
{
   InternalLeaveOutParameter = LeaveOutParameter;

   if (*InternalLeaveOutParameter>=0)
   {
      LoOCheckBox1->Checked = true;
      LoOEdit1->Text = IntToStr(*InternalLeaveOutParameter+1);
   } else {
      LoOCheckBox1->Checked = false;
      LoOEdit1->Text = 1;
   };
};

//---------------------------------------------------------------------

void __fastcall TLoODlg::OKBtnClick(TObject *Sender)
{

   if (LoOCheckBox1->Checked)
   {
      *InternalLeaveOutParameter = StrToInt(LoOEdit1->Text)-1;
   } else {
      *InternalLeaveOutParameter = -1;
   };
};

//---------------------------------------------------------------------------

void __fastcall TLoODlg::CancelBtnClick(TObject *Sender)
{
    *InternalLeaveOutParameter = -1;
};

//---------------------------------------------------------------------------


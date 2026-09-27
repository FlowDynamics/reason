//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "CopyDlgUnit.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TExCopyDlg *ExCopyDlg;
//---------------------------------------------------------------------
__fastcall TExCopyDlg::TExCopyDlg( TDimPara *Para_, int *CopyParameter, TComponent* AOwner )
	: TForm(AOwner)
{
    InternalCopyParameter = CopyParameter;

    // Setzen der RadioGroup-Boxen fuer Optimization
    // ---------------------------------------------
    int nPara, i=0;

    for (nPara=1; nPara<Para_->NumberofParameters; nPara++)
      {
           if ( Para_->OutFlag[nPara]==false)
           {
              InputParaGroupBox->Items->Add(Para_->Names[nPara]);
              Internal_index_para[i] = nPara;

              i++;
           }
      };
    InputParaGroupBox->ItemIndex = 0;

}
//---------------------------------------------------------------------

void __fastcall TExCopyDlg::OKBtnClick(TObject *Sender)
{
  // *InternalCopyParameter = InputParaGroupBox->ItemIndex;
   *InternalCopyParameter = Internal_index_para[InputParaGroupBox->ItemIndex];
}
//---------------------------------------------------------------------------

void __fastcall TExCopyDlg::CancelBtnClick(TObject *Sender)
{
   *InternalCopyParameter = -1;
}
//---------------------------------------------------------------------------


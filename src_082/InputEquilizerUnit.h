//----------------------------------------------------------------------------
#ifndef InputEquilizerUnitH
#define InputEquilizerUnitH
//---------------------------------------------------------------------------
#include "pdata.h"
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
//#include <ComCtrls.hpp>
//----------------------------------------------------------------------------
class TInputEquilizerDlg : public TForm
{
__published:
        TPanel *Panel1;
        TButton *OKBtn;
        TButton *CancelBtn;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall CancelBtnClick(TObject *Sender);
private:

  typedef DynamicArray< TTrackBar* > TrackDinam;
  TrackDinam s_array;

  typedef DynamicArray< TLabel* > LabelDinam;
  LabelDinam lname_array;

  typedef DynamicArray< TLabel* > LabelDinam;
  LabelDinam lvalue_array;

  typedef DynamicArray< TLabel* > LabelDinam;
  LabelDinam lmin_array;

  typedef DynamicArray< TLabel* > LabelDinam;
  LabelDinam lmax_array;

  typedef DynamicArray< TLabel* > LabelDinam;
  LabelDinam lmean_array;

  TDimPara *InternalPara_;  

public:
	virtual __fastcall TInputEquilizerDlg(TDimPara *DPara_,  int OffParameter1, int OffParameter2, int OffParameter3, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TInputEquilizerDlg *InputEquilizerDlg;
//----------------------------------------------------------------------------
#endif    

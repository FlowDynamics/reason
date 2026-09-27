//----------------------------------------------------------------------------
#ifndef InputEqualizerUnitH
#define InputEqualizerUnitH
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
#include <ComCtrls.hpp>

#include <IniFiles.hpp>
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <fstream>
//----------------------------------------------------------------------------
class TInputEquilizerDlg : public TForm
{
__published:
        TPanel *Panel1;
        TButton *OKBtn;
        TButton *CancelBtn;
        TButton *MasterBtn;
        TLabel *Label1;
        TButton *ChangeToBinary;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall CancelBtnClick(TObject *Sender);
        void __fastcall FormMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);

        void __fastcall saveEquaFile(AnsiString filename);
        void __fastcall loadEquaFile(AnsiString filename);
        void __fastcall MasterBtnClick(TObject *Sender);
        void __fastcall ChangeToBinaryClick(TObject *Sender);

        int __fastcall CalcTrackBarPos(int index, TTrackBar *TrackBar, TDimPara *IntPara, bool binary,
                                       TLabel *value, TLabel *min, TLabel *mean, TLabel *max,
                                       TObject *Sender);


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

  typedef DynamicArray< TCheckBox* > CheckBoxDinam;
  CheckBoxDinam lbin_array;


  TDimPara *InternalPara_;  

public:
	virtual __fastcall TInputEquilizerDlg(TDimPara *DPara_,  int OffParameter1, int OffParameter2, int OffParameter3, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TInputEquilizerDlg *InputEquilizerDlg;
//----------------------------------------------------------------------------
#endif    

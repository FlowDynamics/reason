//----------------------------------------------------------------------------
#ifndef LoODlgUnitH
#define LoODlgUnitH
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
//----------------------------------------------------------------------------
#include "pdata.h"
#include "math.h"
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TLoODlg : public TForm
{
__published:        
	TButton *OKBtn;
	TButton *CancelBtn;
	TBevel *Bevel1;
        TGroupBox *LoOGroupBox1;
        TCheckBox *LoOCheckBox1;
        TEdit *LoOEdit1;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall CancelBtnClick(TObject *Sender);
private:
        int *InternalLeaveOutParameter;

public:
	virtual __fastcall TLoODlg(int *LeaveOutParameter, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TLoODlg *LoODlg;
//----------------------------------------------------------------------------
#endif    

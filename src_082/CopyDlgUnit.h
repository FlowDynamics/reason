//----------------------------------------------------------------------------
#ifndef CopyDlgUnitH
#define CopyDlgUnitH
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
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//----------------------------------------------------------------------------
class TExCopyDlg : public TForm
{
__published:        
	TButton *OKBtn;
	TButton *CancelBtn;
	TBevel *Bevel1;
        TRadioGroup *InputParaGroupBox;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall CancelBtnClick(TObject *Sender);
private:
        int *InternalCopyParameter;
        int Internal_index_para[100];
public:
	virtual __fastcall TExCopyDlg(TDimPara *Para_, int *CopyParameter, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TExCopyDlg *ExCopyDlg;
//----------------------------------------------------------------------------
#endif    

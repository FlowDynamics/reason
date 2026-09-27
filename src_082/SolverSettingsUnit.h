//----------------------------------------------------------------------------
#ifndef SolverSettingsUnitH
#define SolverSettingsUnitH
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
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
class TSolverSettingsDlg : public TForm
{
__published:        
	TButton *OKBtn;
	TButton *CancelBtn;
	TBevel *Bevel1;
        TGroupBox *SigmaFactorGroupBox1;
        TEdit *SigmaGabrielEdit1;
        TRadioGroup *KFunctionRadioGroup1;
        TGroupBox *GroupBox1;
        TEdit *SolutionResolutionEdit1;
        TScrollBar *SolutionResolutionScrollBar1;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall SolutionResolutionScrollBar1Change(
          TObject *Sender);
private:
        int    *Kern_Funktion___;
        double *sigma_Gabriel___;
        int    *solution_resolution___;

public:
	virtual __fastcall TSolverSettingsDlg(int *Kern_Funktion, double *sigma_Gabriel, int *solution_resolution, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TSolverSettingsDlg *SolverSettingsDlg;
//----------------------------------------------------------------------------
#endif    

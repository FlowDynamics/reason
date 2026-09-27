//---------------------------------------------------------------------------

#ifndef ShowReferenceCurveUnitH
#define ShowReferenceCurveUnitH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TShowReferenceCurveDlg : public TForm
{
__published:	// Von der IDE verwaltete Komponenten
        TBevel *Bevel1;
        TCheckBox *ShowReferenceCurveCheckBox1;
        TGroupBox *LoOGroupBox1;
        TEdit *ShowCurveFromEdit;
        TButton *OKBtn;
        TButton *CancelBtn;
        TEdit *ShowCurveToEdit;
        TLabel *FromLabel;
        TLabel *ToLabel;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall CancelBtnClick(TObject *Sender);
private:	// Anwender-Deklarationen
        bool *InternalShowReferenceCurve;

        int  *InternalShowCurveFrom;
        int  *InternalShowCurveTo;

public:		// Anwender-Deklarationen
//        __fastcall TShowReferenceCurveDlg(TComponent* Owner);
        __fastcall TShowReferenceCurveDlg(bool *ShowReferenceCurve,
                                          int  *ShowCurveFrom,
                                          int  *ShowCurveTo,
                                          TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TShowReferenceCurveDlg *ShowReferenceCurveDlg;
//---------------------------------------------------------------------------
#endif

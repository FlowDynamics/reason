//----------------------------------------------------------------------------
#ifndef ViewGeometryUnitH
#define ViewGeometryUnitH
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
#include <jpeg.hpp>
#include <fstream.h>
#include <ComCtrls.hpp>
//----------------------------------------------------------------------------
#include "pdata.h"
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.StdCtrls.hpp>
//----------------------------------------------------------------------------
class TViewGeometryDlg : public TForm
{
__published:
	TBevel *Bevel1;
        TImage *GeometryImage;
        TLabel *FileNotThereLabel;
        TPanel *Panel1;
        TButton *OKBtn;
        TTrackBar *PickBar1;
        TPanel *Panel2;
        TEdit *IntGeometryNameEdit;
        TEdit *FormHeightEdit;
        TEdit *FormWidthEdit;
        TEdit *NumberPicksEdit;
        TButton *ClearPickButton;
        void __fastcall OKBtnClick(TObject *Sender);
        void __fastcall ClearPickButtonClick(TObject *Sender);
        bool __fastcall LoadGraphicFileClick(int ValueIndex, AnsiString GeometryBaseName, TObject *Sender);
        void __fastcall PickBar1Change(TObject *Sender);
private:
public:

       int *PickFormHeight_;
       int *PickFormWidth_;
       int *AnzahlPicks_;
       int AktuellerValueIndex;       
       TPickListe *IntListe_;
       AnsiString *IntGeometryBaseName_;

       virtual __fastcall TViewGeometryDlg(AnsiString *GeometryBaseName__, int *ValueIndex__,
                                           int *AnzahlPicks, TPickListe *Liste,
                                           int *FormHeight, int *FormWidth, TComponent* AOwner );
};
//----------------------------------------------------------------------------
extern PACKAGE TViewGeometryDlg *ViewGeometryDlg;
//----------------------------------------------------------------------------
#endif    

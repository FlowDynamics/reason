//----------------------------------------------------------------------------
#ifndef InfoUnitH
#define InfoUnitH
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.StdCtrls.hpp>
//----------------------------------------------------------------------------
//#include <vcl\System.hpp>
//#include <vcl\Windows.hpp>
//#include <vcl\SysUtils.hpp>
//#include <vcl\Classes.hpp>
//#include <vcl\Graphics.hpp>
//#include <vcl\Forms.hpp>
//#include <vcl\Controls.hpp>
//#include <vcl\StdCtrls.hpp>
//#include <vcl\Buttons.hpp>
//#include <vcl\ExtCtrls.hpp>
//----------------------------------------------------------------------------
class TAboutBox : public TForm
{
__published:
	TPanel *Panel1;
	TLabel *ProductName;
	TLabel *Version;
	TLabel *Copyright;
	TLabel *Comments;
	TButton *OKButton;
        TPanel *Panel2;
        TImage *ProgramIcon;
private:
public:
	virtual __fastcall TAboutBox(AnsiString VersionsNummer, TComponent* AOwner);
};
//----------------------------------------------------------------------------
extern PACKAGE TAboutBox *AboutBox;
//----------------------------------------------------------------------------
#endif    

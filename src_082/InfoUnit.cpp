//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "InfoUnit.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TAboutBox *AboutBox;
//---------------------------------------------------------------------
__fastcall TAboutBox::TAboutBox(AnsiString VersionsNummer, TComponent* AOwner)
	: TForm(AOwner)
{
  // Info Box
  //---------
  Version->Caption = ("V " + VersionsNummer );

  //Comments->Caption = ("Need a reason?" );
  Comments->Caption = ("No reason, no rhyme." );

}
//---------------------------------------------------------------------

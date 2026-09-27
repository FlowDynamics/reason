//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "ViewGeometryUnit.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TViewGeometryDlg *ViewGeometryDlg;
//---------------------------------------------------------------------
__fastcall TViewGeometryDlg::TViewGeometryDlg(AnsiString *GeometryBaseName__, int *ValueIndex__,
                                              int *AnzahlPicks, TPickListe *Liste,
                                              int *FormHeight, int *FormWidth, TComponent* AOwner)
	: TForm(AOwner)
{
     bool FileIsThere = false;

     IntGeometryBaseName_ = GeometryBaseName__;
     IntListe_ = Liste;

     // Fenster initialisieren
     // ----------------------
     FileNotThereLabel->Visible = false;

     PickFormHeight_ = FormHeight;
     PickFormWidth_  = FormWidth;

     FormHeightEdit->Text = *PickFormHeight_;
     FormWidthEdit->Text  = *PickFormWidth_;


     // TrackBar erstellen
     // ------------------
     *AnzahlPicks = *AnzahlPicks + 1;
     AnzahlPicks_ = AnzahlPicks;

     NumberPicksEdit->Text = *AnzahlPicks_;

     if (*AnzahlPicks_==1) {
         PickBar1->Visible = false;
     } else {
         PickBar1->Visible = true;
         PickBar1->Max = *AnzahlPicks_-1;
         PickBar1->Position = PickBar1->Max;
     };

     // Grafik laden
     // ------------
     FileIsThere = LoadGraphicFileClick(*ValueIndex__, *IntGeometryBaseName_, this);

     // Liste updaten
     // -------------
     if (FileIsThere) {
        IntListe_->Index[*AnzahlPicks-1] = *ValueIndex__;
     } else {
        *AnzahlPicks = *AnzahlPicks - 1;
     };

     this->Height = StrToInt(FormHeightEdit->Text);
     this->Width  = StrToInt(FormWidthEdit->Text);
}

//---------------------------------------------------------------------

void __fastcall TViewGeometryDlg::OKBtnClick(TObject *Sender)
{
     *PickFormHeight_ = ViewGeometryDlg->Height;
     *PickFormWidth_  = ViewGeometryDlg->Width;
};

//---------------------------------------------------------------------------

bool __fastcall TViewGeometryDlg::LoadGraphicFileClick(int ValueIndex, AnsiString GeometryBaseName, TObject *Sender)
{
     bool FileIsThere = false;
     AnsiString Ext, IntGeometryName;
     AktuellerValueIndex = ValueIndex;

     // Filename erstellen
     // ------------------
     Ext = "";
     Ext.cat_sprintf("%04.f",(double)(ValueIndex));
     IntGeometryName = (GeometryBaseName + Ext + ".jpg" );

     this->Caption = "Geometry Nr." + IntToStr(ValueIndex);
     IntGeometryNameEdit->Text = IntGeometryName;

     ifstream FileTest;
     FileTest.open(IntGeometryName.c_str(),ios::in|ios::binary);
     if (FileTest) {
        FileTest.close();
        GeometryImage->Picture->LoadFromFile(IntGeometryName);
        FileIsThere = true;
        FileNotThereLabel->Visible = false;
     } else {
        FileNotThereLabel->Visible = true;
     };

     return FileIsThere;
};

//---------------------------------------------------------------------------

void __fastcall TViewGeometryDlg::ClearPickButtonClick(TObject *Sender)
{
     *AnzahlPicks_ = 0;
     NumberPicksEdit->Text = "1";
     PickBar1->Visible = false;
};

//---------------------------------------------------------------------------

void __fastcall TViewGeometryDlg::PickBar1Change(TObject *Sender)
{
     // Grafik laden
     // ------------
     if (AktuellerValueIndex!=IntListe_->Index[PickBar1->Position])
        LoadGraphicFileClick(IntListe_->Index[PickBar1->Position], *IntGeometryBaseName_, this);
};

//---------------------------------------------------------------------------


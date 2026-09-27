//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "InputEqualizerUnit.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TInputEquilizerDlg *InputEquilizerDlg;
//---------------------------------------------------------------------
__fastcall TInputEquilizerDlg::TInputEquilizerDlg(TDimPara *DPara_, int OffParameter1, int OffParameter2, int OffParameter3, TComponent* AOwner)
	: TForm(AOwner)
{
  InternalPara_ = DPara_;

  int    FrameWidth;
  int    _m_1, _m_2;
  double m_1, m_2;


  s_array.set_length(DPara_->NumberofParameters+1);
  lname_array.set_length(s_array.Length);
  lmin_array.set_length(s_array.Length);
  lmean_array.set_length(s_array.Length);
  lmax_array.set_length(s_array.Length);
  lvalue_array.set_length(s_array.Length);
  lbin_array.set_length(s_array.Length);

  // ini-File lesen, (wenn es da ist)
  loadEquaFile("Equa");


  for (int i=1,di=0; i<s_array.Length; i++)
     {
        if ( DPara_->OutFlag[i]==false)
        {

        FrameWidth = 30+di;
        di+=70;

        // Generate Parameter-Name
        // -----------------------
        lname_array[i]=new TLabel(this);
        lname_array[i]->Top=18;
        lname_array[i]->Left=FrameWidth+5; 
        lname_array[i]->Caption=DPara_->Names[i];
        lname_array[i]->Parent=this;

        lname_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lname_array[i]->Enabled=true;


        // Generate Check Box
        // ------------------
        lbin_array[i]=new TCheckBox(this);
        lbin_array[i]->Left=FrameWidth+15;
        lbin_array[i]->Top=390;
        lbin_array[i]->Visible=true;
        lbin_array[i]->Enabled=true;
        lbin_array[i]->Parent=this;

        lbin_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lbin_array[i]->Enabled=true;


        // Status von Check Box setzen
        // ---------------------------
        lbin_array[i]->Checked=InternalPara_->EquiFlag[i];
        lbin_array[i]->OnClick = ChangeToBinaryClick;


        // Generate Track Bars
        // -------------------
        s_array[i]=new TTrackBar(this);
        s_array[i]->LineSize=1;
        s_array[i]->Left=FrameWidth;
        s_array[i]->Top=40;
        s_array[i]->Width=300;
        s_array[i]->Height=40;
        s_array[i]->SelEnd=0;
        s_array[i]->SelStart=0;
        s_array[i]->Visible=true;
        s_array[i]->Enabled=true;
        s_array[i]->Orientation=trVertical;
        s_array[i]->TickMarks=tmBoth;
        s_array[i]->Parent=this;

        s_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        s_array[i]->Enabled=true;


        // Generate Labels
        // ---------------
        lvalue_array[i]=new TLabel(this);
        lvalue_array[i]->Top=340;
        lvalue_array[i]->Left=FrameWidth+10;
        lvalue_array[i]->Font->Color=clBlue;
    //    lvalue_array[i]->Caption=FloatToStrF(DPara_->EquiValue[i],ffGeneral,4,4);
        lvalue_array[i]->Parent=this;

        lvalue_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lvalue_array[i]->Enabled=true;


        lmin_array[i]=new TLabel(this);
        lmin_array[i]->Top=115;
        lmin_array[i]->Left=FrameWidth+40;
    //    lmin_array[i]->Caption=FloatToStrF(m_1,ffGeneral,4,4);
        lmin_array[i]->Parent=this;

        lmin_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lmin_array[i]->Enabled=true;


        lmean_array[i]=new TLabel(this);
        lmean_array[i]->Top=190;
        lmean_array[i]->Left=FrameWidth+40;
    //    lmean_array[i]->Caption=FloatToStrF(DPara_->mean[i],ffGeneral,4,4);
        lmean_array[i]->Parent=this;

        lmean_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lmean_array[i]->Enabled=true;


        lmax_array[i]=new TLabel(this);
        lmax_array[i]->Top=265;
        lmax_array[i]->Left=FrameWidth+40;
    //    lmax_array[i]->Caption=FloatToStrF(m_2,ffGeneral,4,4);
        lmax_array[i]->Parent=this;

        lmax_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lmax_array[i]->Enabled=true;


        CalcTrackBarPos(i, s_array[i], DPara_, InternalPara_->EquiFlag[i],
                        lvalue_array[i], lmin_array[i], lmean_array[i], lmax_array[i], this);



        };

      };
   FrameWidth += 90;

   this->Width   = FrameWidth;
   Panel1->Width = this->Width-18;
}

//---------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::OKBtnClick(TObject *Sender)
{
   double _m_1, _m_2;
   double m_1, m_2;

   // Use Value from TrackBar
   // -----------------------
   for (int i=1; i<s_array.Length; i++)
     {

        if ( InternalPara_->OutFlag[i]==false)
        {
          // Wert aus Stellung von TrackBar berechnen
          // ----------------------------------------
          if (lbin_array[i]->Checked)
          {
             InternalPara_->EquiValue[i] = (double)(s_array[i]->Position);
          } else {
             _m_1=250, _m_2=750;

             m_1=InternalPara_->mean[i]-0.5*(InternalPara_->max[i]-InternalPara_->min[i]);
             m_2=InternalPara_->mean[i]+0.5*(InternalPara_->max[i]-InternalPara_->min[i]);

             InternalPara_->EquiValue[i] = m_2-(_m_2-(double)s_array[i]->Position)/(_m_2-_m_1)*(m_2-m_1);
          };

          // Status von Check Box setzen
          // ---------------------------
          InternalPara_->EquiFlag[i] = lbin_array[i]->Checked;
        };
     };

   saveEquaFile("Equa");
   Close();
};

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::CancelBtnClick(TObject *Sender)
{
   Close();
}

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::FormMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
   double _m_1, _m_2;
   double m_1, m_2;

   int i;

   // Use Value from TrackBar
   // -----------------------
   for (i=1; i<s_array.Length; i++)
     {

        if ( InternalPara_->OutFlag[i]==false)
        {

        // Wert aus Stellung von TrackBar berechnen
        // ----------------------------------------
        if (lbin_array[i]->Checked)
        {
            lvalue_array[i]->Caption=IntToStr(s_array[i]->Position);
        } else {
            _m_1=250, _m_2=750;

            m_1=InternalPara_->mean[i]-0.5*(InternalPara_->max[i]-InternalPara_->min[i]);
            m_2=InternalPara_->mean[i]+0.5*(InternalPara_->max[i]-InternalPara_->min[i]);

            lvalue_array[i]->Caption=FloatToStrF(m_2-(_m_2-(double)s_array[i]->Position)/(_m_2-_m_1)*(m_2-m_1),ffGeneral,4,4);
          };

        };
     };
}

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::saveEquaFile(AnsiString filename)
{
    int i;

    //open file
    TMemIniFile *ReasonIniFile;
    ReasonIniFile = new TMemIniFile(filename + ".ini");

    //get date
    TDateTime FDate = FDate.CurrentDate();


    //Version
  //  DuesleIniFile->WriteString("Version","Version",version_no);
  //  DuesleIniFile->WriteDate("Version","Date",FDate);

    double value__;
    int _m_1, _m_2;
    double m_1, m_2;

    for (i=1; i<s_array.Length; i++)
      {

        if ( InternalPara_->OutFlag[i]==false)
        {

           // Stellung von TrackBar berechnen
           // --------------------------------
           if (lbin_array[i]->Checked)
           {
             value__  = (double)(s_array[i]->Position);
           } else {
             _m_1=250, _m_2=750;

             m_1=InternalPara_->mean[i]-0.5*(InternalPara_->max[i]-InternalPara_->min[i]);
             m_2=InternalPara_->mean[i]+0.5*(InternalPara_->max[i]-InternalPara_->min[i]);

             value__ = (m_2-(_m_2-(double)s_array[i]->Position)/(_m_2-_m_1)*(m_2-m_1));
           };

           ReasonIniFile->WriteFloat("Equalizer Options",InternalPara_->Names[i],value__);
           ReasonIniFile->WriteBool ("Equalizer Options",InternalPara_->Names[i] + "_binary",lbin_array[i]->Checked);
        };
      };

    //write file
    ReasonIniFile->UpdateFile();

    delete ReasonIniFile;
};

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::loadEquaFile(AnsiString filename)
{
    int i;

    //open file
    TMemIniFile *ReasonIniFile;
    ReasonIniFile = new TMemIniFile(filename + ".ini");

    for (i=1; i<s_array.Length; i++)
      {
        if ( InternalPara_->OutFlag[i]==false)
        {
           InternalPara_->EquiValue[i] = ReasonIniFile->ReadFloat("Equalizer Options",InternalPara_->Names[i],InternalPara_->EquiValue[i]);
           InternalPara_->EquiFlag[i]  = ReasonIniFile->ReadBool("Equalizer Options",(AnsiString)(InternalPara_->Names[i] + "_binary"),InternalPara_->EquiFlag[i]);
        };
      };

    //update file
    ReasonIniFile->UpdateFile();

    delete ReasonIniFile;
};

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::MasterBtnClick(TObject *Sender)
{
    saveEquaFile("Equa");
};

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::ChangeToBinaryClick(TObject *Sender)
{


   // Use Value from TrackBar
   // -----------------------
   for (int i=1; i<s_array.Length; i++)
     {

        if ( InternalPara_->OutFlag[i]==false)
        {

           // Stellung von TrackBar berechnen
           // --------------------------------
           CalcTrackBarPos(i, s_array[i], InternalPara_, lbin_array[i]->Checked,
                           lvalue_array[i], lmin_array[i], lmean_array[i], lmax_array[i], this);

        };
     };
}

//---------------------------------------------------------------------------

int __fastcall TInputEquilizerDlg::CalcTrackBarPos(int index, TTrackBar *TrackBar, TDimPara *InternalPara, bool binary,
                                                   TLabel *value, TLabel *min, TLabel *mean, TLabel *max,
                                                   TObject *Sender)
{
    int Position;

    if (!binary)
    {

      // Rasterung berechnen
      // -------------------
      TrackBar->Frequency = 20;
      TrackBar->Min       = 0;
      TrackBar->Max       = 1000;


      // Stellung von TrackBar berechnen
      // --------------------------------
      int _m_1 = 250, _m_2 = 750;

      double m_1 = InternalPara->mean[index]-0.5*(InternalPara->max[index]-InternalPara->min[index]);
      double m_2 = InternalPara->mean[index]+0.5*(InternalPara->max[index]-InternalPara->min[index]);

      if (m_1==m_2) {
         Position = int(m_1);
      } else {
         Position = _m_2-int((m_2-InternalPara->EquiValue[index])/(m_2-m_1)*double(_m_2-_m_1)+0.5);
      };


      // Generate Labels
      // ---------------
      value->Caption = FloatToStrF(InternalPara->EquiValue[index],ffGeneral,4,4);
      min->Caption   = FloatToStrF(m_1,ffGeneral,4,4);
      mean->Caption  = FloatToStrF(InternalPara->mean[index],ffGeneral,4,4);
      max->Caption   = FloatToStrF(m_2,ffGeneral,4,4);


      // Stellung der TrackBar zurueckgeben
      // ----------------------------------
      TrackBar->Position = Position;

    } else {
      TrackBar->Frequency = 1;
      TrackBar->Min       = 0;
      TrackBar->Max       = 3;


      Position  = (int)(InternalPara->EquiValue[index]);
      value->Caption = IntToStr(Position);
      min->Caption   = IntToStr(1);
      mean->Caption  = "";
      max->Caption   = IntToStr(2);;


      // Stellung der TrackBar zurueckgeben
      // ----------------------------------
      TrackBar->Position = Position;
    };

    return Position;
};

//---------------------------------------------------------------------------


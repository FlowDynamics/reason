//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "InputEquilizerUnit.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TInputEquilizerDlg *InputEquilizerDlg;
//---------------------------------------------------------------------
__fastcall TInputEquilizerDlg::TInputEquilizerDlg(TDimPara *DPara_, int OffParameter1, int OffParameter2, int OffParameter3, TComponent* AOwner)
	: TForm(AOwner)
{
  InternalPara_ = DPara_;

  int FrameWidth;
  int    _m_1, _m_2;
  double m_1, m_2;


  s_array.set_length(DPara_->NumberofParameters+1);
  lname_array.set_length(s_array.Length);
  lmin_array.set_length(s_array.Length);
  lmean_array.set_length(s_array.Length);
  lmax_array.set_length(s_array.Length);

  for (int i=1,di=0; i<s_array.Length; i++)
     {
        FrameWidth = 30+di;
        di+=80;

        // Generate Parameter-Name
        // -----------------------
        lname_array[i]=new TLabel(this);
        lname_array[i]->Top=15;
        lname_array[i]->Left=FrameWidth+5;
        lname_array[i]->Caption=DPara_->Names[i];
        lname_array[i]->Parent=this;

        lname_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lname_array[i]->Enabled=true;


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
        s_array[i]->Frequency=20;
        s_array[i]->Parent=this;

        s_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        s_array[i]->Enabled=true;



        // Stellung von TrackBar berechnen
        // --------------------------------
        s_array[i]->Min=0;
        s_array[i]->Max=1000;

         _m_1=250, _m_2=750;

        m_1=DPara_->mean[i]-0.5*(DPara_->max[i]-DPara_->min[i]);
        m_2=DPara_->mean[i]+0.5*(DPara_->max[i]-DPara_->min[i]);

        s_array[i]->Position=_m_2-int((m_2-DPara_->EquiValue[i])/(m_2-m_1)*double(_m_2-_m_1)+0.5);



        // Generate Labels
        // ---------------
        lmin_array[i]=new TLabel(this);
        lmin_array[i]->Top=115;
        lmin_array[i]->Left=FrameWidth+40;
        lmin_array[i]->Caption=FloatToStrF(m_1,ffGeneral,4,4);
        lmin_array[i]->Parent=this;

        lmin_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lmin_array[i]->Enabled=true;


        lmean_array[i]=new TLabel(this);
        lmean_array[i]->Top=190;
        lmean_array[i]->Left=FrameWidth+40;
        lmean_array[i]->Caption=FloatToStrF(DPara_->mean[i],ffGeneral,4,4);
        lmean_array[i]->Parent=this;

        lmean_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lmean_array[i]->Enabled=true;


        lmax_array[i]=new TLabel(this);
        lmax_array[i]->Top=265;
        lmax_array[i]->Left=FrameWidth+40;
        lmax_array[i]->Caption=FloatToStrF(m_2,ffGeneral,4,4);
        lmax_array[i]->Parent=this;

        lmax_array[i]->Enabled=false;
        if (i!=OffParameter1 && i!=OffParameter2 && i!=OffParameter3)
        lmax_array[i]->Enabled=true;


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

        // Stellung von TrackBar berechnen
        // --------------------------------
         _m_1=250, _m_2=750;

        m_1=InternalPara_->mean[i]-0.5*(InternalPara_->max[i]-InternalPara_->min[i]);
        m_2=InternalPara_->mean[i]+0.5*(InternalPara_->max[i]-InternalPara_->min[i]);

        InternalPara_->EquiValue[i] = m_2-(_m_2-(double)s_array[i]->Position)/(_m_2-_m_1)*(m_2-m_1);
     };

  Close();

};

//---------------------------------------------------------------------------

void __fastcall TInputEquilizerDlg::CancelBtnClick(TObject *Sender)
{
  Close();
}
//---------------------------------------------------------------------------



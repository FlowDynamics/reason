//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "mcp_Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//#pragma link "TOpenGLAPPanel"
//#pragma link "TOpenGLAPPanel"
//#pragma link "PowerPoint_2K_SRVR"
#pragma resource "*.dfm"
//---------------------------------------------------------------------------
TReasonsForm *ReasonsForm;
//---------------------------------------------------------------------------
__fastcall TReasonsForm::TReasonsForm(TComponent* Owner)
        : TForm(Owner)
{
    CutPara_  = new TDimPara;
    SensiPara_= new TDimPara;

    Para_     = new TFullPara;
    DPara_    = new TDimPara;
    NormPara_ = new TDimPara;
    HistRes_  = new THistoResult;
    MeanPara_ = new TDimPara;
    RecalcValiPara_ = new TDimPara;
    LoOValiPara_  = new TDimPara;
    CsPValiPara_  = new TDimPara;


    recalc_sigma__  = true;

    Stuetzpunkte_ = new TSolutionListe;


    TestPara_ = new TDimPara;
    Liste_    = new TPickListe;


    Rate_ = new TDimPara;

    MittelwertStrList = new TStringList;

    ResPlot   = new T2DResPlot;

    MittelwertStrList->Clear();
    Chart1->Title->Text = MittelwertStrList;

    Min_Wert->Text = 10;
    Max_Wert->Text = 30;
    Max_Schubladen->Text = 20;

    Edit2->Text = 6.9;
    Edit4->Text = 20;

    Label2->Caption = " ";
    Label1->Caption = " ";

    MittelwertLabel1->Caption  = " ";
    StandardabwLabel1->Caption = " ";
    Label3->Caption  = " ";
    Label4->Caption = " ";

    Label15->Caption  = " ";
    Label16->Caption = " ";

    NumberofRaster->Text = "1.8";
//    NumberofRasterSensitivity->Text = NumberofRaster->Text;

    Min_Wert_XAxis->Text = 0;
    Max_Wert_XAxis->Text = 100;

    Min_Wert_YAxis->Text = 0;
    Max_Wert_YAxis->Text = 100;

    Sens_Min_Wert_YAxis->Text = -2;
    Sens_Max_Wert_YAxis->Text = +2;

    Mean_Value_Sensi->Text = 0;
    Toler_Value_Sensi->Text = 0;
    Min_Value_Sensi->Text  = 0;
    Max_Value_Sensi->Text  = 0;

    ResPlot->max_X = 0;
    ResPlot->max_Y = 0;


    Opti_YAxis_Min->Text =1.85;
    Opti_YAxis_Max->Text =1.95;

    Opti_XAxis_Min->Text =1.65;
    Opti_XAxis_Max->Text =1.75;

    Opti_Plane_Min->Text =1.75;
    Opti_Plane_Max->Text =1.85;


    OutputYAxisRadioGroup->Visible = false;
    OutputXAxisRadioGroup->Visible = false;


    ExPLabel->Caption = "";
    ExPValue->Caption = "";

    LeafOneOutIndex = -1;
    min_index_abstandsv = -1;
    Neue_Anzahl_Raten = 0;    

    Kern_Funktion__ = 0;
    sigma_Gabriel__ = 4.;
    solution_resolution__ = 2;
    iColorEdit->Text = "1";
    AnzahlColorEdit->Text = "100";

    AnzahlPicks    = 0;
    PickFormHeight = 500;
    PickFormWidth  = 850;


    // Validation initialisieren
    // -------------------------
    NumberOfTrainingData->Text = "100";


    Memo1->Lines->Add(" -> Hello user! Please, load the data-file (Files->Load Data).");
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::HistogrammReplotClick(TObject *Sender)
{
    int    i, GrenzParameter, PlotParameter;
    double Grenze;
    double mean, deviation, min_val, max_val;

   // Memo1->Clear();
    Chart1->BottomAxis->Automatic = true;
    Chart1->LeftAxis->Automatic   = true;

    GrenzParameter  = RadioGroup1->ItemIndex+1;
    Grenze          = StrToFloat(Edit2->Text);
    Label1->Caption = DPara_->Names[GrenzParameter];

    PlotParameter   = RadioGroup2->ItemIndex+1;
    Label2->Caption = DPara_->Names[PlotParameter];

    Series1->Clear();
    Series2->Clear();

    Series3->Clear();
    Series4->Clear();

    Series5->Clear();
    Series6->Clear();

    Series11->Clear();
    Series12->Clear();

    Series13->Clear();
    Series14->Clear();

    Series15->Clear();
    Series16->Clear();



/*    if (Segments1->Checked) {

         Series1->AreaLinesPen->Visible = true;
         Series2->AreaLinesPen->Visible = true;

         Series3->AreaLinesPen->Visible = true;
         Series4->AreaLinesPen->Visible = true;

         Series5->AreaLinesPen->Visible = true;
         Series6->AreaLinesPen->Visible = true;



    } else {
//   */
      if (Bars1->Checked) {
         Series1->AreaLinesPen->Visible = true;
         Series2->AreaLinesPen->Visible = true;

         Series3->AreaLinesPen->Visible = true;
         Series4->AreaLinesPen->Visible = true;

         Series5->AreaLinesPen->Visible = true;
         Series6->AreaLinesPen->Visible = true;
      } else {
         Series1->AreaLinesPen->Visible = false;
         Series2->AreaLinesPen->Visible = false;

         Series3->AreaLinesPen->Visible = false;
         Series4->AreaLinesPen->Visible = false;

         Series5->AreaLinesPen->Visible = false;
         Series6->AreaLinesPen->Visible = false;
      };
//    };


    // Plot-Histogramm
    // ---------------
    CalculateHistogram(HistRes_, DPara_, PlotParameter, GrenzParameter, -1, &mean, &deviation, &min_val, &max_val);
    for (i=1;i<HistRes_->NumberofValues;i++) {
        if (Fire->Checked) {
           if (Bars2->Checked) {
              Series11->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
           } else {
              Series1->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
           };
        };
        if (Ice->Checked) {
           if (Bars2->Checked) {
              Series13->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
           } else {
              Series3->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
           };
        };
        if (Grass->Checked) {
           if (Bars2->Checked) {
              Series15->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
           } else {
              Series5->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
           };
        };
    };
    if (KeepMinMaxValues1->Checked==false) {
          Min_Wert->Text = FloatToStr(min_val);
          Max_Wert->Text = FloatToStr(max_val);
       };
    Chart1->BottomAxis->Title->Caption = DPara_->Names[PlotParameter];


    // Grenz-Histogramm
    // ----------------
    if (Grenzeanwenden1->Checked) {
       CalculateHistogram(HistRes_, DPara_, PlotParameter, GrenzParameter, Grenze, &mean, &deviation, &min_val, &max_val);
       for (i=1;i<HistRes_->NumberofValues;i++) {
              if (Fire->Checked) {
                 if (Bars2->Checked) {
                    Series12->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
                 } else {
                    Series2->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
                 };
              };
              if (Ice->Checked) {
                 if (Bars2->Checked) {
                    Series14->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
                 } else {
                    Series4->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
                 };
              };
              if (Grass->Checked) {
                 if (Bars2->Checked) {
                    Series16->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
                 } else {
                    Series6->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]);
                 };
             };
       };
    };
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::LoadData1Click(TObject *Sender)
{
    int  j;

    // Parameterfile einlesen
    // ----------------------
    OpenDialog1->Title = "Load Parameters";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Data files All files (*.rsn)|*.rsn";
    OpenDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = "";    // ExtractFilePath(FileName);
    OpenDialog1->Execute();

    filename = OpenDialog1->FileName;

    // Abfangen wenn keine Parameter eingelesen wurden
    // -----------------------------------------------
    if (filename=="") return;


    // Initialisieren wenn Parameter eingelesen werden koennen
    // -------------------------------------------------------
    this->Caption = this->Caption + "  " + filename ;

    LoadTestData->Enabled = true;


    // Parameter einlesen
    // ------------------
    ReadParaDataClick(DPara_, filename, this);


    // Statistik initialisieren
    // ------------------------
    resetStatistics(DPara_);

    // Setzen der RadioGroup-Boxen fuer Distribution
    // ---------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++) {
        RadioGroup1->Items->Add(DPara_->Names[j]);
        RadioGroup2->Items->Add(DPara_->Names[j]);  };
    RadioGroup1->ItemIndex = 0;
    RadioGroup2->ItemIndex = 0;

    // Setzen der RadioGroup-Boxen fuer Sensitivity
    // --------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++) {
        RadioGroupSensitivityParameters->Items->Add(DPara_->Names[j]);
        RadioGroupOutputParameters->Items->Add(DPara_->Names[j]);  };
    RadioGroupSensitivityParameters->ItemIndex = 0;
    RadioGroupOutputParameters->ItemIndex = 0;

    // Setzen der RadioGroup-Boxen fuer Anthill Plot
    // ---------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++) {
        RadioGroup5->Items->Add(DPara_->Names[j]);
        RadioGroup6->Items->Add(DPara_->Names[j]);  };
    RadioGroup5->ItemIndex = 0;
    RadioGroup6->ItemIndex = 0;


    // Setzen der RadioGroup-Boxen fuer Optimization
    // ---------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++)
      {
           Optimization_Parameter->Items->Add(DPara_->Names[j]);
           Parameter_Y_Achse->Items->Add(DPara_->Names[j]);
           Parameter_X_Achse->Items->Add(DPara_->Names[j]);

           if (DPara_->OutFlag[j]) OutputYAxisRadioGroup->Items->Add(DPara_->Names[j]);
           if (DPara_->OutFlag[j]) OutputXAxisRadioGroup->Items->Add(DPara_->Names[j]);

      };
    Optimization_Parameter->ItemIndex = DPara_->NumberofParameters-2;
    Parameter_Y_Achse->ItemIndex = DPara_->NumberofParameters-4;
    Parameter_X_Achse->ItemIndex = 1;

    OutputYAxisRadioGroup->ItemIndex = 2;
    OutputXAxisRadioGroup->ItemIndex = 0;


    // Setzen der RadioGroup-Boxen fuer Experimence-Parameters
    // -------------------------------------------------------
    int index=0;
    for (j=1; j<=DPara_->NumberofParameters; j++)
    {
        if (DPara_->OutFlag[j])
        {
            ExperimenceParaGroupBox->Items->Add(DPara_->Names[j]);
            index_output_para[index] = j;
            index++;
        };
    };
    ExperimenceParaGroupBox->ItemIndex = 0;


    // Flags setzen
    // ============

    // Optimisation
    // ------------
    LoadData1->Enabled = false;
    AnzahlParameterRadioGroup->Enabled = true;
    InputEqualizer1->Enabled = true;
    DoButton->Enabled = true;
    Button2->Enabled  = true;
    Button3->Enabled  = true;
    Copy4->Enabled    = true;

    // Sensitivtity
    // ------------
    ReplotSensitivity->Enabled = true;
    ScrollBar15->Enabled       = true;
    ScrollBar15->Visible       = true;

    // Pareto Analysis
    // ---------------
    if (ParetoAnalysis1->Checked) {
      AnzahlParameterRadioGroup->ItemIndex = 0;
      Memo2->Visible = false;
      Parameter_X_Achse->Visible = false;
      Parameter_Y_Achse->Caption = "Parameter (X-Axis):";
      Optimization_Parameter->Caption = "Parameter (Y-Axis):";
      GroupBox19->Visible = false;
      Legend->Visible = false;
      Zoom->Visible = false;
      GroupBox18->Visible = false;
      GroupBox17->Visible = false;
      Button2->Visible = false;
      ScrollBar11->Visible = false;

      AnzahlParameterRadioGroup->Visible = false;

      OutputYAxisRadioGroup->Visible = true;
      OutputXAxisRadioGroup->Visible = true;
      Optimization_Parameter->Visible = false;
      Parameter_Y_Achse->Visible = false;

      ParetoAnalysis1->Enabled = false;
    };

    WhichFile1Click(this);

    DoButtonClick(this);


    // DOE-Ex-Darstellung initialisieren
    // ---------------------------------
    GenerateDOEMonitor(this);
    ExperienceParaGroupBoxClick(this);   // erstmal zum initialisieren
    recalc_sigma__  = true;
    ExperienceParaGroupBoxClick(this);   // jetzt richtig
    InitExArrayPointerClick(this);
    ExAccuracyScrollBar->Max = min(DPara_->NumberofValues, ExAccuracyScrollBar->Max);
    ScrollBar12->Max = min(DPara_->NumberofValues, ScrollBar12->Max);
    ScrollBar15->Max = min(DPara_->NumberofValues, ScrollBar15->Max);
    
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::CalculateHistogram(THistoResult *HistRes_, TDimPara *DPara_, int PlotParameter, int GrenzParameter, double Grenze,
                                                double *mean, double *deviation, double *min_val, double *max_val)
{
    int    i, j;
    int    AnzahlSchubladen = StrToInt(Edit4->Text);
    double lowerBound, upperBound, delta;


    getStatistics(DPara_, PlotParameter, mean, deviation, min_val, max_val);
    if (Grenze==-1) {
      // MittelwertLabel1->Caption  = FloatToStrF(*mean,ffGeneral,6,6);
      // StandardabwLabel1->Caption = FloatToStrF(*deviation,ffGeneral,6,6);

       MittelwertStrList->Clear();
       // MittelwertStrList->Add("Mittelwert  : " + FloatToStrF(*mean,ffGeneral,6,6) ); // String zu Liste hinzufuegen
       // MittelwertStrList->Add("Stdabw.: " + FloatToStrF(*deviation,ffGeneral,6,6));

       MittelwertStrList->Add("Mittelwert  : " + FloatToStrF(*mean,ffGeneral,6,6) + " (Standardabw.: " + FloatToStrF(*deviation,ffGeneral,6,6) + ")");      // String zu Liste hinzufuegen

       Chart1->Title->Text = MittelwertStrList;
       };


    // delta      = deviation * 2/AnzahlSchubladen;
    // lowerBound = mean - deviation;
    delta      = (*max_val - *min_val) / AnzahlSchubladen;
    lowerBound = *min_val;

    for (i=1; i<=AnzahlSchubladen; i++) {
        upperBound = lowerBound + delta;
        HistRes_->x_value[i] = 0.5*(lowerBound + upperBound);

        HistRes_->frequency[i] = 0;
        for (j=0; j<DPara_->NumberofValues; j++) {
            if (DPara_->Value[PlotParameter][j]> lowerBound &&
                DPara_->Value[PlotParameter][j]<=upperBound    ) {
                   if (DPara_->Value[GrenzParameter][j] < Grenze || Grenze == -1) HistRes_->frequency[i] += 1;
               };
        if (Verteilungsdicht1->Checked) {
           HistRes_->frequency[i] = HistRes_->frequency[i] / delta / DPara_->NumberofValues;
        } else {
           HistRes_->frequency[i] = HistRes_->frequency[i];   };
        };
        lowerBound = upperBound;
    };

    HistRes_->NumberofValues = AnzahlSchubladen;
};
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::CalculateCut(TDimPara *CutPara_, TDimPara *DPara_, int xParameter, int yParameter, double AnzahlRaster)
{
    double mean, deviation, min_val, max_val;

    int    i, j, eliPara, index_val_cut;
    double lowerBound, upperBound, lowerDelta, upperDelta;


    // Parameter Aussortieren
    // ----------------------

    // Kopieren
    // --------
    /*
    for (i=1; i<=DPara_->NumberofParameters; i++)
    {
        CutPara_->Names[i] = DPara_->Names[i];
        for (j=0; j<DPara_->NumberofValues; j++)         //DPara_->NumberofValues
        {
            CutPara_->DNummer [j]    = DPara_->DNummer [j]   ;
            CutPara_->Value   [i][j] = DPara_->Value   [i][j];
        };
    };
    CutPara_->NumberofParameters = DPara_->NumberofParameters;
    CutPara_->NumberofValues = DPara_->NumberofValues;
    */

    // Initialisieren
    // --------------
    CutPara_->NumberofParameters = DPara_->NumberofParameters;
    for (j=0; j<DPara_->NumberofValues; j++)
    {
        CutPara_->DNummer[j] = 0;
    };

    // Parameter eliminieren
    // ---------------------
    for (eliPara=1; eliPara<=DPara_->NumberofParameters; eliPara++)
    {
        if (   eliPara!=xParameter
            && eliPara!=yParameter )
        {
            getStatistics(DPara_, eliPara, &mean, &deviation, &min_val, &max_val);
            lowerDelta = mean - min_val;
            upperDelta = max_val - mean;

            lowerBound = mean - lowerDelta/AnzahlRaster;
            upperBound = mean + upperDelta/AnzahlRaster;

            for (j=0; j<DPara_->NumberofValues; j++)
            {
                if (   DPara_->Value[eliPara][j]<lowerBound
                    || DPara_->Value[eliPara][j]>upperBound )
                    {
                        CutPara_->DNummer[j] = -1;
                    };
            };
        };
    };

    index_val_cut = 0;
    for (j=0; j<DPara_->NumberofValues; j++)
    {
        if (CutPara_->DNummer[j]==0)
        {
           CutPara_->DNummer[index_val_cut]           = DPara_->DNummer[j];
           CutPara_->Value[xParameter][index_val_cut] = DPara_->Value[xParameter][j];
           CutPara_->Value[yParameter][index_val_cut] = DPara_->Value[yParameter][j];

           index_val_cut++;
        };
    };


    CutPara_->NumberofValues = index_val_cut;
    Memo1->Lines->Add(" -> Number of valid parts is: ... " + IntToStr(CutPara_->NumberofValues) );

};
//---------------------------------------------------------------------------
extern AnsiString convertToDecSep(AnsiString slStr)
{
    AnsiString sep;

   // DecimalSeparator == ',' ? sep = "." : sep = ",";
   // int slPos = slStr.Pos(sep);
   //	if( slPos > 0) slStr[slPos] = DecimalSeparator;

    return slStr;
};
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::CopytoClipboard1Click(TObject *Sender)
{
    Chart1->CopyToClipboardMetafile(true);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::About1Click(TObject *Sender)
{
    AnsiString VersionsNummer = "1.6.0.6";

    Memo1->Lines->Add(" -> ");
    Memo1->Lines->Add(" -> :: reason :: - a possibility to establish connections between values (version-nr.: " + VersionsNummer + "; copyright by: /RB/DS-PC/EDN3/Rueckert)");
    Memo1->Lines->Add(" -> ");

    AboutBox = new TAboutBox( VersionsNummer, this);
    AboutBox->ShowModal();
    delete AboutBox;
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::UseMinMaxClick(TObject *Sender)
{
    Chart1->BottomAxis->Automatic = false;
    Chart1->LeftAxis->Automatic   = false;

    Chart1->BottomAxis->Minimum = StrToFloat(Min_Wert->Text);
    Chart1->BottomAxis->Maximum = StrToFloat(Max_Wert->Text);

    Chart1->LeftAxis->Minimum = 0;
    Chart1->LeftAxis->Maximum = StrToFloat(Max_Schubladen->Text);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Mittelwertangeben1Click(TObject *Sender)
{
    if (Chart1->Title->Visible==false) {
       Chart1->Title->Visible = true;
    } else {
       Chart1->Title->Visible = false;
    };
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::WhichFile1Click(TObject *Sender)
{
    if (filename=="") {
       Memo1->Lines->Add(" -> No parameter-file is loaded.");
    } else {
       Memo1->Lines->Add(" -> The actual parameter-file is:");
       Memo1->Lines->Add(" -> " + filename);
    };
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::CorrelationAnalysis1Click(TObject *Sender)
{
    Memo1->Lines->Add(" -> Correlation analysis of Nozzle Data ...");

    int    GrenzParameter  = RadioGroup1->ItemIndex+1;
    double Grenze          = StrToFloat(Edit2->Text);

    CorrelationAnalysisDlg = new TCorrelationAnalysisDlg(DPara_, GrenzParameter, Grenze, this);
    CorrelationAnalysisDlg->ShowModal();
    delete CorrelationAnalysisDlg;
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Exit1Click(TObject *Sender)
{
    delete CutPara_;
    delete SensiPara_;

    delete Para_;
    delete DPara_;
    delete NormPara_;
    delete HistRes_;
    delete MeanPara_;
    delete MittelwertStrList;
    delete RecalcValiPara_;
    delete LoOValiPara_;
    delete CsPValiPara_;

    delete Stuetzpunkte_;

    delete TestPara_;
    delete Liste_;
    delete Rate_;

    delete ResPlot;

    Close();
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Copy2Click(TObject *Sender)
{
    SensitivityChart1->CopyToClipboardMetafile(true);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Copy3Click(TObject *Sender)
{
    AnthillChart1->CopyToClipboardMetafile(true);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::ReplotAnthillClick(TObject *Sender)
{
    int    i, X_Axis_Parameter, Y_Axis_Parameter;
    double a=0.0, b=0.0, y, AnzahlRaster;
    double stdError_;

    AnthillChart1->BottomAxis->Automatic = true;
    AnthillChart1->LeftAxis->Automatic   = true;

    X_Axis_Parameter  = RadioGroup5->ItemIndex+1;
    Label16->Caption = DPara_->Names[X_Axis_Parameter];

    Y_Axis_Parameter   = RadioGroup6->ItemIndex+1;
    Label15->Caption = DPara_->Names[Y_Axis_Parameter];

    AnthillSeries1->Clear();
    AnthillSeries2->Clear();

    if (Fire->Checked) {
       AnthillSeries1->Pointer->Brush->Color = clRed; };
    if (Ice->Checked) {
       AnthillSeries1->Pointer->Brush->Color = clBlue; };
    if (Grass->Checked) {
       AnthillSeries1->Pointer->Brush->Color = clLime; };

    // Anthill-Plot m/o Cutting
    // ------------------------
    if (CutCorrelation1->Checked==false)
    {
        for (i=0;i<DPara_->NumberofValues;i++)
          {
            AnthillSeries1->AddXY(DPara_->Value[X_Axis_Parameter][i],DPara_->Value[Y_Axis_Parameter][i],IntToStr(i));
          };
    } else {
        AnzahlRaster = StrToFloat(NumberofRaster->Text);
        CalculateCut(CutPara_, DPara_, X_Axis_Parameter, Y_Axis_Parameter, AnzahlRaster);
        LinearRegression(&a, &b, &stdError_, CutPara_->Value[X_Axis_Parameter], CutPara_->Value[Y_Axis_Parameter], CutPara_->NumberofValues);
        Memo1->Lines->Add(" ->\t(Error of Correlation is: " + FloatToStrF(stdError_,ffGeneral,5,5) + ")");

        for (i=0;i<CutPara_->NumberofValues;i++)
          {
              AnthillSeries1->AddXY(DPara_->Value[X_Axis_Parameter][i],DPara_->Value[Y_Axis_Parameter][i],IntToStr(i));
              y = a + b * CutPara_->Value[X_Axis_Parameter][i];
              AnthillSeries2->AddXY(CutPara_->Value[X_Axis_Parameter][i],y);
          };
    };

    AnthillChart1->BottomAxis->Title->Caption = DPara_->Names[X_Axis_Parameter];
    AnthillChart1->LeftAxis->Title->Caption = DPara_->Names[Y_Axis_Parameter];
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::UseMinMaxXAxisClick(TObject *Sender)
{
    AnthillChart1->BottomAxis->Automatic = false;

    AnthillChart1->BottomAxis->Minimum = StrToFloat(Min_Wert_XAxis->Text);
    AnthillChart1->BottomAxis->Maximum = StrToFloat(Max_Wert_XAxis->Text);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::UseMinMaxYAxisClick(TObject *Sender)
{
    AnthillChart1->LeftAxis->Automatic   = false;

    AnthillChart1->LeftAxis->Minimum = StrToFloat(Min_Wert_YAxis->Text);
    AnthillChart1->LeftAxis->Maximum = StrToFloat(Max_Wert_YAxis->Text);
}
//---------------------------------------------------------------------------
extern void GaussElimination(double A[][7], double b[], double x[], int n)
{
   // Gauss Algorithmus zur Loesung linearer Gleichungsysteme
   // entspricht dem octave-Befehl: x = A\b; (hier: maximal fuer 2 Gleichungen (n))
   // von Frank Rueckert (DS/EPN2; 16.02.2007)

   int    i, j, k;
   double C[7][7];     // hier Dimension aendern
   double sum, tiny = 1.E-7;

//   n = 20;              // hier Dimension aendern


   // Elimination vorwaerts
   for (i=0; i<n; i++)
   {
       for (j=0; j<n; j++)
       {
          for (k=0; k<n; k++)
          {
              C[k][j] = A[k][j];
          }
       }

       for (j=i+1; j<n; j++)
       {
          if (fabs(C[i][i])>0)
          {
              b[j] = b[j] - C[j][i]/C[i][i]*b[i];
          } else {
              b[j] = b[j] - C[j][i]/tiny*b[i];
          };
          for (k=0; k<n; k++)
          {
              if (fabs(C[i][i])>0)
              {
                  A[j][k] = C[j][k] - C[j][i]/C[i][i]*C[i][k];
              } else {
                  A[j][k] = C[j][k] - C[j][i]/tiny*C[i][k];
              };
          }
       }
   };

   // Reset von x
   for (i=0; i<n; i++)
   {
      x[i] = 0.;
   };

   // Einsetzen rueckwaerts
   for (i=n-1; i>=0; i--)
   {
      sum = 0;
      for (j=i+1; j<n; j++)
      {
          sum = sum + A[i][j]*x[j];
      };
      if (fabs(A[i][i])>0)
      {
         x[i] = (b[i] - sum)/A[i][i];
      } else {
         x[i] = (b[i] - sum)/tiny;
      };
   };
};
//---------------------------------------------------------------------------
extern void polyfit(double x[], double y[], double p[2], int n)
{

/*
  if (! (isvector (x) && isvector (y) && size (x) == size (y)))
    error ("polyfit: x and y must be vectors of the same size");
  endif

  if (! (isscalar (n) && n >= 0 && ! isinf (n) && n == round (n)))
    error ("polyfit: n must be a nonnegative integer");
  endif
*/
//  y_is_row_vector = (rows (y) == 1);

//  l = length (x);
//  x = reshape (x, l, 1);
//  y = reshape (y, l, 1);

  int    i, j, dim = 7;
  double X[7][7];

//  X = (x * ones (1, n+1)) .^ (ones (l, 1) * (0 : n));


  for (i=0; i<dim; i++)
  {
      for (j=0; j<dim; j++)
      {
          X[j][i] = 1.;
      };
  };

/*
  for (i=0; i<dim; i++)
  {
      X[0][i] = 0., X[1][i] = 0.;
  };
*/

  for (i=0; i<n; i++)
  {
      X[i][0] = 1., X[i][1] = x[i];
  };

//  p = X \ y;
  GaussElimination(X, y, p, n);


  n = n;

//  yf = X * p;

//  if (nargout == 2)
//    yf = X * p;

//    if (y_is_row_vector)
//      yf = yf.';
//    endif
//  endif

//  p = flipud (p);

//  if (y_is_row_vector && rows (x) == 1)
//    p = p';
//  endif

};
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Test1Click(TObject *Sender)
{
   double x[7], y[7], p[2], Error;
   int n=7;

   double a=0.0, b=0.0;

   x[0] = 2;
   x[1] = 3;
   x[2] = 5;
   x[3] = 6;
   x[4] = 2;
   x[5] = 1;
   x[6] = 8;

   y[0] = 8;
   y[1] = 2;
   y[2] = 7;
   y[3] = 9;
   y[4] = 1;
   y[5] = 2;
   y[6] = 5;

   LinearRegression(&a, &b, &Error, x, y, n);

   //polyfit(x, y, p, n);

   n=n;
}
//---------------------------------------------------------------------------
LinearRegression::LinearRegression(double *a_out, double *b_out, double *stdError_, Point2D *p, long size)
{
    long i;
    a = b = sumX = sumY = sumXsquared = sumYsquared = sumXY = 0.0;
    n = 0L;

    if (size > 0L) // if size greater than zero there are data arrays
        for (n = 0, i = 0L; i < size; i++)
            addPoint(p[i]);

    *a_out = a;
    *b_out = b;

    *stdError_ = getStdErrorEst();
}
//---------------------------------------------------------------------------
LinearRegression::LinearRegression(double *a_out, double *b_out, double *stdError_, double *x, double *y, long size)
{
    long i;
    a = b = sumX = sumY = sumXsquared = sumYsquared = sumXY = 0.0;
    n = 0L;

    if (size > 0L) // if size greater than zero there are data arrays
        for (n = 0, i = 0L; i < size; i++)
            addXY(x[i], y[i]);

    *a_out = a;
    *b_out = b;

    *stdError_ = getStdErrorEst();
}
//---------------------------------------------------------------------------
void LinearRegression::addXY(const double& x, const double& y)
{
    n++;
    sumX += x;
    sumY += y;
    sumXsquared += x * x;
    sumYsquared += y * y;
    sumXY += x * y;
    Calculate();
}
//---------------------------------------------------------------------------
void LinearRegression::Calculate()
{
    if (haveData())
    {
        if (fabs( double(n) * sumXsquared - sumX * sumX) > DBL_EPSILON)
        {
            b = ( double(n) * sumXY - sumY * sumX) /
                ( double(n) * sumXsquared - sumX * sumX);
            a = (sumY - b * sumX) / double(n);

            double sx = b * ( sumXY - sumX * sumY / double(n) );
            double sy2 = sumYsquared - sumY * sumY / double(n);
            double sy = sy2 - sx;

            coefD = sx / sy2;
            coefC = sqrt(coefD);
            stdError = sqrt(sy / double(n - 2));
        }
        else
        {
            a = b = coefD = coefC = stdError = 0.0;
        }
    }
}
//---------------------------------------------------------------------------
ostream& operator<<(ostream& out, LinearRegression& lr)
{
    if (lr.haveData())
        out << "f(x) = " << lr.getA()
            << " + ( " << lr.getB()
            << " * x )";
    return out;
}
//---------------------------------------------------------------------------
extern void polcoe(float x[], float y[], int n, float cof[])
{
	int k,j,i;
	float phi,ff,b,*s;

	s=vector(0,n);
	for (i=0;i<=n;i++) s[i]=cof[i]=0.0;
	s[n] = -x[0];
	for (i=1;i<=n;i++) {
		for (j=n-i;j<=n-1;j++)
			s[j] -= x[i]*s[j+1];
		s[n] -= x[i];
	}
	for (j=0;j<=n;j++) {
		phi=n+1;
		for (k=n;k>=1;k--)
			phi=k*s[k]+x[j]*phi;
		ff=y[j]/phi;
		b=1.0;
		for (k=n;k>=0;k--) {
			cof[k] += b*ff;
			b=s[k]+x[j]*b;
		}
	}
	free_vector(s,0,n);
}
//---------------------------------------------------------------------------
extern float *vector(long nl, long nh)
/* allocate a float vector with subscript range v[nl..nh] */
{
     float *v;

     v=(float *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(float)));
     if (!v) nrerror("allocation failure in vector()");
     return v-nl+NR_END;
}
//---------------------------------------------------------------------------
extern void free_vector(float *v, long nl, long nh)
/* free a float vector allocated with vector() */
{
    free((FREE_ARG) (v+nl-NR_END));
}
//---------------------------------------------------------------------------
extern void nrerror(char error_text[])
/* Numerical Recipes standard error handler */
{
    fprintf(stderr,"Numerical Recipes run-time error...\n");
    fprintf(stderr,"%s\n",error_text);
    fprintf(stderr,"...now exiting to system...\n");
    exit(1);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::ClearSensitivityClick(TObject *Sender)
{
    SensitivitySeries1->Clear();
    SensitivitySeries2->Clear();

    AccuracySeries1->Clear();
    AccuracySeries2->Clear();

    Series8->Clear();

    SensitivityMemo1->Clear();
    Memo1->Lines->Add(" -> All sensitivity-parameters are cleared.");
}
//---------------------------------------------------------------------------;
void __fastcall TReasonsForm::ReplotSensitivityClick(TObject *Sender)
{
    if (CutCorrelation1->Checked)
    {
       SensitivityWithCutCorrelation(Sender);
    };
    if (CorrelationAnalysis2->Checked)
    {
       SensitivityWithCorrelationAnalysis(Sender);
    };
    if (nDimInterpolation1->Checked)
    {
       SingleSensitivityWithNDimInterpolation(Sender);
    };
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::SingleSensitivityWithNDimInterpolation(TObject *Sender)
{
    int    i, index, Sensitivity_Parameter, iPara;
    double mittlereEntfernung, mean_mittlereEntfernung;
    int    Index_mittlereEntfernung;
    double mean, deviation, min_val, max_val;
    double stdError_;

    int    Index_rechteSeite;
    double steigung[10000], EinzelFehler[10000], axenabschnitt;
    double schaetzer[10000];
    double rquadrat, loesung, mean_loesung;
    double min_Wert,  max_Wert;
    double min_Wert0, max_Wert0;

    SensitivityChart1->BottomAxis->Automatic = true;
    SensitivityChart1->LeftAxis->Automatic   = true;

    Index_rechteSeite   = RadioGroupOutputParameters->ItemIndex+1;


    // Lagrange Interpolation
    // ----------------------

    // Plot Sensitivity Analysis
    // -------------------------
    SensitivityMemo1->Lines->Add(" Legend: ");
    SensitivityMemo1->Lines->Add(" ======= ");
    SensitivityMemo1->Lines->Add("  ");
    if (PlotValueCheckBox2->Checked) {
       SensitivityMemo1->Lines->Add("  Nr.:\tSens.-Para.\tOutput-Para.\t\tmin(Out)\tmean(Out)\tmax(Out)" );
    } else {
       SensitivityMemo1->Lines->Add("  Nr.:\tSens.-Para.\tOutput-Para.\t\tmean(In)\tmin(In)\tmax(In)" );
    };
    SensitivityMemo1->Lines->Add("  ------------------------------------------------------------------------------------------------------------------------------------------------" );


    // Min/Max-Parameter belegen
    // -------------------------
    MeanPara_->NumberofParameters = DPara_->NumberofParameters;
    MeanPara_->NumberofValues     = 2;
    for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
    {
        MeanPara_->Value[iPara][0] = DPara_->min[iPara];
        MeanPara_->Value[iPara][1] = DPara_->max[iPara];
    };


    // Mittlere Loesung ausrechnen
    // ---------------------------
    mean_mittlereEntfernung  = 0.0;
    Index_mittlereEntfernung = 0;

    for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
    {
        if (UseEqualizerCheckBox1->Checked) {
           SensiPara_->Value[iPara][0] = DPara_->EquiValue[iPara];
        } else {
           SensiPara_->Value[iPara][0] = DPara_->mean[iPara];
        };
    };
    mean_loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar15->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
    mean_mittlereEntfernung += mittlereEntfernung;
    Index_mittlereEntfernung++;

    for (i=1; i<=DPara_->NumberofParameters; i++)
    {
        if (i!=Index_rechteSeite)
        if  (DPara_->OutFlag[i]==false)        
        {

           // Reset des Sensi-Vektors und Min-Wert einsetzen
           for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
           {
               if (UseEqualizerCheckBox1->Checked) {
                  SensiPara_->Value[iPara][0] = DPara_->EquiValue[iPara];
               } else {
                  SensiPara_->Value[iPara][0] = DPara_->mean[iPara];
               };
               if (i==iPara)
               {
                  SensiPara_->Value[iPara][0] = DPara_->min[iPara];
               };
           };
           loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar15->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
           min_Wert0 = loesung;
           min_Wert = loesung - mean_loesung;
           SensitivitySeries2->AddY(min_Wert);
           mean_mittlereEntfernung += mittlereEntfernung;
           Index_mittlereEntfernung++;

           // Reset des Sensi-Vektors und Max-Wert einsetzen
           for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
           {
               if (UseEqualizerCheckBox1->Checked) {
                  SensiPara_->Value[iPara][0] = DPara_->EquiValue[iPara];
               } else {
                  SensiPara_->Value[iPara][0] = DPara_->mean[iPara];
               };
               if (i==iPara)
               {
                  SensiPara_->Value[iPara][0] = DPara_->max[iPara];
               };
           };
           loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar15->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
           max_Wert0 = loesung;
           max_Wert = loesung - mean_loesung;
           SensitivitySeries1->AddY(max_Wert);
           mean_mittlereEntfernung += mittlereEntfernung;
           Index_mittlereEntfernung++;


           if (UseEqualizerCheckBox1->Checked) {
              mean = DPara_->EquiValue[i];
           } else {
              mean = DPara_->mean[i];
           };
           min_val = DPara_->min[i];
           max_val = DPara_->max[i];

           if (PlotValueCheckBox2->Checked) {
              SensitivityMemo1->Lines->Add("  " + IntToStr(i-1) + "\t" + DPara_->Names[i] + "\t\t" + DPara_->Names[Index_rechteSeite] + "\t\t" + FloatToStrF(min_Wert0,ffGeneral,6,6) + "\t" + FloatToStrF(mean_loesung,ffGeneral,6,6) + "\t" + FloatToStrF(max_Wert0,ffGeneral,6,6)  );
           } else {
              SensitivityMemo1->Lines->Add("  " + IntToStr(i-1) + "\t" + DPara_->Names[i] + "\t\t" + DPara_->Names[Index_rechteSeite] + "\t\t" + FloatToStrF(mean,ffGeneral,6,6) + "\t\t" + FloatToStrF(min_val,ffGeneral,6,6) + "\t" + FloatToStrF(max_val,ffGeneral,6,6)  );
           };
//           SensitivityChart1->BottomAxis->  ->DrawAxisLabel(1,1,1,"dummy");
        };
    };

//    mean_mittlereEntfernung /= (2*(DPara_->NumberofParameters-1)+1);
    mean_mittlereEntfernung /= Index_mittlereEntfernung;

    Memo1->Lines->Add(" ->    \tLagrange Interpolation: ");
    Memo1->Lines->Add(" ->  ------------------------------------------------------------------------------------------------------------------------------------------------" );
    Memo1->Lines->Add(" ->    \tSolution-Para.\t\tmean distance\tnumber of supporting-points" );
    Memo1->Lines->Add(" ->    \t" + DPara_->Names[Index_rechteSeite] + "\t\t" + FloatToStrF(mean_mittlereEntfernung,ffGeneral,6,6) + "\t\t" + ScrollBar15->Position  );
    Memo1->Lines->Add(" ->  ------------------------------------------------------------------------------------------------------------------------------------------------" );

    AccuracySeries2->AddXY( ScrollBar15->Position, mittlereEntfernung);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::SetMinMaxMeanSensiClick(TObject *Sender)
{
    double Index_MeanParameter;
    double mean, deviation, min_val, max_val;

    Index_MeanParameter = RadioGroupSensitivityParameters->ItemIndex+1;
    getStatistics(DPara_, Index_MeanParameter, &mean, &deviation, &min_val, &max_val);

    Mean_Value_Sensi->Text = FloatToStrF(mean,ffGeneral,8,8);
    Min_Value_Sensi->Text  = FloatToStrF(min_val,ffGeneral,8,8);
    Max_Value_Sensi->Text  = FloatToStrF(max_val,ffGeneral,8,8);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::ResetMeanSensiClick(TObject *Sender)
{
    int    Index_MeanParameter;
    double mean, deviation, min_val, max_val;

    for (Index_MeanParameter=1; Index_MeanParameter<=DPara_->NumberofParameters; Index_MeanParameter++)
    {
       getStatistics(DPara_, Index_MeanParameter, &mean, &deviation, &min_val, &max_val);

       DPara_->mean [Index_MeanParameter] = mean;
       DPara_->min  [Index_MeanParameter] = min_val;
       DPara_->max  [Index_MeanParameter] = max_val;
    }

  ReplotSensitivity->Enabled = true;
  ScrollBar15->Enabled       = true;
  ScrollBar15->Visible       = true;

//  ResetMeanSensi->Font->Style[1] = false;
  ResetMeanSensi->Font->Color         = clWindowText;

}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::UseMeanSensiClick(TObject *Sender)
{
    int    Index_MeanParameter;
    Index_MeanParameter = RadioGroupSensitivityParameters->ItemIndex+1;

    DPara_->mean [Index_MeanParameter] = StrToFloat( Mean_Value_Sensi->Text);
    DPara_->min  [Index_MeanParameter] = StrToFloat( Min_Value_Sensi->Text );
    DPara_->max  [Index_MeanParameter] = StrToFloat( Max_Value_Sensi->Text );
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::SensitivityWithCorrelationAnalysis(TObject *Sender)
{

    int    i, index, Sensitivity_Parameter, Output_Parameter;
    double mean, deviation, min_val, max_val;
    double stdError_;

    int    Index_rechteSeite;
    double steigung[10000], EinzelFehler[10000], axenabschnitt;
    double schaetzer[10000];
    double rquadrat;

    Index_rechteSeite = RadioGroup6->ItemIndex+1;

    SensitivityChart1->BottomAxis->Automatic = true;
    SensitivityChart1->LeftAxis->Automatic   = true;

    Output_Parameter   = RadioGroupOutputParameters->ItemIndex+1;


    // Correlation-Analysis
    // --------------------
    KorrelationsAnalyse1(DPara_, Output_Parameter, MeanPara_, SensiPara_, steigung, &axenabschnitt, &rquadrat, EinzelFehler, schaetzer, AnthillSeries1);

    Memo1->Lines->Add(" ->    \tKorrelationsanalyse: ");
    Memo1->Lines->Add(" ->  ------------------------------------------------------------------------------------------------------------------------------------------------" );
    Memo1->Lines->Add(" ->    \tErg.-Para.\t\t\tFehler-Quadrat" );
    Memo1->Lines->Add(" ->    \t" + DPara_->Names[Index_rechteSeite] + "\t\t" + FloatToStrF(rquadrat,ffGeneral,6,6)  );
    Memo1->Lines->Add(" ->  ------------------------------------------------------------------------------------------------------------------------------------------------" );


    // Plot Sensitivity Analysis
    // -------------------------
    SensitivityMemo1->Lines->Add(" Legend: ");
    SensitivityMemo1->Lines->Add(" ======= ");
    SensitivityMemo1->Lines->Add("  ");
    SensitivityMemo1->Lines->Add("  Nr.:\tSens.-Para.\tOutput-Para." );
    SensitivityMemo1->Lines->Add("  ------------------------------------------------------------------------------------------------------------------------------------------------" );

    for (i=0; i<(SensiPara_->NumberofValues)/2; i++)
    {
        SensitivitySeries1->AddY(schaetzer[i]);
        SensitivitySeries2->AddY(schaetzer[(SensiPara_->NumberofValues)/2+i]);

        SensitivityMemo1->Lines->Add("  " + IntToStr(i) + "\t" + DPara_->Names[i+1] + "\t\t" + DPara_->Names[Output_Parameter]  );
    };

}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::SensitivityWithCutCorrelation(TObject *Sender)
{
    int    i, index, Sensitivity_Parameter, Output_Parameter;
    double a=0.0, b=0.0, y, y_mean, AnzahlRaster;
    double mean, deviation, min_val, max_val;
    double stdError_;

    SensitivityChart1->BottomAxis->Automatic = true;
    SensitivityChart1->LeftAxis->Automatic   = true;

    Sensitivity_Parameter  = RadioGroupSensitivityParameters->ItemIndex+1;
    Label16->Caption = DPara_->Names[Sensitivity_Parameter];

    Output_Parameter   = RadioGroupOutputParameters->ItemIndex+1;

    // SensitivityChart1->LeftAxis->Title->Caption =  "Sensitivity (" + DPara_->Names[Output_Parameter] + ")" ;
    // index = SensitivitySeries1->MaxXValue();


    // Calculate Linear Regression
    // ---------------------------
    AnzahlRaster = StrToFloat(ScrollBar15->Position);
    CalculateCut(CutPara_, DPara_, Sensitivity_Parameter, Output_Parameter, AnzahlRaster);
    LinearRegression(&a, &b, &stdError_, CutPara_->Value[Sensitivity_Parameter], CutPara_->Value[Output_Parameter], CutPara_->NumberofValues);


    getStatistics(DPara_, Sensitivity_Parameter, &mean, &deviation, &min_val, &max_val);
    y_mean = a + b * mean;

    y = a + b * min_val;
    SensitivitySeries1->AddY(y-y_mean);
    y = a + b * max_val;
    SensitivitySeries2->AddY(y-y_mean);

    if ((int)(SensitivitySeries1->MaxXValue())==0)
    {
       SensitivityMemo1->Lines->Add(" Legend: ");
       SensitivityMemo1->Lines->Add(" ======= ");
       SensitivityMemo1->Lines->Add("  ");
       SensitivityMemo1->Lines->Add("  Nr.:\tSens.-Para.\tOutput-Para.\t\tNum.Raster\tError" );
       SensitivityMemo1->Lines->Add("  ------------------------------------------------------------------------------------------------------------------------------------------------" );
    };

    SensitivityMemo1->Lines->Add("  " + IntToStr((int)(SensitivitySeries1->MaxXValue())) + "\t" + DPara_->Names[Sensitivity_Parameter] + "\t\t" + DPara_->Names[Output_Parameter] + "\t\t" + FloatToStrF(AnzahlRaster,ffGeneral,3,3) + "\t\t" + FloatToStrF(stdError_*100,ffGeneral,3,3) + "% "  );

    //SensitivityMemo1->Lines->Add("  Sens.-Para.:  " + DPara_->Names[Sensitivity_Parameter] + " = " + IntToStr((int)(SensitivitySeries1->MaxXValue())) + ";\t(Output-Para.: " + DPara_->Names[Output_Parameter] + "; Raster: " + FloatToStrF(AnzahlRaster,ffGeneral,3,3) + "; Cor.-Err.: " + FloatToStrF(stdError_*100,ffGeneral,3,3) + "% )"  );
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Button1Click(TObject *Sender)
{
    SensitivityChart1->LeftAxis->Automatic = false;

    SensitivityChart1->LeftAxis->Minimum = StrToFloat(Sens_Min_Wert_YAxis->Text);
    SensitivityChart1->LeftAxis->Maximum = StrToFloat(Sens_Max_Wert_YAxis->Text);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::CorrelationClick(TObject *Sender)
{
    int Index_rechteSeite;
    double steigung[10000], EinzelFehler[10000], axenabschnitt;
    double schaetzer[10000];
    double rquadrat;

    AnthillChart1->BottomAxis->Automatic = true;
    AnthillChart1->LeftAxis->Automatic   = true;

    Index_rechteSeite = RadioGroup6->ItemIndex+1;

    AnthillSeries1->Clear();
    AnthillSeries2->Clear();

    if (Fire->Checked) {
       AnthillSeries1->Pointer->Brush->Color = clRed; };
    if (Ice->Checked) {
       AnthillSeries1->Pointer->Brush->Color = clBlue; };
    if (Grass->Checked) {
       AnthillSeries1->Pointer->Brush->Color = clLime; };


    // Correlation-Analysis
    // --------------------
    AnthillChart1->LeftAxis->Title->Caption = "geschaetzter Wert";
    AnthillChart1->BottomAxis->Title->Caption   = "Eingangswert";


    KorrelationsAnalyse1(DPara_, Index_rechteSeite, MeanPara_, SensiPara_, steigung, &axenabschnitt, &rquadrat, EinzelFehler, schaetzer, AnthillSeries1);

    Memo1->Lines->Add(" ->    \tKorrelationsanalyse: ");
    Memo1->Lines->Add(" ->  ------------------------------------------------------------------------------------------------------------------------------------------------" );
    Memo1->Lines->Add(" ->    \tErg.-Para.\t\t\tFehler-Quadrat" );
    Memo1->Lines->Add(" ->    \t" + DPara_->Names[Index_rechteSeite] + "\t\t" + FloatToStrF(rquadrat,ffGeneral,6,6)  );
    Memo1->Lines->Add(" ->  ------------------------------------------------------------------------------------------------------------------------------------------------" );
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::PlotLoadSlipBtnClick(TObject *Sender)
{
    if (AnzahlParameterRadioGroup->ItemIndex==0)
    {
       Chart2->Visible         = true;
	  // OpenGLAPPanel1->Visible = false;

       Parameter_X_Achse->Enabled = false;
       Parameter_X_Achse->Visible = false;
       GroupBox17->Enabled = false;
       GroupBox17->Visible = false;

       GroupBox19->Visible = false;
       ValidateCheckBox->Visible = true;

       GroupBox18->Caption = "X-Axis Min/Max-Values";

    };
    if (AnzahlParameterRadioGroup->ItemIndex==1)
    {
       Chart2->Visible         = false;
	  // OpenGLAPPanel1->Visible = true;

       Parameter_X_Achse->Enabled = true;
       Parameter_X_Achse->Visible = true;
       GroupBox17->Enabled = true;
       GroupBox17->Visible = true;

       GroupBox18->Caption = "Y-Axis Min/Max-Values";

       GroupBox19->Visible = true;
       ValidateCheckBox->Visible = false;

	 //  OpenGLAPPanel1->Width = OpenGLAPPanel1->Width - 1;
	 //  OpenGLAPPanel1->Width = OpenGLAPPanel1->Width + 1 ;
    };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::OpenGLAPPanelInit(TObject *Sender)
{
  //  glShadeModel(GL_SMOOTH);	                                 // Enable Smooth Shading
  //  glClearColor(1.0f, 1.0f, 1.0f, 0.5f);	                 // White Background
  //  glClearDepth(1.0f);			                         // Depth Buffer Setup
  //  glEnable(GL_DEPTH_TEST);		                         // Enables Depth Testing
  //  glDepthFunc(GL_LEQUAL);			                 // The Type Of Depth Testing To Do
  //  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);	         // Really Nice Perspective Calculations
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::OpenGLAPPanelResize(TObject *Sender)
{
  //  if (OpenGLAPPanel1->Height==0)				 // Prevent A Divide By Zero By
  //   	OpenGLAPPanel1->Height = 1;  			         // Making Height Equal One

  //  glViewport(0,0,OpenGLAPPanel1->Width,OpenGLAPPanel1->Height);  // Reset The Current Viewport

  //  glMatrixMode(GL_PROJECTION);				 // Select The Projection Matrix
  //  glLoadIdentity();					         // Reset The Projection Matrix

  //  // Calculate The Aspect Ratio Of The Window
  //  // ----------------------------------------
  //  gluPerspective(45.0f,(GLfloat)OpenGLAPPanel1->Width/(GLfloat)OpenGLAPPanel1->Height,0.1f,100.0f);


  //  glMatrixMode(GL_MODELVIEW);				         // Select The Modelview Matrix
  //  glLoadIdentity();				       	         // Reset The Modelview Matrix
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ResPlotPaint(TObject *Sender)
{
    int i, j;
    int i__, j__;
    double rgb[3];

    double x, y, z;
    double x_min, y_min, z_max = 60.;
    double x_max, y_max;

    double Normierung, maxVal, minVal, ColorShift;
    double Radius, MitteX, MitteY;

    AnsiString BeschriftungX;
    AnsiString BeschriftungY;

  //  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	         // Clear Screen And Depth Buffer
  //  glLoadIdentity();					         // Reset The Current Modelview Matrix


    // Plot - nur wenn Daten da sind
    // =============================
    if (ResPlot->max_X>0) {


    x_min = ResPlot->AxisX[0];
    y_min = ResPlot->AxisY[0];
    x_max = ResPlot->AxisX[ResPlot->max_X-1];
    y_max = ResPlot->AxisY[ResPlot->max_Y-1];


    // Normieren der Ergebnisse
    // ========================
    minVal = StrToFloat(Opti_Plane_Min->Text);
    maxVal = StrToFloat(Opti_Plane_Max->Text);
    Normierung =  1. / (maxVal - minVal);


    // Zoom einstellen
    // ===============
    MitteX = ResPlot->max_X *0.5;
    MitteY = ResPlot->max_Y *0.5;
    Radius = (MitteX+MitteY)*5.0;

   // gluLookAt( MitteX, MitteY+Radius*ScrollBar10->Position/100., 20.+Radius*ScrollBar9->Position/100.,     // hier stehe ich
   //            MitteX, MitteY, 0.0,                                                                        // hier schaue ich hin
   //            0.0, 1.0, 0.0  );                                                                           // der hier zeigt nach oben

    // Daten
    // =====
    bool WithNorming = false;
    if (Radius*ScrollBar10->Position!=0) {
       WithNorming = true;
    };
	  /*
	glBegin(GL_QUADS);
    for (i__=2; i__<ResPlot->max_X; i__++)
    {
        for (j__=2; j__<ResPlot->max_Y; j__++)
        {
          if (ShowError1->Checked == false)
          {
            if (WithNorming)
            {
              mlPalette((ResPlot->Value[i__][j__]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__  , (ResPlot->Value[i__  ][j__  ]- minVal)*Normierung*5.0);
              mlPalette((ResPlot->Value[i__-1][j__]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__  , (ResPlot->Value[i__-1][j__  ]- minVal)*Normierung*5.0);
              mlPalette((ResPlot->Value[i__-1][j__-1]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__-1, (ResPlot->Value[i__-1][j__-1]- minVal)*Normierung*5.0);
              mlPalette((ResPlot->Value[i__][j__-1]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__-1, (ResPlot->Value[i__  ][j__-1]- minVal)*Normierung*5.0);
            } else {
              mlPalette((ResPlot->Value[i__][j__]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__  , 0.1f);
              mlPalette((ResPlot->Value[i__-1][j__]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__  , 0.1f);
              mlPalette((ResPlot->Value[i__-1][j__-1]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__-1, 0.1f);
              mlPalette((ResPlot->Value[i__][j__-1]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__-1, 0.1f);
            };
          } else {
              mlPalette((ResPlot->Error[i__][j__]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__  , 0.0f);
              mlPalette((ResPlot->Error[i__-1][j__]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__  , 0.0f);
              mlPalette((ResPlot->Error[i__-1][j__-1]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__-1, 0.0f);
              mlPalette((ResPlot->Error[i__][j__-1]-minVal)*Normierung, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__-1, 0.0f);
          };
        };
    };
    glEnd();


    // Gitter-Linie
    // ============
    glColor3f(0.85, 0.85, 0.85); // grey
    glBegin(GL_LINES);
         for (i=1; i<=ResPlot->max_X; i++)
         {
            x = ResPlot->AxisX[i];
    	glVertex3f( i,  0.0f-0.25f,  0.0f);                	// X/Y-Plane
    	glVertex3f( i,  ResPlot->max_Y+0.25f,  0.0f);
         }

         for (j=1; j<=ResPlot->max_Y; j++)
         {
            y = ResPlot->AxisY[j];
    	glVertex3f( 0.0f-0.25f,  j,  0.0f);
    	glVertex3f( ResPlot->max_X+0.25f,  j,  0.0f);
         }
    glEnd();


    // Legende
    // =======
    glBegin(GL_QUADS);
    i__ = ResPlot->max_X+2;

    int min_j__, max_j__, rgb_index__;
    double rgb_delta__;

    min_j__ = ResPlot->max_Y-5;
    max_j__ = ResPlot->max_Y;

    rgb_delta__ = 1. / (max_j__-min_j__);
    rgb_index__ = 0;

    for (j__=min_j__; j__<max_j__; j__++)
        {
              mlPalette(rgb_delta__*rgb_index__+rgb_delta__, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__  , 0.0f);
              mlPalette(rgb_delta__*rgb_index__+rgb_delta__, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__  , 0.0f);
              mlPalette(rgb_delta__*rgb_index__, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__-1, j__-1, 0.0f);
              mlPalette(rgb_delta__*rgb_index__, rgb, Sender);
              glColor3f (rgb[0], rgb[1], rgb[2]);
              glVertex3f(i__  , j__-1, 0.0f);

              rgb_index__++;
        };
    glEnd();


    // Axen
    // ====
    glColor3f(0.0, 0.0, 0.0); // black
    glBegin(GL_LINES);
    	glVertex3f( 0.0f-0.5,  0.0f,  0.0f);		// X-Axis
    	glVertex3f( ResPlot->max_X+0.5,  0.0f,  0.0f);

    	glVertex3f( 0.0f, 0.0f-0.5,  0.0f);		// Y-Axis
    	glVertex3f( 0.0f, ResPlot->max_Y+0.5,  0.0f);
    glEnd();


    // Beschriftung
    // ============
    glTranslatef( 0.0f, 0.0f, 0.0f);

    glPushMatrix();
    double ScrollBar1Position = 0;
    double ScrollBar2Position = 0;
    glTranslatef( 10.+Radius*ScrollBar1Position/100., -3.5+Radius*ScrollBar2Position/100., 0.0);        // 1.)
    BeschriftungX = DPara_->Names[Parameter_X_Achse->ItemIndex+1];
    OpenGLAPPanel1->Draw3DText(BeschriftungX);
//    glTranslatef( -10.-Radius*ScrollBar1->Position/100., 3.5-Radius*ScrollBar2->Position/100., 0.0);
    glPopMatrix();

    glPushMatrix();
    double ScrollBar3Position = 0;
    double ScrollBar4Position = -3;
    glRotatef( 90., 0.0f, 0.0f, 1.0f);
    glTranslatef( 10.+Radius*ScrollBar3Position/100., 5.+Radius*ScrollBar4Position/100., 0);             // 2.)
    BeschriftungY = DPara_->Names[Parameter_Y_Achse->ItemIndex+1];
    OpenGLAPPanel1->Draw3DText(BeschriftungY);
//    glTranslatef( -10.-Radius*ScrollBar3->Position/100., -5-Radius*ScrollBar4->Position/100., 0);
//    glRotatef( -90., 0.0f, 0.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    double ScrollBar5Position = 4.;
    double ScrollBar6Position = 3.;
    glTranslatef( -2.0+Radius*ScrollBar5Position/100., -3.5+Radius*ScrollBar6Position/100., 0.0);      // 3.)
    glScalef( 0.5, 0.5, 0.5);
//    Memo1->Lines->Add(" ->    ...:\t" + FloatToStr(ScrollBar5->Position) + "\t\t" + FloatToStr(ScrollBar6->Position)  );
    for (i=1; i<ResPlot->max_X; i=i+2)
         {
            x = ResPlot->AxisX[i];
            if (x>=10000.)
               {
                   BeschriftungX = FloatToStrF(x,ffFixed,4,3) + "   ";
               };
            if (x>=1000.)
               {
                   BeschriftungX = FloatToStrF(x,ffFixed,4,3) + "    ";
               };
            if (x>=100.)
               {
                   BeschriftungX = FloatToStrF(x,ffFixed,4,3) + "     ";
               };
            if (x>=10.)
               {
                   BeschriftungX = FloatToStrF(x,ffFixed,4,3) + "      ";
               };
            if (x<10.)
               {
                   BeschriftungX = FloatToStrF(x,ffFixed,4,3) + "       ";
               };

            OpenGLAPPanel1->Draw3DText(BeschriftungX);
         };


//    glScalef( 2.0f, 2.0f, 2.0f);
//    glTranslatef( -2.0-Radius*ScrollBar5->Position/100., -3.5-Radius*ScrollBar6->Position/100., 0.0);      // 3.)
    glPopMatrix();


    glPushMatrix();
    double ScrollBar7Position = 17.;
    double ScrollBar8Position = -6.;
    glTranslatef( -13.5+Radius*ScrollBar7Position/100., 5.2+Radius*ScrollBar8Position/100., 0.0);      // 4.)
//  Memo1->Lines->Add(" ->    ...:\t" + FloatToStr(ScrollBar7->Position) + "\t\t" + FloatToStr(ScrollBar8->Position)  );
//    glTranslatef( -13.5+(17./100.), 5.2-(6/100.), 0.0);      // 4.)
    glRotatef( 90., 0.0f, 0.0f, 1.0f);
    glScalef( 0.5, 0.5, 0.5);
    for (i=1; i<ResPlot->max_Y; i=i+2)
         {
            y = ResPlot->AxisY[i];
            if (y>=10000.)
               {
                   BeschriftungY = FloatToStrF(y,ffFixed,4,3) + "   ";
               };
            if (y>=1000.)
               {
                   BeschriftungY = FloatToStrF(y,ffFixed,4,3) + "    ";
               };
            if (y>=100.)
               {
                   BeschriftungY = FloatToStrF(y,ffFixed,4,3) + "     ";
               };
            if (y>=10.)
               {
                   BeschriftungY = FloatToStrF(y,ffFixed,4,3) + "      ";
               };
            if (y<10.)
               {
                   BeschriftungY = FloatToStrF(y,ffFixed,4,3) + "       ";
               };

            OpenGLAPPanel1->Draw3DText(BeschriftungY);
		 };
		 */
	};     // ResPlot->max_X>0
	 /*
//    glScalef( 2.0, 2.0, 2.0);
//    glRotatef(-90., 0.0f, 0.0f, 1.0f);
//    glTranslatef( -13.5-Radius*ScrollBar7->Position/100., 5.2-Radius*ScrollBar8->Position/100., 0.0);      // 4.)
    glPopMatrix();

    glPushMatrix();
    double ScrollBar13Position = -18;
    double ScrollBar14Position =  29;
    glTranslatef( 20+10+1.4+Radius*ScrollBar13Position/100., -10+1.9+Radius*ScrollBar14Position/100., 0.0);
    glScalef( 0.8, 0.8, 0.8);
    OpenGLAPPanel1->Draw3DText(  FloatToStrF( StrToFloat(Opti_Plane_Max->Text),ffFixed,6,4) );
//  Memo1->Lines->Add(" ->    ...:\t" + FloatToStr(ScrollBar13->Position) + "\t\t" + FloatToStr(ScrollBar14->Position)  );
//    glScalef( 1.25, 1.25, 1.25);
    glPopMatrix();


    glPushMatrix();
    glTranslatef( 20+10+1.4+Radius*ScrollBar13Position/100., -10+1.9+Radius*ScrollBar14Position/100., 0.0);
	glTranslatef( 0.0, -4.9, 0.0);
	glScalef( 0.8, 0.8, 0.8);
	OpenGLAPPanel1->Draw3DText(  FloatToStrF( StrToFloat(Opti_Plane_Min->Text),ffFixed,6,4) );
//Memo1->Lines->Add(" ->    ...:\t" + FloatToStr(ScrollBar13->Position) + "\t\t" + FloatToStr(ScrollBar14->Position)  );
//Memo1->Lines->Add(" ->    ...:\t" + FloatToStr(ScrollBar13->Position) + "\t\t" + FloatToStr(ScrollBar14->Position)  );
//    glScalef( 1.25, 1.25, 1.25);
	glPopMatrix();

	glPushMatrix();
	glTranslatef( 20+10+1.4+Radius*ScrollBar13Position/100., -10+1.9+Radius*ScrollBar14Position/100., 0.0);
	glTranslatef( -2.3, -4.9, 0.0);
	glTranslatef( 0, 6.4, 0.0);
	if (ShowError1->Checked == false) {
	  OpenGLAPPanel1->Draw3DText(  DPara_->Names[Optimization_Parameter->ItemIndex+1] );
	} else {
	  OpenGLAPPanel1->Draw3DText(  "mean distance" );
	};
	glPopMatrix();
	 */
  //  Memo2->Lines->Add(" ->    ...:\t" + FloatToStr(ScrollBar1->Position/10.) + "\t\t" + FloatToStr(ScrollBar2->Position/10.)  );

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::OptimizationWithCorrelationAnalysis(TObject *Sender)
{
    int    OptiPara1Index;
    double OptiPara1Value;
    int    OptiPara2Index;
    double OptiPara2Value;

    int    i, j, index, Sensitivity_Parameter;
    int    do_X, do_Y;
    double mean, deviation, min_val, max_val;
    double stdError_;

    int    Index_rechteSeite;
    double steigung[10000], EinzelFehler[10000], axenabschnitt;
    double schaetzer[10000];
    double rquadrat;

    double OptiPara1ValueMin, OptiPara1ValueMax, OptiPara1ValueDelta;
    double OptiPara2ValueMin, OptiPara2ValueMax, OptiPara2ValueDelta;
    double summe_schaetzer;


    Index_rechteSeite = Optimization_Parameter->ItemIndex+1;

    OptiPara1Index    = Parameter_Y_Achse->ItemIndex+1;
    OptiPara2Index    = Parameter_X_Achse->ItemIndex+1;

    OptiPara1ValueMin = StrToFloat(Opti_YAxis_Min->Text);
    OptiPara2ValueMin = StrToFloat(Opti_XAxis_Min->Text);

    OptiPara1ValueMax = StrToFloat(Opti_YAxis_Max->Text);
    OptiPara2ValueMax = StrToFloat(Opti_XAxis_Max->Text);

    ResPlot->max_X = 14;
    ResPlot->max_Y = 14;

    OptiPara1ValueDelta =  (OptiPara1ValueMax - OptiPara1ValueMin) / ResPlot->max_X;
    OptiPara2ValueDelta =  (OptiPara2ValueMax - OptiPara2ValueMin) / ResPlot->max_Y;


    for (i=0; i<ResPlot->max_X; i++)
    {
        ResPlot->AxisX[i] = OptiPara1ValueMin + i*OptiPara1ValueDelta;
    };

    for (i=0; i<ResPlot->max_Y; i++)
    {
        ResPlot->AxisY[i] = OptiPara2ValueMin + i*OptiPara2ValueDelta;
    };


    // Korrelations-Analyse
    // --------------------
    KorrelationsAnalyse2(DPara_, Index_rechteSeite, MeanPara_, SensiPara_, steigung, &axenabschnitt, &rquadrat, EinzelFehler, schaetzer );

    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
       for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
       {
       OptiPara1Value = ResPlot->AxisX[do_X];
       OptiPara2Value = ResPlot->AxisY[do_Y];

       DoOptimization(DPara_, Index_rechteSeite, MeanPara_, SensiPara_, steigung, schaetzer,
                      OptiPara1Index, OptiPara1Value, OptiPara2Index, OptiPara2Value );

       summe_schaetzer = 0;
       for (i=0; i<(SensiPara_->NumberofValues)/2; i++)
       {
          // summe_schaetzer = summe_schaetzer + fabs(schaetzer[i]) + fabs(schaetzer[(SensiPara_->NumberofValues)/2+i]);
           summe_schaetzer = summe_schaetzer + (schaetzer[i]) + (schaetzer[(SensiPara_->NumberofValues)/2+i]);
       };
       ResPlot->Value[do_X][do_Y] = summe_schaetzer;

       }
    };

    Memo1->Lines->Add(" -> Correlation calculation finished ... ");
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::DoButtonClick(TObject *Sender)
{

    if (ParetoAnalysis1->Checked) {
      CorrelationWithInterpolationForParetoAnalysis(Sender);
    } else {
      if (AnzahlParameterRadioGroup->ItemIndex==0)
      {
         CorrelationWithInterpolationOneParameter(Sender);
      };
      if (AnzahlParameterRadioGroup->ItemIndex==1)
      {
         CorrelationWithInterpolationTwoParameter(Sender);
      };
    };

    Set_min_maxClick(Sender);

    PlotLoadSlipBtnClick(Sender);
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::CorrelationWithInterpolationOneParameter(TObject *Sender)
{
    int    OptiPara1Index;
    double OptiPara1Value;
    int    OptiPara2Index;
    double OptiPara2Value;

    int    i, j, index, nVal, nPara, Index_rechteSeite;
    int    do_X, do_Y;
    double mean, deviation, min_val, max_val;
    double stdError_;

    double sum_mittlereEntfernung, mittlereEntfernung;
    int    Index_mittlereEntfernung;

    double OptiPara1ValueMin, OptiPara1ValueMax, OptiPara1ValueDelta;
    double OptiPara2ValueMin, OptiPara2ValueMax, OptiPara2ValueDelta;
    double summe_schaetzer;

    double loesung;
    bool temp_switch1;

    Index_rechteSeite = Optimization_Parameter->ItemIndex+1;

    OptiPara1Index    = Parameter_Y_Achse->ItemIndex+1;

    OptiPara1ValueMin = StrToFloat(Opti_YAxis_Min->Text);
    OptiPara1ValueMax = StrToFloat(Opti_YAxis_Max->Text);

    ResPlot->max_Y = ScrollBar11->Position;

    OptiPara1ValueDelta = (OptiPara1ValueMax - OptiPara1ValueMin) / ResPlot->max_Y;

    for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
    {
        ResPlot->AxisY[do_Y] = OptiPara1ValueMin + do_Y*OptiPara1ValueDelta;
    };
    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
        ResPlot->AxisX[do_X] = OptiPara2ValueMin + do_X*OptiPara2ValueDelta;
    };


    // Min/Max-Parameter belegen um Grenzen fuer Normierung zu finden
    // --------------------------------------------------------------
    MeanPara_->NumberofParameters = DPara_->NumberofParameters;
    MeanPara_->NumberofValues     = 2;
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        getStatistics(DPara_, nPara, &mean, &deviation, &min_val, &max_val);
        MeanPara_->Value[nPara][0] = min_val;
        MeanPara_->Value[nPara][1] = max_val;
    };
    for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
    {
        OptiPara1Value = ResPlot->AxisY[do_Y];

        MeanPara_->Value[OptiPara1Index][0] = min( MeanPara_->Value[OptiPara1Index][0], OptiPara1Value);
        MeanPara_->Value[OptiPara1Index][1] = max( MeanPara_->Value[OptiPara1Index][1], OptiPara1Value);
    };


    // Eingabefehler abfangen
    // ----------------------
    if (OptiPara1Index==Index_rechteSeite)
       {
          DoError("WARNING: Input parameter is equal to optimisation parameter!");
          return;
       };


    // Berechnung Outputparameter durchfuehren
    // ---------------------------------------
    Series7->Clear();
    Series9->Clear();
    Series10->Clear();
    Series17->Clear();
    Series18->Clear();
    sum_mittlereEntfernung = 0.0;
    Index_mittlereEntfernung = 0;


    if (PlotValuesCheckBox->Checked) Memo2->Lines->Add(" -> ***" );

    if (ShowReferenceCurve)
    {
       for (do_Y=ShowCurveFrom; do_Y<=ShowCurveTo; do_Y++) {
          Series17->AddXY(DPara_->Value[OptiPara1Index][do_Y],DPara_->Value[Index_rechteSeite][do_Y],"",clGreen);
       };
    };

    for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
    {
        SensiPara_->NumberofValues = 1;
        SensiPara_->NumberofParameters = DPara_->NumberofParameters;
        for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
        {
            SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara];
        };

        OptiPara1Value = ResPlot->AxisY[do_Y];
        SensiPara_->Value[OptiPara1Index][0] = OptiPara1Value;

        //  Auch fuer Outputgreossen soll Parametervariation moeglich sein
        // ---------------------------------------------------------------
        temp_switch1 = false;
        if (DPara_->OutFlag[OptiPara1Index]==true) {
           DPara_->OutFlag[OptiPara1Index] = false;
           temp_switch1 = true;
        };

        loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar12->Position, &mittlereEntfernung, ShowCurveFrom, ShowCurveTo, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
        sum_mittlereEntfernung += mittlereEntfernung;
        Index_mittlereEntfernung++;
        if (temp_switch1==true) {
           DPara_->OutFlag[OptiPara1Index] = true;
        };

        if (ShowError1->Checked) {
           Series9->AddXY(OptiPara1Value,mittlereEntfernung,"",clRed);
        } else {

           if (ShowReferenceCurve) {
                  if (CalculateReference1Para1->Checked) {
                    Series19->AddXY(OptiPara1Value,loesung,"",clRed);
                  } else {
                    Series18->AddXY(OptiPara1Value,loesung,"",clBlue);
                  };
           } else {
             if (Fire->Checked) {
                Series7->Pointer->Brush->Color = clRed; };
             if (Ice->Checked) {
                Series7->Pointer->Brush->Color = clBlue; };
             if (Grass->Checked) {
                Series7->Pointer->Brush->Color = clLime; };

             Series7->AddXY(OptiPara1Value,loesung,"",clBlack);
           };
        };

        if (PlotValuesCheckBox->Checked) Memo2->Lines->Add(" \t " + (AnsiString)loesung + "\t" + (AnsiString)OptiPara1Value);

    };
    if (PlotValuesCheckBox->Checked) Memo2->Lines->Add(" -> ***" );

    mittlereEntfernung /= (double)Index_mittlereEntfernung;
    Memo1->Lines->Add(" -> Correlation calculation finished ... number of raster-points: " + IntToStr(ResPlot->max_Y) + " ... number of supporting-points: " + IntToStr(ScrollBar12->Position) + " ... mean distance: " + FloatToStrF(mittlereEntfernung,ffGeneral,6,6) );
    AccuracySeries1->AddXY( ScrollBar12->Position, mittlereEntfernung);
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::CorrelationWithInterpolationTwoParameter(TObject *Sender)
{
    int    OptiPara1Index;
    double OptiPara1Value;
    int    OptiPara2Index;
    double OptiPara2Value;

    int    i, j, index, nVal, nPara, Index_rechteSeite;
    int    do_X, do_Y;
    double mean, deviation, min_val, max_val;
    double stdError_;

    double sum_mittlereEntfernung, mittlereEntfernung;
    int    Index_mittlereEntfernung;

    double OptiPara1ValueMin, OptiPara1ValueMax, OptiPara1ValueDelta;
    double OptiPara2ValueMin, OptiPara2ValueMax, OptiPara2ValueDelta;
    double summe_schaetzer;

    double loesung;
    bool temp_switch1, temp_switch2;

    Index_rechteSeite = Optimization_Parameter->ItemIndex+1;

    OptiPara1Index    = Parameter_Y_Achse->ItemIndex+1;
    OptiPara2Index    = Parameter_X_Achse->ItemIndex+1;

    OptiPara1ValueMin = StrToFloat(Opti_YAxis_Min->Text);
    OptiPara2ValueMin = StrToFloat(Opti_XAxis_Min->Text);

    OptiPara1ValueMax = StrToFloat(Opti_YAxis_Max->Text);
    OptiPara2ValueMax = StrToFloat(Opti_XAxis_Max->Text);

    ResPlot->max_Y = ScrollBar11->Position;
    ResPlot->max_X = ScrollBar11->Position;

    OptiPara1ValueDelta = (OptiPara1ValueMax - OptiPara1ValueMin) / ResPlot->max_Y;
    OptiPara2ValueDelta = (OptiPara2ValueMax - OptiPara2ValueMin) / ResPlot->max_X;

    for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
    {
        ResPlot->AxisY[do_Y] = OptiPara1ValueMin + do_Y*OptiPara1ValueDelta;
    };
    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
        ResPlot->AxisX[do_X] = OptiPara2ValueMin + do_X*OptiPara2ValueDelta;
    };

    // Min/Max-Parameter belegen
    // -------------------------
    MeanPara_->NumberofParameters = DPara_->NumberofParameters;
    MeanPara_->NumberofValues     = 2;
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        getStatistics(DPara_, nPara, &mean, &deviation, &min_val, &max_val);
        MeanPara_->Value[nPara][0] = min_val;
        MeanPara_->Value[nPara][1] = max_val;
    };
    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
       for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
       {
           OptiPara1Value = ResPlot->AxisY[do_Y];
           OptiPara2Value = ResPlot->AxisX[do_X];

           MeanPara_->Value[OptiPara1Index][0] = min( MeanPara_->Value[OptiPara1Index][0], OptiPara1Value);
           MeanPara_->Value[OptiPara1Index][1] = max( MeanPara_->Value[OptiPara1Index][1], OptiPara1Value);

           MeanPara_->Value[OptiPara2Index][0] = min( MeanPara_->Value[OptiPara2Index][0], OptiPara2Value);
           MeanPara_->Value[OptiPara2Index][1] = max( MeanPara_->Value[OptiPara2Index][1], OptiPara2Value);
       }
    };


    // Berechnung Outputparameter durchfuehren
    // ---------------------------------------
    sum_mittlereEntfernung = 0.0;
    Index_mittlereEntfernung = 0;
    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
       for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
       {
           SensiPara_->NumberofValues = 1;
           SensiPara_->NumberofParameters = DPara_->NumberofParameters;
           for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
           {
               SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara]; //mean;
           };

           OptiPara1Value = ResPlot->AxisY[do_Y];
           OptiPara2Value = ResPlot->AxisX[do_X];

           SensiPara_->Value[OptiPara1Index][0] = OptiPara1Value;
           SensiPara_->Value[OptiPara2Index][0] = OptiPara2Value;

           // Eingabefehler abfangen
           // ----------------------
           if (OptiPara1Index==OptiPara2Index)
              {
                 DoError("WARNING: Two input parameters are equal!");
                 return;
              };
           if (OptiPara1Index==Index_rechteSeite)
              {
                 DoError("WARNING: Input parameter is equal to optimisation parameter!");
                 return;
              };
           if (OptiPara2Index==Index_rechteSeite)
              {
                 DoError("WARNING: Input parameter is equal to optimisation parameter!");
                 return;
              };

           //  Auch fuer Outputgreossen soll Parametervariation moeglich sein
           // ---------------------------------------------------------------
           temp_switch1 = false;
           if (DPara_->OutFlag[OptiPara1Index]==true) {
              DPara_->OutFlag[OptiPara1Index] = false;
              temp_switch1 = true;
           };
           temp_switch2 = false;
           if (DPara_->OutFlag[OptiPara2Index]==true) {
              DPara_->OutFlag[OptiPara2Index] = false;
              temp_switch2 = true;
           };


           loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar12->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
           sum_mittlereEntfernung += mittlereEntfernung;
           Index_mittlereEntfernung++;

           if (temp_switch1==true) {
              DPara_->OutFlag[OptiPara1Index] = true;
           };
           if (temp_switch2==true) {
              DPara_->OutFlag[OptiPara2Index] = true;
           };

           ResPlot->Value[do_X][do_Y] = loesung;
           ResPlot->Error[do_X][do_Y] = mittlereEntfernung;
       }
    };

    sum_mittlereEntfernung /= (double)Index_mittlereEntfernung;
    Memo1->Lines->Add(" -> Correlation calculation finished ... number of raster-points: " + IntToStr(ResPlot->max_X) + "x" + IntToStr(ResPlot->max_Y) + " ... number of supporting-points: " + IntToStr(ScrollBar12->Position)  + " ... mean distance: " + FloatToStrF(mittlereEntfernung,ffGeneral,6,6) + " (view: " + IntToStr(ScrollBar9->Position) + "; " + IntToStr(ScrollBar10->Position) + ")" );
    AccuracySeries1->AddXY( ScrollBar12->Position, mittlereEntfernung);

};

//---------------------------------------------------------------------------
//ExperimenceParaGroupBox
void __fastcall TReasonsForm::CorrelationWithInterpolationForParetoAnalysis(TObject *Sender)
{
    int    OptiPara1Index;
    double OptiPara1Value;
    int    OptiPara2Index;
    double OptiPara2Value;

    int    i, j, index, nVal, nPara, Index_rechteSeite;
    int    do_X, do_Y, do_Val, do_all;
    double mean, deviation, min_val, max_val;
    double stdError_;

    double sum_mittlereEntfernung, mittlereEntfernung;
    int    Index_mittlereEntfernung;

    double OptiPara1ValueMin, OptiPara1ValueMax, OptiPara1ValueDelta;
    double OptiPara2ValueMin, OptiPara2ValueMax, OptiPara2ValueDelta;
    double summe_schaetzer;

    double loesung;

    Index_rechteSeite = Optimization_Parameter->ItemIndex+1;

    OptiPara1Index    = Parameter_Y_Achse->ItemIndex+1;

    OptiPara1ValueMin = StrToFloat(Opti_YAxis_Min->Text);
    OptiPara1ValueMax = StrToFloat(Opti_YAxis_Max->Text);

    ResPlot->max_Y = ScrollBar11->Position;

    OptiPara1ValueDelta = (OptiPara1ValueMax - OptiPara1ValueMin) / ResPlot->max_Y;



    // Min/Max-Parameter belegen um Grenzen fuer Normierung zu finden
    // --------------------------------------------------------------
    MeanPara_->NumberofParameters = DPara_->NumberofParameters;
    MeanPara_->NumberofValues     = 2;
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        MeanPara_->Value[nPara][0] = DPara_->min[nPara];
        MeanPara_->Value[nPara][1] = DPara_->max[nPara];
    };
    for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
    {
        OptiPara1Value = ResPlot->AxisY[do_Y];

        MeanPara_->Value[OptiPara1Index][0] = min( MeanPara_->Value[OptiPara1Index][0], OptiPara1Value);
        MeanPara_->Value[OptiPara1Index][1] = max( MeanPara_->Value[OptiPara1Index][1], OptiPara1Value);
    };


    // Berechnung des Outputparameter durchfuehren
    // -------------------------------------------
    Series7->Clear();
    Series9->Clear();
    Series10->Clear();
    for (do_Val = 1; do_Val<DPara_->NumberofValues; do_Val++) {
         if (Ice->Checked)   Series7->AddXY(DPara_->Value[OptiPara1Index][do_Val], DPara_->Value[Index_rechteSeite][do_Val],"",clBlue);
         if (Fire->Checked)  Series9->AddXY(DPara_->Value[OptiPara1Index][do_Val], DPara_->Value[Index_rechteSeite][do_Val],"",clBlue);
         if (Grass->Checked) Series10->AddXY(DPara_->Value[OptiPara1Index][do_Val], DPara_->Value[Index_rechteSeite][do_Val],"",clBlue);
    };
    sum_mittlereEntfernung = 0.0;
    Index_mittlereEntfernung = 0;

    if (PlotValuesCheckBox->Checked) {
      Memo2->Visible = true;
    } else {
      Memo2->Visible = false;
    };

    if (PlotValuesCheckBox->Checked) Memo2->Lines->Add(" -> ***" );
    int Anzahl_Vali=2;
    if (ValidateCheckBox->Checked) Anzahl_Vali=DPara_->NumberofValues;
    for (do_all = 0; do_all<=Anzahl_Vali; do_all++)
    {
        SensiPara_->NumberofValues = 1;
        SensiPara_->NumberofParameters = DPara_->NumberofParameters;
        for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
        {
            if (ValidateCheckBox->Checked) {
               SensiPara_->Value[nPara][0] = DPara_->Value[nPara][do_all];
            } else {
               SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara];
            };
        };

        OptiPara1Value = Abstandsmethode( OptiPara1Index, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar12->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
        sum_mittlereEntfernung += mittlereEntfernung;
        Index_mittlereEntfernung++;




        for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
        {
            if (ValidateCheckBox->Checked) {
               SensiPara_->Value[nPara][0] = DPara_->Value[nPara][do_all];
            } else {
               SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara];
            };
        };

        loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar12->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
        sum_mittlereEntfernung += mittlereEntfernung;
        Index_mittlereEntfernung++;

        Series8->AddXY(OptiPara1Value,loesung,"",clRed);

        if (PlotValuesCheckBox->Checked) Memo2->Lines->Add(" \t " + (AnsiString)loesung + "\t" + (AnsiString)OptiPara1Value);

    };
    if (PlotValuesCheckBox->Checked) Memo2->Lines->Add(" -> ***" );

    mittlereEntfernung /= (double)Index_mittlereEntfernung;
    Memo1->Lines->Add(" -> Correlation calculation finished ... number of raster-points: " + IntToStr(ResPlot->max_Y) + " ... number of supporting-points: " + IntToStr(ScrollBar12->Position) + " ... mean distance: " + FloatToStrF(mittlereEntfernung,ffGeneral,6,6) );
    AccuracySeries1->AddXY( ScrollBar12->Position, mittlereEntfernung);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::SensitivityWithInterpolation(TObject *Sender)
{

   // *****
   // T.B.D
   // *****

    int    OptiPara1Index;
    double OptiPara1Value;
    int    OptiPara2Index;
    double OptiPara2Value;

    int    i, j, index, nVal, nPara, Index_rechteSeite;
    int    do_X, do_Y;
    double mean, deviation, min_val, max_val;
    double stdError_;

    double steigung[10000], EinzelFehler[10000], axenabschnitt;
    double schaetzer[10000];
    double mittlereEntfernung;

    double OptiPara1ValueMin, OptiPara1ValueMax, OptiPara1ValueDelta;
    double OptiPara2ValueMin, OptiPara2ValueMax, OptiPara2ValueDelta;
    double summe_schaetzer;

    double loesung;

    Index_rechteSeite = Optimization_Parameter->ItemIndex+1;

    OptiPara1Index    = Parameter_Y_Achse->ItemIndex+1;
    OptiPara2Index    = Parameter_X_Achse->ItemIndex+1;

    OptiPara1ValueMin = StrToFloat(Opti_YAxis_Min->Text);
    OptiPara2ValueMin = StrToFloat(Opti_XAxis_Min->Text);

    OptiPara1ValueMax = StrToFloat(Opti_YAxis_Max->Text);
    OptiPara2ValueMax = StrToFloat(Opti_XAxis_Max->Text);

    ResPlot->max_X = ScrollBar11->Position;
    ResPlot->max_Y = ScrollBar11->Position;

    OptiPara1ValueDelta = (OptiPara1ValueMax - OptiPara1ValueMin) / ResPlot->max_X;
    OptiPara2ValueDelta = (OptiPara2ValueMax - OptiPara2ValueMin) / ResPlot->max_Y;

    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
        ResPlot->AxisX[do_X] = OptiPara1ValueMin + do_X*OptiPara1ValueDelta;
    };
    for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
    {
        ResPlot->AxisY[do_Y] = OptiPara2ValueMin + do_Y*OptiPara2ValueDelta;
    };

    // Min/Max-Parameter belegen
    // -------------------------
    MeanPara_->NumberofParameters = DPara_->NumberofParameters;
    MeanPara_->NumberofValues     = 2;
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        getStatistics(DPara_, nPara, &mean, &deviation, &min_val, &max_val);
        MeanPara_->Value[nPara][0] = min_val;
        MeanPara_->Value[nPara][1] = max_val;
    };

    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
       for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
       {
           OptiPara1Value = ResPlot->AxisX[do_X];
           OptiPara2Value = ResPlot->AxisY[do_Y];

           MeanPara_->Value[OptiPara1Index][0] = min( MeanPara_->Value[OptiPara1Index][0], OptiPara1Value);
           MeanPara_->Value[OptiPara1Index][1] = max( MeanPara_->Value[OptiPara1Index][1], OptiPara1Value);

           MeanPara_->Value[OptiPara2Index][0] = min( MeanPara_->Value[OptiPara2Index][0], OptiPara2Value);
           MeanPara_->Value[OptiPara2Index][1] = max( MeanPara_->Value[OptiPara2Index][1], OptiPara2Value);
       }
    };


    // Sensitivitaetsrechnung durchfuehren
    // -----------------------------------
    for (do_X = 1; do_X<ResPlot->max_X; do_X++)
    {
       for (do_Y = 1; do_Y<ResPlot->max_Y; do_Y++)
       {
           SensiPara_->NumberofValues = 1;
           SensiPara_->NumberofParameters = DPara_->NumberofParameters;
           for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
           {
               getStatistics(DPara_, nPara, &mean, &deviation, &min_val, &max_val);
               SensiPara_->Value[nPara][0] = mean;
           };

           OptiPara1Value = ResPlot->AxisX[do_X];
           OptiPara2Value = ResPlot->AxisY[do_Y];

           SensiPara_->Value[OptiPara1Index][0] = OptiPara1Value;
           SensiPara_->Value[OptiPara2Index][0] = OptiPara2Value;


           if (OptiPara1Value==OptiPara2Value) Memo1->Lines->Add(" -> This operation is not possible !!! ");

           loesung = Abstandsmethode( Index_rechteSeite, DPara_, SensiPara_, 0, NormPara_, MeanPara_, ScrollBar12->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex, &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
           /*
           if (do_X==1 && do_Y==2)
           Memo2->Lines->Add(" ->    ...:\t" + FloatToStr(do_X) + "/" + FloatToStr(do_Y)  + "/  " + FloatToStr(OptiPara1Value)  + "  /  " + FloatToStr(OptiPara2Value) + "...\t" + FloatToStr(loesung)  );

           if (do_X==2 && do_Y==1)
           Memo2->Lines->Add(" ->    ...:\t" + FloatToStr(do_X) + "/" + FloatToStr(do_Y)  + "/  " + FloatToStr(OptiPara1Value)  + "  /  " + FloatToStr(OptiPara2Value) + "...\t" + FloatToStr(loesung)  );
           */

           ResPlot->Value[do_X][do_Y] = loesung;
           ResPlot->Error[do_X][do_Y] = mittlereEntfernung;
       }
    };

    Memo1->Lines->Add(" -> Correlation calculation finished ... number of raster-points: " + IntToStr(ResPlot->max_X) + "x" + IntToStr(ResPlot->max_Y) + " ... supporting points: " + IntToStr(ScrollBar12->Position) + " (" + IntToStr(ScrollBar9->Position) + "; " + IntToStr(ScrollBar10->Position) + ")" );
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::Optimization_ParameterClick(TObject *Sender)
{

   // *****
   // T.B.D
   // *****

    int Index_rechteSeite = Optimization_Parameter->ItemIndex+1;
    int OptiPara1Index    = Parameter_Y_Achse->ItemIndex+1;
    int OptiPara2Index    = Parameter_X_Achse->ItemIndex+1;

    double mean1, mean2, deviation, min_val1, min_val2, max_val1, max_val2;

    getStatistics(DPara_, OptiPara1Index, &mean1, &deviation, &min_val1, &max_val1);
    getStatistics(DPara_, OptiPara2Index, &mean2, &deviation, &min_val2, &max_val2);
    if (!(ParetoAnalysis1->Checked)) {
    Memo2->Lines->Add(" ->  -----------------------------------------------------------------------------------" );
    Memo2->Lines->Add(" ->    Dargestellter Parameter (" + DPara_->Names[Index_rechteSeite] + "):" );
    Memo2->Lines->Add(" ->  -----------------------------------------------------------------------------------" );
    Memo2->Lines->Add(" ->    \t\tY-Achse\t\tX-Achse" );
    Memo2->Lines->Add(" ->    \t\t" + DPara_->Names[OptiPara1Index] + "\t\t" + DPara_->Names[OptiPara2Index]  );
    Memo2->Lines->Add(" ->    mean:\t" + FloatToStrF(mean1,ffGeneral,6,6) + "\t\t" + FloatToStrF(mean2,ffGeneral,6,6)  );
    Memo2->Lines->Add(" ->    min:\t\t" + FloatToStrF(min_val1,ffGeneral,6,6) + "\t\t" + FloatToStrF(min_val2,ffGeneral,6,6)  );
    };

    if (KeepMinMaxValues1->Checked)
    {
       Opti_YAxis_Min->Text = FloatToStrF(min_val1,ffGeneral,6,6);
       Opti_YAxis_Max->Text = FloatToStrF(max_val1,ffGeneral,6,6);

       Opti_XAxis_Min->Text = FloatToStrF(min_val2,ffGeneral,6,6);
       Opti_XAxis_Max->Text = FloatToStrF(max_val2,ffGeneral,6,6);
    };

    if (ShowError1->Checked) {
       Chart2->LeftAxis->Title->Caption = "mean distance /-";
    } else {
       Chart2->LeftAxis->Title->Caption = DPara_->Names[Index_rechteSeite];
    };
    Chart2->BottomAxis->Title->Caption = DPara_->Names[OptiPara1Index];
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Copy4Click(TObject *Sender)
{

    if (AnzahlParameterRadioGroup->ItemIndex==0)
    {
       Chart2->CopyToClipboardMetafile(true);
    };
    if (AnzahlParameterRadioGroup->ItemIndex==1)
    {
       // BMP raussschreiben
       // ------------------
       SaveDialog1->Title = "Save Sensitivity-Plot";
       SaveDialog1->Options << ofFileMustExist;
       SaveDialog1->Filter = "Data files All files (*.bmp)|*.bmp";
       SaveDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
       SaveDialog1->InitialDir = "";    // ExtractFilePath(FileName);
       SaveDialog1->Execute();

	  // OpenGLAPPanel1->SaveOpenGLPanelToFile(SaveDialog1->FileName);
    };
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Set_min_maxClick(TObject *Sender)
{
    int    i, j;
    double minVal, maxVal;


    // Farben der Loesungseben festlegen
    // =================================

    // Werte darstellen
    // ----------------

    if (ShowError1->Checked == false)
    {
       minVal =  1E+8;
       for (i=1; i<ResPlot->max_X; i++)
       {
           for (j=1; j<ResPlot->max_Y; j++)
           {
               if (ResPlot->Value[i][j]<minVal) minVal=ResPlot->Value[i][j];
           };
       };

       maxVal = -1E+8;
       for (i=1; i<ResPlot->max_X; i++)
       {
           for (j=1; j<ResPlot->max_Y; j++)
           {
               if (ResPlot->Value[i][j]>maxVal) maxVal=ResPlot->Value[i][j];
           };
       };

       if (!(ParetoAnalysis1->Checked))
       Memo2->Lines->Add(" ->    min/max:\t" + FloatToStrF(minVal,ffGeneral,6,6) + "\t\t" + FloatToStrF(maxVal,ffGeneral,6,6)  );

       Opti_Plane_Min->Text = FloatToStr(minVal);
       Opti_Plane_Max->Text = FloatToStr(maxVal);
    } else {
       minVal =  1E+8;
       for (i=1; i<ResPlot->max_X; i++)
       {
           for (j=1; j<ResPlot->max_Y; j++)
           {
               if (ResPlot->Error[i][j]<minVal) minVal=ResPlot->Error[i][j];
           };
       };

       maxVal = -1E+8;
       for (i=1; i<ResPlot->max_X; i++)
       {
           for (j=1; j<ResPlot->max_Y; j++)
           {
               if (ResPlot->Error[i][j]>maxVal) maxVal=ResPlot->Error[i][j];
           };
       };
       if (!(ParetoAnalysis1->Checked))
       Memo2->Lines->Add(" -> Er-min/max:\t" + FloatToStrF(minVal,ffGeneral,6,6) + "\t\t" + FloatToStrF(maxVal,ffGeneral,6,6)  );

       Opti_Plane_Min->Text = FloatToStr(minVal);
       Opti_Plane_Max->Text = FloatToStr(maxVal);
    };

}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::mlPalette(double color, double rgb[3], TObject *Sender)
{
    if (green1->Checked   )
     green(color, rgb);
    if (winter1->Checked  )
     winter(color, rgb);
    if (red1->Checked     )
     red(color, rgb);
    if (rainbow1->Checked )
     rainbow(color, rgb);
    if (copper1->Checked  )
     copper(color, rgb);
    if (spring1->Checked  )
     spring(color, rgb);
    if (gray1->Checked    )
     gray(color, rgb);
    if (autumn1->Checked  )
     autumn(color, rgb);
    if (summer1->Checked  )
     summer(color, rgb);
    if (pink1->Checked    )
     pink(color, rgb);
    if (cool1->Checked    )
     cool(color, rgb);
    if (blue1->Checked    )
     blue(color, rgb);
    if (hot1->Checked     )
     hot(color, rgb);
    if (bone1->Checked    )
     bone(color, rgb);
    if (jet1->Checked     )
     jet(color, rgb);
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::Toler_Value_SensiChange(TObject *Sender)
{
    Min_Value_Sensi->Text = FloatToStr( StrToFloat(Mean_Value_Sensi->Text) - StrToFloat(Toler_Value_Sensi->Text) ) ;
    Max_Value_Sensi->Text = FloatToStr( StrToFloat(Mean_Value_Sensi->Text) + StrToFloat(Toler_Value_Sensi->Text) ) ;
}
//---------------------------------------------------------------------------
void __fastcall TReasonsForm::InputEqualizer1Click(TObject *Sender)
{
    // Ein Parameter
    // -------------
    if (AnzahlParameterRadioGroup->ItemIndex==0)
    {
       InputEquilizerDlg = new TInputEquilizerDlg(DPara_, Optimization_Parameter->ItemIndex+1, Parameter_Y_Achse->ItemIndex+1, -1, this);
       InputEquilizerDlg->ShowModal();

       delete InputEquilizerDlg;
    };

    // Zwei Parameter
    // --------------
    if (AnzahlParameterRadioGroup->ItemIndex==1)
    {
       InputEquilizerDlg = new TInputEquilizerDlg(DPara_, Optimization_Parameter->ItemIndex+1, Parameter_Y_Achse->ItemIndex+1, Parameter_X_Achse->ItemIndex+1, this);
       InputEquilizerDlg->ShowModal();

       delete InputEquilizerDlg;
    };


       // Use Value from TrackBar
   // -----------------------
    if (PlotValuesCheckBox->Checked) {
      int nPara;
      for (nPara=1; nPara<DPara_->NumberofParameters; nPara++)
        {
           Memo2->Lines->Add("-> " + DPara_->Names[nPara] + "   " + FloatToStrF(DPara_->EquiValue[nPara],ffGeneral,6,6) );
        };
     };

    DoButtonClick(Sender);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::AnzahlParameterRadioGroupClick(
      TObject *Sender)
{
    DoButtonClick(Sender);
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::OutputYAxisRadioGroupClick(TObject *Sender)
{
  Optimization_Parameter->ItemIndex=0;
   while (Optimization_Parameter->Items->operator[](Optimization_Parameter->ItemIndex) !=  OutputYAxisRadioGroup->Items->operator[](OutputYAxisRadioGroup->ItemIndex) )
        Optimization_Parameter->ItemIndex++;
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::OutputXAxisRadioGroupClick(TObject *Sender)
{
  Parameter_Y_Achse->ItemIndex=0;
   while (Parameter_Y_Achse->Items->operator[](Parameter_Y_Achse->ItemIndex) !=  OutputXAxisRadioGroup->Items->operator[](OutputXAxisRadioGroup->ItemIndex) )
        Parameter_Y_Achse->ItemIndex++;
};
//---------------------------------------------------------------------------



void __fastcall TReasonsForm::ShowError1Click(TObject *Sender)
{
    if (ShowError1->Checked) {
       Chart2->LeftAxis->Title->Caption = "mean distance /-";
    } else {
       Chart2->LeftAxis->Title->Caption = DPara_->Names[Optimization_Parameter->ItemIndex+1];
    };

    DoButtonClick(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TReasonsForm::DoError(AnsiString msgString)
{
   MessageDlg(msgString.c_str(),mtError,TMsgDlgButtons()<<mbOK,0);
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ChangePositionofLegend1Click(TObject *Sender)
{
   if (ChangePositionofLegend1->Checked) {
       Legend->Visible = true;
    } else {
       Legend->Visible = false;
    };
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::PlotAdditionalInformationClick(
      TObject *Sender)
{
   if (PlotAdditionalInformation->Checked) {
       PlotValuesCheckBox->Visible = true;
       Memo2->Visible = true;
    } else {
       PlotValuesCheckBox->Visible = false;
       Memo2->Visible = false;
    };
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::GenerateDOEMonitor(TObject *Sender)
{

  int FrameWidth;
  int    _m_1, _m_2;
  double m_1, m_2;


  s_array.set_length(DPara_->NumberofParameters+1);
  lname_array.set_length(s_array.Length);
  lmin_array.set_length(s_array.Length);
  lmean_array.set_length(s_array.Length);
  lmax_array.set_length(s_array.Length);
  lvalue_array.set_length(s_array.Length);

  lchart_array.set_length(s_array.Length);
  lpointseries_array.set_length(s_array.Length);
  lpointrecalcseries_array.set_length(s_array.Length);

  llineseries_array.set_length(s_array.Length);
  llineseries_array_VarPlus.set_length(s_array.Length);
  llineseries_array_VarMinus.set_length(s_array.Length);

  lfocusseries_array.set_length(s_array.Length);
  lfocuslineseries_array_X.set_length(s_array.Length);
  lfocuslineseries_array_Y.set_length(s_array.Length);
  lcrossseries_array.set_length(s_array.Length);


  for (int i=1,di=0; i<s_array.Length; i++)
     {
        if ( DPara_->OutFlag[i]==false)
        {

        FrameWidth = di + 30;
        di+=160;


        // Generate Diagramms
        // ------------------
        lchart_array[i]=new TChart(this);
        lchart_array[i]->Top=30;
        lchart_array[i]->Height=440;
        lchart_array[i]->Width=160;
        lchart_array[i]->View3D=false;

        lchart_array[i]->Left=FrameWidth+5;
        lchart_array[i]->Parent=InputParaGroupBox;

        lchart_array[i]->BackColor=clWhite;
        lchart_array[i]->Color=clWhite;        
        lchart_array[i]->Legend->Visible=false;
        lchart_array[i]->Enabled=true;


        // Generate Points and Lines
        // -------------------------

        // Points
        lpointseries_array[i]=new TPointSeries(this);
        lpointseries_array[i]->Pointer->HorizSize=2;
        lpointseries_array[i]->Pointer->VertSize=2;
        lchart_array[i]->AddSeries(lpointseries_array[i]);

        // Points
        lpointrecalcseries_array[i]=new TPointSeries(this);
        lpointrecalcseries_array[i]->Pointer->HorizSize=2;
        lpointrecalcseries_array[i]->Pointer->VertSize=2;
        lpointrecalcseries_array[i]->Pointer->Style=psDiagCross;
        lchart_array[i]->AddSeries(lpointrecalcseries_array[i]);


        // Lines
        llineseries_array[i]=new TLineSeries(this);
        lchart_array[i]->AddSeries(llineseries_array[i]);
        llineseries_array[i]->LinePen->Width = 2;

        // Varianz
        llineseries_array_VarPlus[i]=new TLineSeries(this);
        lchart_array[i]->AddSeries(llineseries_array_VarPlus[i]);
        llineseries_array_VarPlus[i]->LinePen->Width = 1;

        llineseries_array_VarMinus[i]=new TLineSeries(this);
        lchart_array[i]->AddSeries(llineseries_array_VarMinus[i]);
        llineseries_array_VarMinus[i]->LinePen->Width = 1;


        // Focus
        lfocusseries_array[i]=new TPointSeries(this);
        lchart_array[i]->AddSeries(lfocusseries_array[i]);
        lfocusseries_array[i]->Pointer->HorizSize=4;
        lfocusseries_array[i]->Pointer->VertSize=4;
        lfocusseries_array[i]->LinePen->Style = psCircle;
        lfocusseries_array[i]->SeriesColor = clGreen;

        // Cross
        lcrossseries_array[i]=new TPointSeries(this);
        lchart_array[i]->AddSeries(lcrossseries_array[i]);


        // Focus-Lines
        lfocuslineseries_array_X[i]=new TLineSeries(this);
        lchart_array[i]->AddSeries(lfocuslineseries_array_X[i]);
        lfocuslineseries_array_X[i]->LinePen->Width = 1;
        lfocuslineseries_array_X[i]->LinePen->Style = psDash;

        lfocuslineseries_array_Y[i]=new TLineSeries(this);
        lchart_array[i]->AddSeries(lfocuslineseries_array_Y[i]);
        lfocuslineseries_array_Y[i]->LinePen->Width = 2;
        lfocuslineseries_array_Y[i]->LinePen->Style = psSolid;

        FrameWidth = FrameWidth + 30;


        // Generate Parameter-Name
        // -----------------------
        /*
        lname_array[i]=new TLabel(this);
        lname_array[i]->Top=14;
        lname_array[i]->Left=FrameWidth+40;
        lname_array[i]->Caption=DPara_->Names[i];
        lname_array[i]->Parent=InputParaGroupBox;
        */

        lchart_array[i]->BottomAxis->Title->Caption =DPara_->Names[i];
        //lname_array[i]->Enabled=true;


        // Generate Track Bars
        // -------------------
        s_array[i]=new TTrackBar(this);
        s_array[i]->LineSize=1;
        s_array[i]->Left=FrameWidth;
        s_array[i]->Top=510;
        s_array[i]->Width=120;
        s_array[i]->Height=40;
        s_array[i]->SelEnd=0;
        s_array[i]->SelStart=0;
        s_array[i]->Visible=true;
        s_array[i]->Enabled=true;
        s_array[i]->Orientation=trHorizontal;
    //  s_array[i]->TickMarks=tmBoth;
        s_array[i]->Frequency=40;
        s_array[i]->Parent=InputParaGroupBox;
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
        lvalue_array[i]=new TEdit(this);
        lvalue_array[i]->Top=480;
        lvalue_array[i]->Left=FrameWidth+20;
        lvalue_array[i]->Width=80;
        lvalue_array[i]->Font->Color=clBlue;
        lvalue_array[i]->Text=FloatToStrF(DPara_->EquiValue[i],ffGeneral,6,6);
        lvalue_array[i]->Parent=InputParaGroupBox;

        lvalue_array[i]->Enabled=true;

        int hoehe_label = 550;
 /*
        lmin_array[i]=new TLabel(this);
        lmin_array[i]->Top=hoehe_label;
        lmin_array[i]->Left=FrameWidth+00;
        lmin_array[i]->Caption=FloatToStrF(m_1,ffGeneral,3,3);
//        lmax_array[i]->Font->Size=8;
        lmin_array[i]->Parent=InputParaGroupBox;

        lmin_array[i]->Enabled=true;
  */

        lmean_array[i]=new TLabel(this);
        lmean_array[i]->Top=hoehe_label;
        lmean_array[i]->Left=FrameWidth+50;
        lmean_array[i]->Caption=FloatToStrF(DPara_->mean[i],ffGeneral,3,3);
//        lmax_array[i]->Font->Size=8;
        lmean_array[i]->Parent=InputParaGroupBox;

        lmean_array[i]->Enabled=true;

   /*
        lmax_array[i]=new TLabel(this);
        lmax_array[i]->Top=hoehe_label;
        lmax_array[i]->Left=FrameWidth+100;
        lmax_array[i]->Caption=FloatToStrF(m_2,ffGeneral,3,3);
  //      lmax_array[i]->Font->Size=8;
        lmax_array[i]->Parent=InputParaGroupBox;

        lmax_array[i]->Enabled=true;
   */
        };

      };

//  InputParaGroupBox->Width = FrameWidth+160;
  ReasonsForm->Width = FrameWidth + 325;
  LegendenChart->Visible = true;
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::Copy5Click(TObject *Sender)
{
   //  Dialog zum Kopieren

     int CopyPara;

     ExCopyDlg = new TExCopyDlg(DPara_, &CopyPara, this);
     ExCopyDlg->ShowModal();

     delete ExCopyDlg;

     if (CopyPara<0) return;

     lchart_array[CopyPara]->CopyToClipboardMetafile(true);
   // */

 /*

OleVariant Template = EmptyParam;
OleVariant NewTemplate = False;
OleVariant ItemIndex = 1;

try
{
try
{
PowerPointApplication1->Connect();
}
catch (Exception &exception)
{
MessageDlg("PowerPoint may not be installed", mtError, TMsgDlgButtons() << mbYes, 0);
Abort;
}

  PowerPointApplication1->Activate();

   PresentationsPtr Dummy;

   Dummy = PowerPointApplication1->get_Presentations();


Memo1->Lines->Add(PowerPointApplication1->ActivePresentation->Slides->Count);
//PowerPointApplication1->Visible = msoTrue;
//PowerPointApplication1->Caption = StringToOleStr("BorCon 2000");
//PowerPointApplication1->Presentations->Add(msoTrue);
//PowerPointPresentation1->ConnectTo(PowerPointApplication1->Presentations->Item(1));
//PowerPointPresentation1->Slides->Add(1, ppLayoutChartAndText);
//PowerPointSlide1->ConnectTo(PowerPointPresentation1->Slides->Item(1));

}
catch (Exception &exception)
{
Application->ShowException(&exception);
PowerPointApplication1->Disconnect();
}















 /*
   PowerPointApplication1->Activate();

   PresentationsPtr Dummy;

   Dummy = PowerPointApplication1->get_Presentations();


   PowerPointApplication1->  ->get_Dialogs(); // >get_Dialogs();


//   PowerPointPresentation1->Save();


//   Dummy >get_Count();

   

  // PowerPointApplication1->Dialogs->Count;


 //  PowerPointSlide1->get_SlideIndex();
 */

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::CorrelationWithInterpolationForExperiencePara(TObject *Sender)
{
   int    OptiPara1Index;
   int    IndexPara, do_Val, max_do_Val;
   double OptiPara1Value;

   double sum_mittlereEntfernung, mittlereEntfernung;
   int    Index_mittlereEntfernung;

   double _m_1, _m_2;
   double m_1, m_2;

   double ExPara;
   int    nPara;

   int iPara;
   double X_Sensi_Value, Y_Sensi_Value;


   // Clear Lines
   // -----------
   for ( iPara=1; iPara<s_array.Length; iPara++)
   {
       if ( DPara_->OutFlag[iPara]==false)
       {
          llineseries_array[iPara]->Clear();
          llineseries_array_VarPlus[iPara]->Clear();
          llineseries_array_VarMinus[iPara]->Clear();
          lfocusseries_array[iPara]->Clear();
          lfocuslineseries_array_X[iPara]->Clear();
          lfocuslineseries_array_Y[iPara]->Clear();
          lcrossseries_array[iPara]->Clear();
          lpointrecalcseries_array[iPara]->Clear();
       };
   };


   // Use Value from TrackBar
   // -----------------------
   for (iPara=1; iPara<s_array.Length; iPara++)
   {
    if ( DPara_->OutFlag[iPara]==false)
      {
     //   _m_1=250, _m_2=750;

     //   m_1=DPara_->mean[iPara]-0.5*(DPara_->max[iPara]-DPara_->min[iPara]);
     //   m_2=DPara_->mean[iPara]+0.5*(DPara_->max[iPara]-DPara_->min[iPara]);

     //   DPara_->EquiValue[iPara] = m_2-(_m_2-(double)s_array[iPara]->Position)/(_m_2-_m_1)*(m_2-m_1);

     //   lvalue_array[iPara]->Text=FloatToStrF(DPara_->EquiValue[iPara],ffGeneral,6,6);

        DPara_->EquiValue[iPara] = StrToFloat(lvalue_array[iPara]->Text);

      };
   };
   SensiPara_->NumberofValues = 1;
   SensiPara_->NumberofParameters = DPara_->NumberofParameters;


   OptiPara1Index = index_output_para[ExperimenceParaGroupBox->ItemIndex];
   ExPLabel->Caption = DPara_->Names[OptiPara1Index] + " = ";
   LegendenChart->LeftAxis->Title->Caption = DPara_->Names[OptiPara1Index];


   // FocusPunkt berechnen
   // --------------------
     for (nPara=1; nPara<s_array.Length; nPara++)
     {
        SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara];
     };

     OptiPara1Value = Abstandsmethode( OptiPara1Index, DPara_, SensiPara_, 0, NormPara_, MeanPara_,
                                       ExAccuracyScrollBar->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex,
                                       &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);

       // Supporting-Points extra ausgeben
       if (PlotSuppPointsCheckBox1->Checked)
       {
          for (int nVal=0; nVal<Stuetzpunkte_->NumberofValues; nVal++)
          {
             Memo1->Lines->Add(" -> Supporting point Nr.: " + IntToStr(nVal+1) + " is Case: " + IntToStr(Stuetzpunkte_->DNummer[nVal]) );
          };
       };

     ExAccuracySeries->AddXY( ExAccuracyScrollBar->Position, mittlereEntfernung);
     ExPValue->Caption = FloatToStrF(OptiPara1Value,ffGeneral,6,6);

   if (ShowFocus1->Checked)
   {
     for ( nPara=1; nPara<s_array.Length; nPara++)
     {
       if ( DPara_->OutFlag[nPara]==false)
       {
          lfocusseries_array[nPara]->AddXY(DPara_->EquiValue[nPara], OptiPara1Value, "",clBlue);

          lfocuslineseries_array_X[nPara]->AddXY(DPara_->EquiValue[nPara], DPara_->min[OptiPara1Index], "",clBlue);
          lfocuslineseries_array_X[nPara]->AddXY(DPara_->EquiValue[nPara], DPara_->max[OptiPara1Index], "",clBlue);

          lfocuslineseries_array_Y[nPara]->AddXY(DPara_->min[nPara], OptiPara1Value, "",clBlue);
          lfocuslineseries_array_Y[nPara]->AddXY(DPara_->max[nPara], OptiPara1Value, "",clBlue);
       };
     };
     ExPLabel->Visible = true;
     ExPValue->Visible = true;
   } else {
     ExPLabel->Visible = false;
     ExPValue->Visible = false;
   };


   // Bestehende Punkte plotten
   // =========================
   if (ShowValues1->Checked) {
     for ( iPara=1; iPara<s_array.Length; iPara++)
     {
        if ( DPara_->OutFlag[iPara]==false)
        {
          lpointseries_array[iPara]->Clear();
          for (do_Val = 0; do_Val<DPara_->NumberofValues; do_Val++)
          {
            if (Fire->Checked && do_Val!=LeafOneOutIndex)  lpointseries_array[iPara]->AddXY(DPara_->Value[iPara][do_Val], DPara_->Value[OptiPara1Index][do_Val], "",clRed);
            if (Ice->Checked && do_Val!=LeafOneOutIndex)   lpointseries_array[iPara]->AddXY(DPara_->Value[iPara][do_Val], DPara_->Value[OptiPara1Index][do_Val], "",clBlue);
            if (Grass->Checked && do_Val!=LeafOneOutIndex) lpointseries_array[iPara]->AddXY(DPara_->Value[iPara][do_Val], DPara_->Value[OptiPara1Index][do_Val], "",clGreen);
          };
        };
     };
   };


   // Punkte nachberechnen & Sigma plotten
   // ====================================
   int    last_input_Para, n_index;
   double sigma, sum_sigma, Anzahl_OutputPara = 0;
   if (recalc_sigma__)                                  // initialisieren bei der ersten Rechnung
   {
     for ( iPara=1; iPara<s_array.Length; iPara++)
       if ( DPara_->OutFlag[iPara]==true) Anzahl_OutputPara++;
     OptimisationProgressBar->Position = 0;
     OptimisationProgressBar->Max      = DPara_->NumberofValues*Anzahl_OutputPara;
     CopyDimParameterWithoutValues( RecalcValiPara_, DPara_);

     // Suche nach dem letzten Input-Parameter fuer den die Sigmas geaendert werden
     for ( iPara=1; iPara<s_array.Length; iPara++)
     {
       if ( DPara_->OutFlag[iPara]==false)
       {
          last_input_Para = iPara;
       };
     };

     // Sigma fuer jeden Outputparameter berechnen
     for ( iPara=1; iPara<s_array.Length; iPara++)
     {
       if ( DPara_->OutFlag[iPara]==true)
       {
         n_index   = 0;
         sum_sigma = 0.0;
         for (do_Val = 0; do_Val<DPara_->NumberofValues; do_Val++)
         {
              // Sensi-Parameter reseten
              for (nPara=1; nPara<s_array.Length; nPara++)
              {
                 SensiPara_->Value[nPara][0] = DPara_->Value[nPara][do_Val];
              };
              OptiPara1Value = Abstandsmethode( iPara, DPara_, SensiPara_, 0, NormPara_, MeanPara_,
                                                ExAccuracyScrollBar->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex,
                                                &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);

              sum_sigma = sum_sigma + ((OptiPara1Value-DPara_->Value[iPara][do_Val])*(OptiPara1Value-DPara_->Value[iPara][do_Val]));
              n_index++;

              // Werte speichern
              RecalcValiPara_->Value[iPara][do_Val] = OptiPara1Value;           // das Ergebnis wird hier auf den Eingangswert gespeichert <- Platzgruende

              OptimisationProgressBar->Position++;
         };
         sigma = sqrt(sum_sigma / n_index);
         DPara_->sigma[iPara] = sigma;
       };
     };
   recalc_sigma__ = false;                                                      // sigma muss nicht jedes mal neu Berechnet werden
   OptimisationProgressBar->Position = 0;
   };


   // Nachberechnete Punkte plotten
   // =============================
   if (ShowRecalcData1->Checked) {
     for ( iPara=1; iPara<s_array.Length; iPara++)
     {
        if ( DPara_->OutFlag[iPara]==false)
        {
          lpointrecalcseries_array[iPara]->Clear();
          for (do_Val = 0; do_Val<DPara_->NumberofValues; do_Val++)
          {
            if (Fire->Checked && do_Val!=LeafOneOutIndex)  lpointrecalcseries_array[iPara]->AddXY(DPara_->Value[iPara][do_Val], RecalcValiPara_->Value[OptiPara1Index][do_Val], "",clRed);
            if (Ice->Checked && do_Val!=LeafOneOutIndex)   lpointrecalcseries_array[iPara]->AddXY(DPara_->Value[iPara][do_Val], RecalcValiPara_->Value[OptiPara1Index][do_Val], "",clBlue);
            if (Grass->Checked && do_Val!=LeafOneOutIndex) lpointrecalcseries_array[iPara]->AddXY(DPara_->Value[iPara][do_Val], RecalcValiPara_->Value[OptiPara1Index][do_Val], "",clGreen);
          };
        };
     };
   };


   // Linien berechnen
   // ----------------
   int iPunkteDerLinie;
   sum_mittlereEntfernung   = 0.0;
   Index_mittlereEntfernung = 0;
   bool plotAcc = false;

   for (iPara=1; iPara<s_array.Length; iPara++)
     {
       plotAcc = true;
       if ( DPara_->OutFlag[iPara]==false)
       {
         for (iPunkteDerLinie=20; iPunkteDerLinie<=80; iPunkteDerLinie = iPunkteDerLinie + (120/solution_resolution__)) {

              for (nPara=1; nPara<s_array.Length; nPara++)
              {
                 if (nPara!=iPara) {
                    SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara];
                 } else {

                     _m_1=250, _m_2=750;

                     m_1=DPara_->mean[iPara]-0.5*(DPara_->max[iPara]-DPara_->min[iPara]);
                     m_2=DPara_->mean[iPara]+0.5*(DPara_->max[iPara]-DPara_->min[iPara]);

                     X_Sensi_Value = m_2-(_m_2-(double)iPunkteDerLinie*10)/(_m_2-_m_1)*(m_2-m_1);

                     SensiPara_->Value[nPara][0] = X_Sensi_Value;
                 };
              };
              OptiPara1Value = Abstandsmethode( OptiPara1Index, DPara_, SensiPara_, 0, NormPara_, MeanPara_,
                                                ExAccuracyScrollBar->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex,
                                                &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
              sum_mittlereEntfernung += mittlereEntfernung;
              Index_mittlereEntfernung++;

              llineseries_array[iPara]->AddXY(X_Sensi_Value, OptiPara1Value, "",clGreen);

              llineseries_array_VarPlus[iPara]->AddXY(X_Sensi_Value,  OptiPara1Value+DPara_->sigma[OptiPara1Index], "",clRed);
              llineseries_array_VarMinus[iPara]->AddXY(X_Sensi_Value, OptiPara1Value-DPara_->sigma[OptiPara1Index], "",clRed);
         };
       };  // OutFlag
   };  // iPara

   if (plotAcc) {
     mittlereEntfernung /= (double)Index_mittlereEntfernung;
     Memo1->Lines->Add(" -> Correlation calculation finished ... number of supporting-points: " + IntToStr(ExAccuracyScrollBar->Position) + " ... mean distance: " + FloatToStrF(mittlereEntfernung,ffGeneral,6,6) );
     AccuracySeries2->AddXY( ExAccuracyScrollBar->Position, mittlereEntfernung);
   };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ExReplotClick(TObject *Sender)
{
  // Bestehende Punkte einfuegen
  // ===========================
  int OptiPara1Index = index_output_para[ExperimenceParaGroupBox->ItemIndex];
  int IndexPara, do_Val;

  for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
  {
      if ( DPara_->OutFlag[IndexPara]==false)
      {
         lpointseries_array[IndexPara]->Clear();
         for (do_Val = 0; do_Val<DPara_->NumberofValues; do_Val++)
         {
            if (Fire->Checked && do_Val!=LeafOneOutIndex)  lpointseries_array[IndexPara]->AddXY(DPara_->Value[IndexPara][do_Val], DPara_->Value[OptiPara1Index][do_Val], "",clRed);
            if (Ice->Checked && do_Val!=LeafOneOutIndex)   lpointseries_array[IndexPara]->AddXY(DPara_->Value[IndexPara][do_Val], DPara_->Value[OptiPara1Index][do_Val], "",clBlue);
            if (Grass->Checked && do_Val!=LeafOneOutIndex) lpointseries_array[IndexPara]->AddXY(DPara_->Value[IndexPara][do_Val], DPara_->Value[OptiPara1Index][do_Val], "",clGreen);
         };
      };
  };
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ClearAllClick(TObject *Sender)
{
  // Bestehende Punkte loeschen
  // ===========================
  int IndexPara, do_Val;

  for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
  {
      if ( DPara_->OutFlag[IndexPara]==false)
      lpointseries_array[IndexPara]->Clear();
  };

  // AccuracyChart loeschen
  // ======================
  ExAccuracySeries->Clear();

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ExperienceParaGroupBoxClick(TObject *Sender)
{
   ClearAllClick(Sender);

   CorrelationWithInterpolationForExperiencePara(Sender);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::InitExArrayPointerClick(TObject *Sender)
{
  int i;

  for (i=1; i<s_array.Length; i++)
     {
        if ( DPara_->OutFlag[i]==false)
        {
        // Aktion ausfuehren
        // -----------------
        s_array[i]->OnChange      = ChangeTrackBarPosition;
        lvalue_array[i]->OnChange = ChangeLValueField;
        };
     };
};

//---------------------------------------------------------------------------


void __fastcall TReasonsForm::DeleteExArrayPointerClick(TObject *Sender)
{
  int i;

  for (i=1; i<s_array.Length; i++)
     {
        if ( DPara_->OutFlag[i]==false)
        {
        // Aktion ausfuehren
        // -----------------
        s_array[i]->OnChange      = NULL;
        lvalue_array[i]->OnChange = NULL;
        };
     };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LeaveOneOutSingleClick(TObject *Sender)
{
   int nPara;
   int OptiPara1Index;

   double _m_1, _m_2;
   double m_1, m_2;

   bool SaveShowFocus1 = ShowFocus1->Checked;
   ShowFocus1->Checked = true;


   OptiPara1Index = index_output_para[ExperimenceParaGroupBox->ItemIndex];
   _m_1=250, _m_2=750;

   // Dialog anzeigen
   // ---------------
   LoODlg = new TLoODlg(&LeafOneOutIndex, this);
   LoODlg->ShowModal();

   delete LoODlg;

   if (LeafOneOutIndex>DPara_->NumberofValues-1)
   LeafOneOutIndex = -1;
   // ---------------

   if (LeafOneOutIndex>=0)
   {
       LoOLabel->Caption = DPara_->Names[OptiPara1Index] + "(" + IntToStr(LeafOneOutIndex+1) + ") =";
       LoOValue->Caption = FloatToStrF( DPara_->Value[OptiPara1Index][LeafOneOutIndex] ,ffGeneral,6,6);

       LoOLabel->Visible = true;
       LoOValue->Visible = true;
       ExPLabel->Visible = true;
       ExPValue->Visible = true;

       ExAccuracyScrollBar->Max = min(DPara_->NumberofValues-1, ExAccuracyScrollBar->Max);
       ScrollBar12->Max = min(DPara_->NumberofValues-1, ScrollBar12->Max);
       ScrollBar15->Max = min(DPara_->NumberofValues-1, ScrollBar15->Max);

       for (nPara=1; nPara<s_array.Length; nPara++)
       {
           if ( DPara_->OutFlag[nPara]==false)
           {
              m_1=DPara_->mean[nPara]-0.5*(DPara_->max[nPara]-DPara_->min[nPara]);
              m_2=DPara_->mean[nPara]+0.5*(DPara_->max[nPara]-DPara_->min[nPara]);

              s_array[nPara]->Position=_m_2-int((m_2-DPara_->Value[nPara][LeafOneOutIndex])/(m_2-m_1)*double(_m_2-_m_1)+0.5);
           };
       };

       ExperienceParaGroupBoxClick(this);
   } else {

       ExAccuracyScrollBar->Max = min(DPara_->NumberofValues, ExAccuracyScrollBar->Max);
       ScrollBar12->Max = min(DPara_->NumberofValues, ScrollBar12->Max);
       ScrollBar15->Max = min(DPara_->NumberofValues, ScrollBar15->Max);

       LoOLabel->Visible = false;
       LoOValue->Visible = false;
     //  ExPLabel->Visible = false;
     //  ExPValue->Visible = false;
   };

   if (LeafOneOutIndex>=0)
     Memo1->Lines->Add(" > Sigma:\t" + FloatToStrF(sigma_Gabriel__,ffFixed,6,6) + "\tError :\t" + FloatToStrF( (StrToFloat(ExPValue->Caption) - StrToFloat(LoOValue->Caption)) / StrToFloat(LoOValue->Caption) ,ffFixed,6,6) );

   // Zuruecksetzen
   // -------------
   ShowFocus1->Checked = SaveShowFocus1;
};
//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LeaveOneOutAllClick(TObject *Sender)
{
   int nPara;
   int OptiPara1Index;

   double _m_1, _m_2;
   double m_1, m_2;

   bool SaveShowFocus1 = ShowFocus1->Checked;
   ShowFocus1->Checked = true;

   // Oberflaeche verstecken
   // ----------------------
   InputParaGroupBox->Visible = false;
   ExperimenceResultsGroupBox->Visible = false;
   ExperimenceParaGroupBox->Visible = false;
   GroupBox22->Visible = false;


   OptiPara1Index = index_output_para[ExperimenceParaGroupBox->ItemIndex];
   _m_1=250, _m_2=750;

   OptimisationProgressBar->Position = 0;
   OptimisationProgressBar->Max      = DPara_->NumberofValues;
   for (LeafOneOutIndex=0; LeafOneOutIndex<DPara_->NumberofValues; LeafOneOutIndex++)
   {
      LoOLabel->Caption = DPara_->Names[OptiPara1Index] + "(" + IntToStr(LeafOneOutIndex+1) + ") =";
      LoOValue->Caption = FloatToStrF( DPara_->Value[OptiPara1Index][LeafOneOutIndex] ,ffGeneral,6,6);

      ExAccuracyScrollBar->Max = min(DPara_->NumberofValues-1, ExAccuracyScrollBar->Max);
      ScrollBar12->Max = min(DPara_->NumberofValues-1, ScrollBar12->Max);
      ScrollBar15->Max = min(DPara_->NumberofValues-1, ScrollBar15->Max);

      for (nPara=1; nPara<s_array.Length; nPara++)
      {
          if ( DPara_->OutFlag[nPara]==false)
          {
             m_1=DPara_->mean[nPara]-0.5*(DPara_->max[nPara]-DPara_->min[nPara]);
             m_2=DPara_->mean[nPara]+0.5*(DPara_->max[nPara]-DPara_->min[nPara]);

             s_array[nPara]->Position=_m_2-int((m_2-DPara_->Value[nPara][LeafOneOutIndex])/(m_2-m_1)*double(_m_2-_m_1)+0.5);
          };
      };

      ExperienceParaGroupBoxClick(this);
      LoOValiPara_->Value[OptiPara1Index][LeafOneOutIndex] = StrToFloat(ExPValue->Caption);
      OptimisationProgressBar->Position++;
   };
   OptimisationProgressBar->Position = 0;


   // Dialog anzeigen
   // ---------------
   LoOAllDlg = new TLoOAllDlg( OptiPara1Index, DPara_, LoOValiPara_, this);
   LoOAllDlg->ShowModal();

   delete LoOAllDlg;
   // ---------------

   // Zuruecksetzen
   // -------------
   ExAccuracyScrollBar->Max++;
   ScrollBar12->Max++;
   ScrollBar15->Max++;

   ShowFocus1->Checked = SaveShowFocus1;


   // Oberflaeche wieder darstellen
   // -----------------------------
   InputParaGroupBox->Visible = true;
   ExperimenceResultsGroupBox->Visible = true;
   ExperimenceParaGroupBox->Visible = true;
   GroupBox22->Visible = true;

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LoadRates1Click(TObject *Sender)
{

    // Raten Namensbasis definieren
    // ----------------------------
    OpenDialog1->Title = "Define Rates Base-Name";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Data files All files (*.res)|*.res";
    OpenDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = "";    // ExtractFilePath(FileName);
    OpenDialog1->Execute();

    RatesBaseName = OpenDialog1->FileName;

    RatesBaseName.SetLength((RatesBaseName.Pos(".res")-5));

    FromEdit1->Text   = "1";
    NumberEdit1->Text = "10";
    StepEdit1->Text   = "1";

    RateEdit1->Text   = "1";
    iEdit1->Text      = "100";
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LoadRates2Click(TObject *Sender)
{
    int i, FromRate, ToRate, nRate, AnzahlRaten, IntRate, StepRate;

    FromRate    = StrToInt( FromEdit1->Text);
    AnzahlRaten = StrToInt( NumberEdit1->Text);
    StepRate    = StrToInt( StepEdit1->Text  );
    ToRate      = FromRate + StepRate*AnzahlRaten;

    // Fehler abfragen
    if (ToRate-StepRate>DPara_->NumberofValues)
    {
       DoError("WARNING: Number of Steps to high.");

    // Array reinigen
    // ClearRatesClick(this);

       return;
    };

    // Array reinigen
    // ClearRatesClick(this);


    // Array dimensionieren
    DimRatesClick(AnzahlRaten, this);

    // Raten laden und plotten
    Memo1->Lines->Add(" > Loading rates ...");
    for (nRate=0,i=0; nRate<(ToRate)-FromRate; nRate+=StepRate,i++ )
    {
        IntRate = FromRate + nRate;
        RateEinlesen(IntRate, RatesBaseName, lDPara_array[i], this);
        RatePlotten(i, IntRate, AnzahlRaten, lDPara_array[i], this);
    };

    Memo1->Lines->Add(" > ... rates loadad.");
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::RatePlotten(int nRate, int IntRate, int AnzahlRaten, TDimPara *IntRatePara, TObject *Sender)
{
    RatePlotten(nRate, IntRate, AnzahlRaten, IntRatePara, nRate, AnzahlRaten, Sender);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::RatePlotten(int nRate, int IntRate, int AnzahlRaten, TDimPara *IntRatePara, int nRateColor, int AnzahlRateColor, TObject *Sender)
{
    int i;
    AnsiString Ext;

    TColor RColor;
    double color_vec[3];
    double color_skalar;

    // Linienfarbe berechnen
    // ---------------------
    RColor = 0x00FF0000;
    color_skalar = (double)nRateColor/(double)AnzahlRateColor;
    mlPalette( color_skalar, color_vec, Sender );
    ColorBerechnen((int)(color_vec[2]*(double)255),(int)(color_vec[1]*(double)255),(int)(color_vec[0]*(double)255),&RColor);

    // Rate Plotten
    // ------------
    lRatenseries_array[nRate]->SeriesColor = RColor;
    for (i=1; i<lDPara_array[nRate]->NumberofValues; i++)
    {
        lRatenseries_array[nRate]->AddXY(lDPara_array[nRate]->Value[0][i],lDPara_array[nRate]->Value[1][i], " ", RColor);
    };

    // Beschriftung
    // ------------
    Ext = "";
    Ext.cat_sprintf("%04.f",(double)(IntRate));
    lRatenseries_array[nRate]->Title = Ext;
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ColorBerechnen(int Blau, int Gruen, int Rot, TColor *RColor)
{
    int iBlau, iGruen, iRot;  // 256 x 256 x 256

    *RColor = 0x00000000;

    for (iBlau=1; iBlau<Blau; iBlau++)
    {
	  //*RColor += 0x00010000;
	};
	for (iGruen=1; iGruen<Gruen; iGruen++)
	{
	  //*RColor += 0x00000100;
	};
	for (iRot=1; iRot<Rot; iRot++)
	{
      //*RColor += 0x00000001;
    };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::Copy6Click(TObject *Sender)
{
    RatesChart->CopyToClipboardMetafile(true);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::Copy7Click(TObject *Sender)
{
   if (PageControl2->TabIndex==0)
    ValidateChart1->CopyToClipboardMetafile(true);

   if (PageControl2->TabIndex==1)
    ValidateChart2->CopyToClipboardMetafile(true);

   if (PageControl2->TabIndex==2)
    ValidateChart3->CopyToClipboardMetafile(true);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ClearRatesClick(TObject *Sender)
{
    int nRate;
    Neue_Anzahl_Raten = 0;
    RatesChart->SeriesList->Clear();

    for (nRate=0; nRate<lRatenseries_array.Length; nRate++ )
    {
        delete lRatenseries_array[nRate];
        delete lDPara_array[nRate];
    };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::RateEinlesen(int IntRate, AnsiString RatesBaseName, TDimPara *IntRatePara, TObject *Sender)
{
    int  i, j, max_tab, max_dim, length, sepPos;
    char line[666];

    max_dim = 2; // Res-file
    max_tab = length_001, i = 0;

    AnsiString string__[666];
    AnsiString string, akt_string;
    AnsiString Ext, IntRateName;


    // Filename erstellen
    // ------------------
    Ext = "";
    Ext.cat_sprintf("%04.f",(double)(IntRate));
    IntRateName = (RatesBaseName + Ext + ".res" );

    ifstream InFile;
    InFile.open(IntRateName.c_str());


    // Header weg
    // ----------
    for (i=0; i<5; i++)
    InFile.getline(line,sizeof(line));


    // Daten einlesen
    // --------------
    while (InFile && (i < max_tab))
    {
      InFile.getline(line,sizeof(line));
      length  = strlen(line);

      if (length != 0)
         {
         string.sprintf("%s",line);
         string  = TrimLeft(string);
         sepPos  = max(string.Pos(" "),string.Pos("\t"));

         for (j=0;j<max_dim;j++)
            {
             string__[j] = convertToDecSep(string.SubString(1,sepPos-1));
             string  = TrimLeft(string.SubString(sepPos+1,length));
             sepPos  = max(string.Pos(" "),string.Pos("\t"));
            };
         string__[max_dim-1] = convertToDecSep(string);

         for (j=0;j<max_dim;j++)                                                // j=0 = DNummer
             {
               if (!TryStrToFloat(string__[j],IntRatePara->Value[j][i]) ) IntRatePara->Value[j][i] = -1;
             };


         i++;
         };
       IntRatePara->NumberofValues = i;
       IntRatePara->NumberofParameters = max_dim-1;
    };

    InFile.close();
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::DimRatesClick(int AnzahlRaten, TObject *Sender)
{
    int nRate;

    RatesChart->SeriesList->Clear();

    lRatenseries_array.set_length(AnzahlRaten);
    lDPara_array.set_length(AnzahlRaten);

    for (nRate=0; nRate<AnzahlRaten; nRate++ )
    {
        lRatenseries_array[nRate]=new TLineSeries(this);
        RatesChart->AddSeries(lRatenseries_array[nRate]);
        lRatenseries_array[nRate]->LinePen->Width = 1;

        lDPara_array[nRate] = new TDimPara;
    };
}
//---------------------------------------------------------------------------

void __fastcall TReasonsForm::PlotEquaRateClick(TObject *Sender)
{

    int nRate, AnzahlRaten, IntRate;
    int    Index_mittlereEntfernung;
    double sum_mittlereEntfernung, mittlereEntfernung, OptiPara1Value;


    // Add Rate
    // --------
    if (HoldCheckBox->Checked==false) RatesChart->SeriesList->Clear();
    Neue_Anzahl_Raten++;
    nRate = Neue_Anzahl_Raten-1;

    lRatenseries_array.set_length(Neue_Anzahl_Raten);
    lRatenseries_array[nRate]=new TLineSeries(this);
    RatesChart->AddSeries(lRatenseries_array[nRate]);
    lRatenseries_array[nRate]->LinePen->Width = 1;

    lDPara_array[nRate] = new TDimPara;

    SensiPara_->NumberofValues = 1;
    SensiPara_->NumberofParameters = DPara_->NumberofParameters;

    for (int nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
        SensiPara_->Value[nPara][0] = DPara_->EquiValue[nPara];

    OptiPara1Value = Abstandsmethode( DPara_->NumberofParameters, DPara_, SensiPara_, 0, NormPara_, MeanPara_,
                                      ExAccuracyScrollBar->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex,
                                      &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
    sum_mittlereEntfernung += mittlereEntfernung;
    Index_mittlereEntfernung++;

    IntRate = min_index_abstandsv;


    RateEinlesen(IntRate, RatesBaseName, lDPara_array[nRate], this);


    RatePlotten(nRate, IntRate, AnzahlRaten, lDPara_array[nRate], StrToInt(iColorEdit->Text), StrToInt(AnzahlColorEdit->Text), this);


    Memo1->Lines->Add(" > ... rates loadad.");

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::UseEquaClick(TObject *Sender)
{
   PlotEquaRateClick(this);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::SolverSettings1Click(TObject *Sender)
{
   SolverSettingsDlg = new TSolverSettingsDlg( &Kern_Funktion__, &sigma_Gabriel__, &solution_resolution__, this);
   SolverSettingsDlg->ShowModal();

   delete SolverSettingsDlg;

   ExperienceParaGroupBoxClick(Sender);

   if (LeafOneOutIndex>=0)
     Memo1->Lines->Add(" > Sigma:\t" + FloatToStrF(sigma_Gabriel__,ffFixed,6,6) + "\tError :\t" + FloatToStrF( (StrToFloat(ExPValue->Caption) - StrToFloat(LoOValue->Caption)) / StrToFloat(LoOValue->Caption) ,ffFixed,6,6) );

   // Damit wird erzwungen, dass nach Aenderung der Solver-Settings die Werte neu berechnet werden
   recalc_sigma__ = true;

   if (PageControl1->TabIndex==6)
     ValidateReplotClick(this);

   if (PageControl1->TabIndex==3)
     ExperienceParaGroupBoxClick(this);

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ShowValues1Click(TObject *Sender)
{
   ExperienceParaGroupBoxClick(Sender);
}

//---------------------------------------------------------------------------

int __fastcall TReasonsForm::ReadParaDataClick(TDimPara *IntPara_, AnsiString Intfilename_, TObject *Sender)
{
    int  i, j, max_tab, max_dim, length, sepPos;
    char line[666];
    max_tab = length_001, i = 0;
    AnsiString string__[666];
    AnsiString string, akt_string;
    ifstream   InFile;

    InFile.open(Intfilename_.c_str());

    LoadingDataGroupBox->Visible = true;
    LoadingDataProgressBar->Visible = true;


    // Header einlesen
    // ---------------
    InFile.getline(line,sizeof(line));
    length  = strlen(line);
    if (length != 0)
       {
         string.sprintf("%s",line);
         string  = TrimLeft(string);
         sepPos  = max(string.Pos(" "),string.Pos("\t"));

         max_dim = 0;
         for (j=0;j<dim;j++)
            {
             IntPara_->Names[j] = TrimLeft(string.SubString(1,sepPos-1));
             string  = TrimLeft(string.SubString(sepPos+1,length));
             sepPos  = max(string.Pos(" "),string.Pos("\t"));
              if (j==0)
              {
                 max_dim++;
              } else {
                 if (IntPara_->Names[j]!=IntPara_->Names[j-1]) max_dim++;
              };
            };
         IntPara_->Names[max_dim-1] = string;
       };

    // InOutFlag einlesen
    // ------------------
    for (j=0;j<max_dim;j++)
       {
          IntPara_->OutFlag[j] = false;
       };
    IntPara_->OutFlag[max_dim-1] = false;

    IntPara_->SimpleLife = false;
    ParetoAnalysis1->Checked = false;
    if (filename.Pos(".rea")>0 || filename.Pos(".rsn")>0)
    {
    if (filename.Pos(".rea")>0) IntPara_->SimpleLife = true;
    if (filename.Pos(".rea")>0) ParetoAnalysis1->Checked = true;

    InFile.getline(line,sizeof(line));
    length = strlen(line);
    if (length != 0)
       {
         string.sprintf("%s",line);
         string  = TrimLeft(string);
         sepPos  = max(string.Pos(" "),string.Pos("\t"));

         for (j=0;j<max_dim;j++)
            {
               akt_string = TrimLeft(string.SubString(1,sepPos-1));
               if (akt_string.Pos("I")>0) IntPara_->OutFlag[j] = false;
               if (akt_string.Pos("O")>0) IntPara_->OutFlag[j] = true;

               if (akt_string.Pos("i")>0) IntPara_->OutFlag[j] = false;
               if (akt_string.Pos("o")>0) IntPara_->OutFlag[j] = true;

               string  = TrimLeft(string.SubString(sepPos+1,length));
               sepPos  = max(string.Pos(" "),string.Pos("\t"));
            };
            if (string.Pos("I")>0) IntPara_->OutFlag[max_dim-1] = false;
            if (string.Pos("O")>0) IntPara_->OutFlag[max_dim-1] = true;

            if (string.Pos("i")>0) IntPara_->OutFlag[max_dim-1] = false;
            if (string.Pos("o")>0) IntPara_->OutFlag[max_dim-1] = true;
       };
    };


    // Daten einlesen
    // --------------
    i = 0;
    LoadingDataProgressBar->Position = 0;
    LoadingDataProgressBar->Max = max_tab;
    int iProgress = 0;

    while (InFile && (i < max_tab))
    {
      InFile.getline(line,sizeof(line));
      length  = strlen(line);
      LoadingDataProgressBar->Position = i;

  /*    if (i%100 == 0) {
         iProgress++;
         LoadingDataProgressBar->Position = iProgress;
      }
    */  if (length != 0)
         {
         string.sprintf("%s",line);
         string  = TrimLeft(string);
         sepPos  = max(string.Pos(" "),string.Pos("\t"));

         for (j=0;j<max_dim;j++)
            {
             string__[j] = convertToDecSep(string.SubString(1,sepPos-1));
             string  = TrimLeft(string.SubString(sepPos+1,length));
             sepPos  = max(string.Pos(" "),string.Pos("\t"));
            };
         string__[max_dim-1] = convertToDecSep(string);

         if (!TryStrToInt(string__[0],IntPara_->DNummer[i]) ) {  // Nummer von DueSLE-Rechnung
              IntPara_->DNummer[i] = -1;  };

         for (j=1;j<max_dim;j++)                               // j=0 = DNummer
             {
               if (!TryStrToFloat(string__[j],IntPara_->Value[j][i]) ) IntPara_->Value[j][i] = -1;
             };
         i++;
         };
    }
    IntPara_->NumberofValues = i;
    IntPara_->NumberofParameters = max_dim-1;

    InFile.close();

   LoadingDataGroupBox->Visible = false;
   LoadingDataProgressBar->Visible = false;

    return max_dim;
}

//---------------------------------------------------------------------------

int __fastcall TReasonsForm::GenerateParaDataClick(TDimPara *IntPara_, AnsiString Intfilename_, TObject *Sender)
{
    int  i, j, max_tab, max_dim, length, sepPos;
    char line[666];
    max_tab = length_001, i = 0;
    AnsiString string__[666];
    AnsiString string, akt_string;
    ifstream   InFile;

    randomize();


    // Header generieren
    // -----------------
    max_dim = 7;

    IntPara_->Names[0] = "DuesenNr";

    IntPara_->Names[1] = "X";
    IntPara_->Names[2] = "Y";
    IntPara_->Names[3] = "Z";
    IntPara_->Names[5] = "Val1";
    IntPara_->Names[6] = "Val2";


    IntPara_->NumberofParameters = 6;
    IntPara_->NumberofValues = 300;

    for (i=1;i<IntPara_->NumberofParameters;i++)
     {
      for (j=1;j<IntPara_->NumberofValues;j++)
        {
          IntPara_->DNummer[j]  = 1.;
          IntPara_->Value[i][j] = (double)rand();
        };
      };

    // InOutFlag generieren
    // ------------------
    for (j=0;j<max_dim;j++)
    {
       IntPara_->OutFlag[j] = true;
       IntPara_->DataThereFlag[j] = true;
    };

    IntPara_->SimpleLife = false;
    ParetoAnalysis1->Checked = false;


    return IntPara_->NumberofParameters;
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LoadTestDataClick(TObject *Sender)
{
    int i, j;

    // Name festlegen
    // --------------
    OpenDialog1->Title = "Load Test Parameters";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Data files All files (*.rsn)|*.rsn";
    OpenDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = "";    // ExtractFilePath(FileName);
    OpenDialog1->Execute();

    filename = OpenDialog1->FileName;

    // Abfangen wenn keine Parameter eingelesen wurden
    // -----------------------------------------------
    if (filename=="") return;

    this->Caption = this->Caption + "  " + filename ;

    // Parameter einlesen
    // ------------------
    ReadParaDataClick(TestPara_, filename, this);

    // Statistik initialisieren
    // ------------------------
    resetStatistics(TestPara_);


    // Setzen der RadioGroup-Boxen fuer Experimence-Parameters
    // -------------------------------------------------------
    int index=0;
    for (j=1; j<=TestPara_->NumberofParameters; j++)
    {
        if (TestPara_->OutFlag[j])
        {
            ValiParaGroupBox->Items->Add(TestPara_->Names[j]);
            //index_output_para[index] = j;
            index++;
        };
    };
    ValiParaGroupBox->ItemIndex = 0;

    NumberOfTrainingData->Text = IntToStr(DPara_->NumberofValues);

    ValidateReplot->Enabled = true;
    LearnProgressButton->Enabled = true;
    KeepReferenceButton->Enabled = true;
};

//---------------------------------------------------------------------------

//void __fastcall TReasonsForm::Copy7Click(TObject *Sender)
//{

//}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ValidateReplotClick(TObject *Sender)
{
   int    nPara, iPara;

   int    OptiPara1Index;
   int    IndexPara, do_Val, max_do_Val;
   double OptiPara1Value;

   double sum_mittlereEntfernung, mittlereEntfernung;
   int    Index_mittlereEntfernung;
   double TINY = 1.E-8;

   // Clear Lines
   // -----------
   ValiSeries1->Clear();
   ValiSeries2->Clear();
   DiffSeries1->Clear();


   OptiPara1Index = index_output_para[ValiParaGroupBox->ItemIndex];
  // OptiPara1Index = ValiParaGroupBox->ItemIndex+1;
   ValidateChart1->LeftAxis->Title->Caption = DPara_->Names[OptiPara1Index];
   ValidateChart1->BottomAxis->Title->Caption = "TestData";
   ValidateChart2->LeftAxis->Title->Caption = "TestData - Sim.Data";
   ValidateChart2->BottomAxis->Title->Caption = "TestData";
   ValidateChart3->BottomAxis->Title->Caption = "number of TrainingData";

   
   // Sensi Parameter festlegen
   // -------------------------
   SensiPara_->NumberofValues = 1;
   SensiPara_->NumberofParameters = DPara_->NumberofParameters;


   // Anzahl der Datenmenge fuer Training reduzieren
   // ----------------------------------------------
   int SaveNumberofValues = DPara_->NumberofValues;
   if ( StrToInt(NumberOfTrainingData->Text) <= DPara_->NumberofValues)
   {
      DPara_->NumberofValues = StrToInt(NumberOfTrainingData->Text);
   } else {
      DoError("WARNING: Number of training-data is to high.");
      return;
   };


   // Berechnung der Testparameter
   // ----------------------------
   int    diff_anzahl_all = 0;
   double diff_value, diff_summe_all = 0.0, diff_summe_zaehler = 0.0, summe_value_all = 0.0;
   double mean_value = 0.0;
   for ( iPara=0; iPara<TestPara_->NumberofValues; iPara++)
   {
       mean_value += TestPara_->Value[OptiPara1Index][iPara];
   };
   mean_value = TestPara_->NumberofValues;

   for ( iPara=0; iPara<TestPara_->NumberofValues; iPara++)
   {

       for (nPara=1; nPara<s_array.Length; nPara++)
       {
          SensiPara_->Value[nPara][0] = TestPara_->Value[nPara][iPara];
       };

       OptiPara1Value = Abstandsmethode( OptiPara1Index, DPara_, SensiPara_, 0, NormPara_, MeanPara_,
                                         ValiAccuracyScrollBar->Position, &mittlereEntfernung, LeafOneOutIndex, LeafOneOutIndex,
                                         &min_index_abstandsv, Kern_Funktion__, sigma_Gabriel__, Stuetzpunkte_);
       ValiAccuracySeries->AddXY( ValiAccuracyScrollBar->Position, mittlereEntfernung);

       ValiSeries1->AddXY(iPara, TestPara_->Value[OptiPara1Index][iPara], "",clBlue);
       ValiSeries2->AddXY(iPara, OptiPara1Value, "",clRed);
       summe_value_all += TestPara_->Value[OptiPara1Index][iPara];
       diff_anzahl_all++;

       // Differenz ausrechnen
       diff_value = fabs(TestPara_->Value[OptiPara1Index][iPara]-OptiPara1Value);
       DiffSeries1->AddXY(iPara, diff_value, "",clGreen);




       // Fehler berechnen
       // ----------------
       if (ErrorType->ItemIndex==0)  // RMSE=(sum((y-pred).*(y-pred))/length(y))^0.5;
       {
          diff_summe_all = (TestPara_->Value[OptiPara1Index][iPara]-OptiPara1Value)*(TestPara_->Value[OptiPara1Index][iPara]-OptiPara1Value);
       };
       if (ErrorType->ItemIndex==1)  // R2=1-(sum((y-pred).*(y-pred)))/(sum((y-mean(y)).*(y-mean(y))));
       {
          diff_summe_all =  (TestPara_->Value[OptiPara1Index][iPara]-OptiPara1Value)*(TestPara_->Value[OptiPara1Index][iPara]-OptiPara1Value);
          diff_summe_zaehler = (TestPara_->Value[OptiPara1Index][iPara]-mean_value)*(TestPara_->Value[OptiPara1Index][iPara]-mean_value);
       };
       if (ErrorType->ItemIndex==2)  // standard
       {
          diff_summe_all += diff_value;
       };


   };

   // Fehler berechnen
   // ----------------
   if (ErrorType->ItemIndex==0) //#### Aenderungen von Holger Ulmer
   {
      diff_summe_all = sqrt( diff_summe_all / diff_anzahl_all );
      ValidateChart3->LeftAxis->Title->Caption = "RMSE";
   };
   if (ErrorType->ItemIndex==1)
   {
      diff_summe_all = 1. - diff_summe_all / diff_summe_zaehler;
      ValidateChart3->LeftAxis->Title->Caption = "R2";
   };
   if (ErrorType->ItemIndex==2)
   {
      diff_summe_all = diff_summe_all / diff_anzahl_all;
      ValidateChart3->LeftAxis->Title->Caption = "sum(TestData - Sim.Data) / number of TestData";
   };

//   y=Daten
//   pred=Modellvorhersage



   // Lernkurve zeichnen
   // ------------------
   LearnSeries1->AddXY(DPara_->NumberofValues, diff_summe_all, "",clBlue);
   if (KeepReferenceButton->Flat==true)
      ReferenceLearnSeries1->AddXY(DPara_->NumberofValues, diff_summe_all, "",clBlue);


   // Anzahl der Datenmenge fuer Training zuruecksetzen
   // -------------------------------------------------
   DPara_->NumberofValues = SaveNumberofValues;

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ClearAll7Click(TObject *Sender)
{
  // AccuracyChart loeschen
  // ======================
  ValiAccuracySeries->Clear();

  // Lernkurve loeschen
  // ==================
  LearnSeries1->Clear();
  ReferenceLearnSeries1->Clear();
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ScaleAxesClick(TObject *Sender)
{
   int    lastIndex, IndexPara;
   double min_diagr, max_diagr;


   for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
   {
       if ( DPara_->OutFlag[IndexPara]==false)
       {
          lastIndex = IndexPara;
       };
   };


   // Y-Achse reseten
   // ---------------
   if (lchart_array[lastIndex]->LeftAxis->AutomaticMaximum==false)
   {

   for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
   {
       if ( DPara_->OutFlag[IndexPara]==false)
       {
          lchart_array[IndexPara]->LeftAxis->AutomaticMaximum = true;
          lchart_array[IndexPara]->LeftAxis->AutomaticMinimum = true;
       };
   };


   // Y-Achse gleich skalieren
   // ------------------------
   } else {

   min_diagr = +1.E+8;
   max_diagr = -1.E+8;

   for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
   {
       if ( DPara_->OutFlag[IndexPara]==false)
       {
          max_diagr = max(max_diagr, lchart_array[IndexPara]->LeftAxis->Maximum);
          min_diagr = min(min_diagr, lchart_array[IndexPara]->LeftAxis->Minimum);

//          lchart_array[IndexPara]->LeftAxis  >AxisValuesFormat = "#,##0.######";
       };
   };

   for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
   {
       if ( DPara_->OutFlag[IndexPara]==false)
       {
          lchart_array[IndexPara]->LeftAxis->AutomaticMaximum = false;
          lchart_array[IndexPara]->LeftAxis->AutomaticMinimum = false;

          lchart_array[IndexPara]->LeftAxis->LabelsFont->Size = 10;
          lchart_array[IndexPara]->BottomAxis->LabelsFont->Size = 10;


          if (ShowGridCheckBox1->Checked==false) {
             lchart_array[IndexPara]->LeftAxis->Grid->Visible = false;
             lchart_array[IndexPara]->BottomAxis->Grid->Visible = false;
          } else {
             lchart_array[IndexPara]->LeftAxis->Grid->Visible = true;
             lchart_array[IndexPara]->BottomAxis->Grid->Visible = true;
          };
       };
   };

   for ( IndexPara=1; IndexPara<s_array.Length; IndexPara++)
   {
       if ( DPara_->OutFlag[IndexPara]==false)
       {
          lchart_array[IndexPara]->LeftAxis->Maximum = max_diagr;
          lchart_array[IndexPara]->LeftAxis->Minimum = min_diagr;
       };
   };


   };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LoadGeometrries1Click(TObject *Sender)
{

    // Geometry Namensbasis definieren
    // -------------------------------
    OpenDialog1->Title = "Define Geometry Base-Name";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Data files All files (*.jpg)|*.jpg";
    OpenDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = "";    // ExtractFilePath(FileName);
    OpenDialog1->Execute();

    GeometryBaseName = OpenDialog1->FileName;

    // Abfangen wenn keine Parameter eingelesen wurden
    // -----------------------------------------------
    if (GeometryBaseName=="") return;


    // ... ansonsten Namen setzen
    // --------------------------
    GeometryBaseName.SetLength((GeometryBaseName.Pos(".jpg")-5));
    AnthillChart1->Cursor = crCross;
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::AnthillSeries1Click(TChartSeries *Sender,
      int ValueIndex, TMouseButton Button, TShiftState Shift, int X, int Y)
{
   int IndexNummer;
   TLegendTextStyle DummyTextStyle;


   IndexNummer = DPara_->DNummer[ StrToInt(AnthillSeries1->LegendString(ValueIndex, DummyTextStyle)) ];

   ViewGeometryDlg = new TViewGeometryDlg(&GeometryBaseName, &IndexNummer,
                                          &AnzahlPicks, Liste_,
                                          &PickFormHeight, &PickFormWidth, this);
   ViewGeometryDlg->ShowModal();
//   Memo1->Lines->Add( " ... " + IntToStr(PickFormHeight) + "    " + IntToStr(PickFormWidth) );

   delete ViewGeometryDlg;
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::LearnProgressButtonClick(TObject *Sender)
{
   int iLearn, MaxAnzahl, StepSize;
   MaxAnzahl = DPara_->NumberofValues;

   LearnSeries1->Clear();
   ValidationProgressBar1->Max = MaxAnzahl;

   StepSize = 10;
   for (iLearn=StepSize; iLearn<=MaxAnzahl; iLearn = iLearn + StepSize)
   {
      NumberOfTrainingData->Text = IntToStr(iLearn);
      ValidateReplotClick(Sender);

      ValidationProgressBar1->Position = iLearn;
   };
   ValidationProgressBar1->Position = 0;
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::KeepReferenceButton1Click(TObject *Sender)
{
  int i;

//       DiffSeries1->AddXY(iPara, diff_value, "",clGreen);


  // Lernkurve kopieren
  // ==================
//  for (i=0; i<LearnSeries1->ValuesLists;
//     LearnSeries1->AddXY(DPara_->NumberofValues, diff_summe_all, "",clBlue);

//KeepReferenceButton->Flat==false
//  ReferenceLearnSeries1->Co

//  LearnSeries1->Clear();

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::KeepReferenceButtonClick(TObject *Sender)
{
   if (KeepReferenceButton->Flat==false)
   {
     KeepReferenceButton->Flat = true;
   } else {
     KeepReferenceButton->Flat = false;
   };
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ChangeTrackBarPosition(TObject *Sender)
{
   int    iPara, _m_1, _m_2;
   double m_1, m_2;


   // Aktivitaet loeschen
   // -------------------
   DeleteExArrayPointerClick(Sender);

   // lvalue_array aendern
   // --------------------
   _m_1=250, _m_2=750;
   for (iPara=1; iPara<s_array.Length; iPara++)
   {
    if ( DPara_->OutFlag[iPara]==false)
      {
        m_1=DPara_->mean[iPara]-0.5*(DPara_->max[iPara]-DPara_->min[iPara]);
        m_2=DPara_->mean[iPara]+0.5*(DPara_->max[iPara]-DPara_->min[iPara]);

        lvalue_array[iPara]->Text = FloatToStrF( m_2-(_m_2-(double)s_array[iPara]->Position)/(_m_2-_m_1)*(m_2-m_1) ,ffGeneral,8,8);
      };
   };

   // Rechnung durchfuehren
   // ---------------------
   ExperienceParaGroupBoxClick(Sender);

   // Aktivitaet wiederherstellen
   // ---------------------------
   InitExArrayPointerClick(Sender);
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ChangeLValueField(TObject *Sender)
{
   int    iPara, _m_1, _m_2;
   double m_1, m_2;
   bool leereFeld = false;

   // leeres Feld abfangen
   // --------------------
   for (int nPara=1; nPara<s_array.Length; nPara++)
   {
      if ( DPara_->OutFlag[nPara]==false)
          if (lvalue_array[nPara]->Text=="")
          leereFeld = true;
   };


   if (leereFeld==false)
   {
   // Aktivitaet loeschen
   // -------------------
   DeleteExArrayPointerClick(Sender);

   // TrackBar aendern
   // ----------------
   _m_1=250, _m_2=750;
   for (int nPara=1; nPara<s_array.Length; nPara++)
   {
      if ( DPara_->OutFlag[nPara]==false)
      {
          m_1=DPara_->mean[nPara]-0.5*(DPara_->max[nPara]-DPara_->min[nPara]);
          m_2=DPara_->mean[nPara]+0.5*(DPara_->max[nPara]-DPara_->min[nPara]);

          s_array[nPara]->Position=_m_2-int((m_2-StrToFloat(lvalue_array[nPara]->Text))/(m_2-m_1)*double(_m_2-_m_1)+0.5);
      };
   };

   // Rechnung durchfuehren
   // ---------------------
   ExperienceParaGroupBoxClick(Sender);

   // Aktivitaet wiederherstellen
   // ---------------------------
   InitExArrayPointerClick(Sender);
   };
};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::CheckNumberOfSupportingPointsClick( TObject *Sender)
{
   int nPara;
   int OptiPara1Index;

   int    abw_index;
   double abw_value, abs_error;

   double _m_1, _m_2;
   double m_1, m_2;

   bool SaveShowFocus1 = ShowFocus1->Checked;
   ShowFocus1->Checked = true;

   OptiPara1Index = index_output_para[ExperimenceParaGroupBox->ItemIndex];
   _m_1=250, _m_2=750;

   OptimisationProgressBar->Position = 0;
   OptimisationProgressBar->Max      = DPara_->NumberofValues;
   int IndexSupportingPoints;


   double ExAccuracyScrollBar_Max_save = ExAccuracyScrollBar->Max;
//   double ScrollBar12_Max_save         = ScrollBar12->Max;
//   double ScrollBar15_Max_save         = ScrollBar15->Max;


//   ExAccuracyScrollBar->Max = min(DPara_->NumberofValues-1, ExAccuracyScrollBar->Max);
//   ScrollBar12->Max = min(DPara_->NumberofValues-1, ScrollBar12->Max);
//   ScrollBar15->Max = min(DPara_->NumberofValues-1, ScrollBar15->Max);


   // Oberflaeche verbergen
   // ---------------------
   InputParaGroupBox->Visible = false;
   ExperimenceResultsGroupBox->Visible = false;
   ExperimenceParaGroupBox->Visible = false;
   GroupBox22->Visible = false;


   for (IndexSupportingPoints=0; IndexSupportingPoints<DPara_->NumberofValues; IndexSupportingPoints++)
   {

    // Hier wird die Anzahl der SupportingPoint fuer die entsprechende Rechnung festgelegt
    ExAccuracyScrollBar->Position = IndexSupportingPoints;

    for (LeafOneOutIndex=0; LeafOneOutIndex<DPara_->NumberofValues; LeafOneOutIndex++)
    {
      LoOLabel->Caption = DPara_->Names[OptiPara1Index] + "(" + IntToStr(LeafOneOutIndex+1) + ") =";
      LoOValue->Caption = FloatToStrF( DPara_->Value[OptiPara1Index][LeafOneOutIndex] ,ffGeneral,6,6);

      for (nPara=1; nPara<s_array.Length; nPara++)
      {
          if ( DPara_->OutFlag[nPara]==false)
          {
             m_1=DPara_->mean[nPara]-0.5*(DPara_->max[nPara]-DPara_->min[nPara]);
             m_2=DPara_->mean[nPara]+0.5*(DPara_->max[nPara]-DPara_->min[nPara]);

             s_array[nPara]->Position=_m_2-int((m_2-DPara_->Value[nPara][LeafOneOutIndex])/(m_2-m_1)*double(_m_2-_m_1)+0.5);
          };
      };

      ExperienceParaGroupBoxClick(this);
      LoOValiPara_->Value[OptiPara1Index][LeafOneOutIndex] = StrToFloat(ExPValue->Caption);
    };
    OptimisationProgressBar->Position++;

    abw_index = 0;
    abw_value = 0;
    for (LeafOneOutIndex=0; LeafOneOutIndex<DPara_->NumberofValues; LeafOneOutIndex++)
    {
       abw_value += fabs(DPara_->Value[OptiPara1Index][LeafOneOutIndex]-LoOValiPara_->Value[OptiPara1Index][LeafOneOutIndex]);
       abw_index++;
    };

    abs_error = -1;
    if (abw_index>0)
    abs_error = abw_value/(double)abw_index;

    CsPValiPara_->Value[OptiPara1Index][IndexSupportingPoints] = abs_error;
   };
   OptimisationProgressBar->Position = 0;

   CsPValiPara_->Names[OptiPara1Index] = DPara_->Names[OptiPara1Index];
   CsPValiPara_->NumberofValues        = DPara_->NumberofValues;

   // Dialog anzeigen
   // ---------------
   CheckNSupPDlg = new TCheckNSupPDlg( OptiPara1Index, CsPValiPara_, this);
   CheckNSupPDlg->ShowModal();

   delete CheckNSupPDlg;
   // ---------------

   // Zuruecksetzen
   // -------------
   ExAccuracyScrollBar->Max = ExAccuracyScrollBar_Max_save;
//   ScrollBar12->Max++;
//   ScrollBar15->Max++;

   ShowFocus1->Checked = SaveShowFocus1;


   // Oberflaeche wieder darstellen
   // -----------------------------
   InputParaGroupBox->Visible = true;
   ExperimenceResultsGroupBox->Visible = true;
   ExperimenceParaGroupBox->Visible = true;
   GroupBox22->Visible = true;

};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::HelpContext1Click(TObject *Sender)
{
    Application->HelpCommand(HELP_FINDER,0);
}

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ShowReferenceCurve1ParaClick(TObject *Sender)
{
   // Dialog anzeigen
   // ---------------
   ShowReferenceCurveDlg = new TShowReferenceCurveDlg(&ShowReferenceCurve,
                                                      &ShowCurveFrom,
                                                      &ShowCurveTo, this);

   ShowReferenceCurveDlg->ShowModal();

   delete ShowReferenceCurveDlg;

   DoButtonClick(this);

}
//---------------------------------------------------------------------------


void __fastcall TReasonsForm::SaveResults1Click(TObject *Sender)
{
    int  j;


    if (ShowReferenceCurve)
    {

       // Parameterfile einlesen
       // ----------------------
       SaveDialog1->Title = "Save Results";
       SaveDialog1->Options << ofFileMustExist;
       SaveDialog1->Filter = "Data files All files (*.dat)|*.dat";
       SaveDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
       SaveDialog1->InitialDir = "";    // ExtractFilePath(FileName);
       SaveDialog1->Execute();

       AnsiString savefilename = SaveDialog1->FileName;

       // Abfangen wenn keine Parameter eingelesen wurden
       // -----------------------------------------------
       if (savefilename=="")
       {
          Memo1->Lines->Add(" -> Data not saved." );
          return;
       };


     // for (do_Y=ShowCurveFrom; do_Y<=ShowCurveTo; do_Y++) {


     //     Series17->ValuesLists->V > >sa  >AddXY(DPara_->Value[OptiPara1Index][do_Y],DPara_->Value[Index_rechteSeite][do_Y],"",clGreen);
     //  };



       Memo1->Lines->Add(" -> Reference curve is saved." );
    } else {



       Memo1->Lines->Add(" -> No Data to save." );
    };


};

//---------------------------------------------------------------------------

void __fastcall TReasonsForm::ClearReference1Para1Click(TObject *Sender)
{
   Series19->Clear();
}
//---------------------------------------------------------------------------

void __fastcall TReasonsForm::GenerateGrid1Click(TObject *Sender)
{
    int  j;

    /*
    // Parameterfile einlesen
    // ----------------------
    OpenDialog1->Title = "Load Parameters";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Data files All files (*.rsn)|*.rsn";
    OpenDialog1->FilterIndex = 1;    // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = "";    // ExtractFilePath(FileName);
    OpenDialog1->Execute();
    */
    filename = "generatedGridData";

    // Abfangen wenn keine Parameter eingelesen wurden
    // -----------------------------------------------
    if (filename=="") return;


    // Initialisieren wenn Parameter eingelesen werden koennen
    // -------------------------------------------------------
    this->Caption = this->Caption + "  " + filename ;

    LoadTestData->Enabled = true;

    
    // Parameter einlesen
    // ------------------
    GenerateParaDataClick(DPara_, filename, this);

    // Statistik initialisieren
    // ------------------------
    resetStatistics(DPara_);

    // Setzen der RadioGroup-Boxen fuer Distribution
    // ---------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++) {
        RadioGroup1->Items->Add(DPara_->Names[j]);
        RadioGroup2->Items->Add(DPara_->Names[j]);  };
    RadioGroup1->ItemIndex = 0;
    RadioGroup2->ItemIndex = 0;

    // Setzen der RadioGroup-Boxen fuer Sensitivity
    // --------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++) {
        RadioGroupSensitivityParameters->Items->Add(DPara_->Names[j]);
        RadioGroupOutputParameters->Items->Add(DPara_->Names[j]);  };
    RadioGroupSensitivityParameters->ItemIndex = 0;
    RadioGroupOutputParameters->ItemIndex = 0;

    // Setzen der RadioGroup-Boxen fuer Anthill Plot
    // ---------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++) {
        RadioGroup5->Items->Add(DPara_->Names[j]);
        RadioGroup6->Items->Add(DPara_->Names[j]);  };
    RadioGroup5->ItemIndex = 0;
    RadioGroup6->ItemIndex = 0;


    // Setzen der RadioGroup-Boxen fuer Optimization
    // ---------------------------------------------
    for (j=1; j<=DPara_->NumberofParameters; j++)
      {
           Optimization_Parameter->Items->Add(DPara_->Names[j]);
           Parameter_Y_Achse->Items->Add(DPara_->Names[j]);
           Parameter_X_Achse->Items->Add(DPara_->Names[j]);

           if (DPara_->OutFlag[j]) OutputYAxisRadioGroup->Items->Add(DPara_->Names[j]);
           if (DPara_->OutFlag[j]) OutputXAxisRadioGroup->Items->Add(DPara_->Names[j]);

      };
    Optimization_Parameter->ItemIndex = DPara_->NumberofParameters-2;
    Parameter_Y_Achse->ItemIndex = DPara_->NumberofParameters-4;
    Parameter_X_Achse->ItemIndex = 1;

    OutputYAxisRadioGroup->ItemIndex = 2;
    OutputXAxisRadioGroup->ItemIndex = 0;


    // Setzen der RadioGroup-Boxen fuer Experimence-Parameters
    // -------------------------------------------------------
    int index=0;
    for (j=1; j<=DPara_->NumberofParameters; j++)
    {
        if (DPara_->OutFlag[j])
        {
            ExperimenceParaGroupBox->Items->Add(DPara_->Names[j]);
            index_output_para[index] = j;
            index++;
        };
    };
    ExperimenceParaGroupBox->ItemIndex = 0;


    // Flags setzen
    // ============

    // Optimisation
    // ------------
    LoadData1->Enabled = false;
    AnzahlParameterRadioGroup->Enabled = true;
    InputEqualizer1->Enabled = true;
    DoButton->Enabled = true;
    Button2->Enabled  = true;
    Button3->Enabled  = true;
    Copy4->Enabled    = true;

    // Sensitivtity
    // ------------
    ReplotSensitivity->Enabled = true;
    ScrollBar15->Enabled       = true;
    ScrollBar15->Visible       = true;

    // Pareto Analysis
    // ---------------
    if (ParetoAnalysis1->Checked) {
      AnzahlParameterRadioGroup->ItemIndex = 0;
      Memo2->Visible = false;
      Parameter_X_Achse->Visible = false;
      Parameter_Y_Achse->Caption = "Parameter (X-Axis):";
      Optimization_Parameter->Caption = "Parameter (Y-Axis):";
      GroupBox19->Visible = false;
      Legend->Visible = false;
      Zoom->Visible = false;
      GroupBox18->Visible = false;
      GroupBox17->Visible = false;
      Button2->Visible = false;
      ScrollBar11->Visible = false;

      AnzahlParameterRadioGroup->Visible = false;

      OutputYAxisRadioGroup->Visible = true;
      OutputXAxisRadioGroup->Visible = true;
      Optimization_Parameter->Visible = false;
      Parameter_Y_Achse->Visible = false;

      ParetoAnalysis1->Enabled = false;
    };

    WhichFile1Click(this);

    DoButtonClick(this);


    // DOE-Ex-Darstellung initialisieren
    // ---------------------------------
    GenerateDOEMonitor(this);
    ExperienceParaGroupBoxClick(this);   // erstmal zum initialisieren
    recalc_sigma__  = true;
    ExperienceParaGroupBoxClick(this);   // jetzt richtig
    InitExArrayPointerClick(this);
    ExAccuracyScrollBar->Max = min(DPara_->NumberofValues, ExAccuracyScrollBar->Max);
    ScrollBar12->Max = min(DPara_->NumberofValues, ScrollBar12->Max);
    ScrollBar15->Max = min(DPara_->NumberofValues, ScrollBar15->Max);

}
//---------------------------------------------------------------------------




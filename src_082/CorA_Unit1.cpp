//---------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "CorA_Unit1.h"
//--------------------------------------------------------------------- 
#pragma resource "*.dfm"
TCorrelationAnalysisDlg *CorrelationAnalysisDlg;
//---------------------------------------------------------------------
__fastcall TCorrelationAnalysisDlg::TCorrelationAnalysisDlg(TDimPara* DInPara_, int GrenzParameter_, double Grenze_, TComponent* AOwner)
	: TForm(AOwner)
{
    DPara_    = new TDimPara;
    NormPara_ = new TDimPara;
    HistRes_  = new THistoResult;


    GrenzParameter = GrenzParameter_;
    Grenze         = Grenze_;


    DPara_    = DInPara_;

    FromParaEdit->Text = 11;
    ToParaEdit->Text   = 13;

    Memo1->Clear();
}
//---------------------------------------------------------------------
void __fastcall TCorrelationAnalysisDlg::StartAnalysisButtonClick(TObject *Sender)
{
    Memo1->Lines->Add(" -> Correlation analysis of Data: ");

    Series1->Clear();
    Series2->Clear();
    Series3->Clear();
    Series4->Clear();
    Series5->Clear();
    Series6->Clear();
     /*
    Series11->Clear();
    Series12->Clear();
    Series13->Clear();
    Series14->Clear();
    Series15->Clear();
    Series16->Clear();
     */
    int i, j, iParameter;
    int FromPara = StrToInt(FromParaEdit->Text);
    int ToPara   = StrToInt(ToParaEdit->Text  );

    double mean1, mean2, deviation, min_val, max_val;

//    int FromPara1 = FromPara;

     i = 0;
     getStatistics(DPara_, FromPara, &mean1, &deviation, &min_val, &max_val);
     for (iParameter=FromPara; iParameter<=ToPara; iParameter++) {
         if (FromPara!=iParameter) {
            i++;
            getStatistics(DPara_, iParameter, &mean2, &deviation, &min_val, &max_val);
            normParameter(NormPara_, iParameter, DPara_, FromPara, &mean1, iParameter, &mean2);
            Memo1->Lines->Add(" -> Norm: " + DPara_->Names[FromPara] + " x " + DPara_->Names[iParameter] );
         };
    };



    double delta = 0.01;
    double lowerBound = -0.1;
    double upperBound = -lowerBound;

    int AnzahlSchubladen = ( upperBound - lowerBound ) / delta;

    for (i=1; i<=AnzahlSchubladen; i++) {
        upperBound = lowerBound + delta;
        HistRes_->x_value[i] = 0.5*(lowerBound + upperBound);

        HistRes_->frequency[i] = 0;
        for (j=0; j<DPara_->NumberofValues; j++) {
            if (NormPara_->Value[ToPara][j]> lowerBound &&
                NormPara_->Value[ToPara][j]<=upperBound    ) {
                   //if (DPara_->Value[GrenzParameter][j] < Grenze || Grenze == -1)
                   HistRes_->frequency[i] += 1;
               };
             };
        lowerBound = upperBound;
    };

    HistRes_->NumberofValues = AnzahlSchubladen;

    for (i=1;i<HistRes_->NumberofValues;i++) {
        Series1->AddXY(HistRes_->x_value[i],HistRes_->frequency[i]); };

}
//---------------------------------------------------------------------------
extern void normParameter(TDimPara *NormPara_, int NormIndex, TDimPara *DPara_, int iParameter1, double *mean1, int iParameter2, double *mean2)
{
    int i;
    double numMem = DPara_->NumberofValues;
    double x_para_1, x_para_2;

    NormPara_->NumberofValues = numMem;

    // Norm the Parameter
    // ------------------
    if (*mean1!=0 && *mean2!=0) {
      for (i=1; i<numMem; i++) {
          x_para_1 = DPara_->Value[iParameter1][i] / *mean1 - 1.;
          x_para_2 = DPara_->Value[iParameter2][i] / *mean2 - 1.;

          NormPara_->Value[NormIndex][i] = x_para_1 * x_para_2;   };
    };
}

//---------------------------------------------------------------------------

extern void resetStatistics(TDimPara *DPara_)
{
    int   iPara, numPara = DPara_->NumberofParameters;
    double mean, deviation, min_val, max_val;


    // Reset and Save the statistics
    // -----------------------------
    for (iPara=1; iPara<=numPara; iPara++)
        {
           getStatistics(DPara_, iPara, &mean, &deviation, &min_val, &max_val);

           DPara_->mean      [iPara] = mean     ;
           DPara_->EquiValue [iPara] = mean     ;  // Hier erstmaal auf mean setzen, weitere Manipulation im InputEquilizer
           DPara_->deviation [iPara] = deviation;
           DPara_->min       [iPara] = min_val  ;
           DPara_->max       [iPara] = max_val  ;
        }
};

//---------------------------------------------------------------------------

extern void getStatistics(TDimPara *DPara_, int iParameter, double *mean, double *deviation, double *min_val, double *max_val)
{
    int i;
    double x_val, numMem, mean_val, s_val;

    mean_val = s_val = 0.0;
    numMem   = DPara_->NumberofValues;

    *min_val = +1E+8;
    *max_val = -1E+8;

    // Calculate mean value, standard deviation, min_val, max_val
    // ----------------------------------------------------------
    for (i=0; i<numMem; i++)
        {
        x_val = DPara_->Value[iParameter][i];

        mean_val += x_val;
        s_val    += x_val*x_val;

        if (x_val<*min_val) *min_val = x_val;
        if (x_val>*max_val) *max_val = x_val;
        }

    *mean      = mean_val/numMem;
    *deviation = sqrt((numMem*s_val - mean_val*mean_val)/(numMem*(numMem-1)));
}
//---------------------------------------------------------------------------
extern void ColumnMinusValue(TDimPara *DParaIn_, int iInParameter, TDimPara *DParaOut_, int iOutParameter, double Value)
{
    int i;
    double numMem;

    numMem = DParaIn_->NumberofValues;

    // Subtract value
    // --------------
    for (i=0; i<numMem; i++)
        {
           DParaOut_->Value[iOutParameter][i] = DParaIn_->Value[iInParameter][i] - Value;
        }

    DParaOut_->Names[iOutParameter] = DParaIn_->Names[iInParameter];

    DParaOut_->NumberofParameters++;
}
//---------------------------------------------------------------------------
extern void MatrixAddOnes(TDimPara *DPara_)
{
    int i;
    double numMem;

    numMem = DPara_->NumberofValues;
    DPara_->NumberofParameters++;

    // Add Column with Ones
    // --------------------
    for (i=0; i<numMem; i++)
        {
        DPara_->Value[DPara_->NumberofParameters][i] = 1.;
        }

    DPara_->Names[DPara_->NumberofParameters] = "Ones";
}
//---------------------------------------------------------------------------
void __fastcall TCorrelationAnalysisDlg::OKBtnClick(TObject *Sender)
{
    // delete DPara_;

     delete HistRes_;
     delete NormPara_;
}
//---------------------------------------------------------------------------
extern void ExtractMatrix(TDimPara *DPara_, double a[], int *lda, int *n)
{
    int laufzeile, laufn, laufindex;

    *lda = DPara_->NumberofParameters;
    *n   = DPara_->NumberofValues;

    // Hier werden die Werte in die Matrix a geschrieben
    for (laufzeile=0;laufzeile<*lda;laufzeile++)
    {
        for (laufn=0; laufn<*n; laufn++)
            {
                 laufindex = laufzeile*(*n) +laufn;
                 a[laufindex] = DPara_->Value[laufzeile+1][laufn];
            };
    };

};
//---------------------------------------------------------------------------
extern void ExtractVector(TDimPara *DPara_, double b[], int *n, int iPara)
{
    int laufn;

    *n = DPara_->NumberofValues;

    // Hier werden die Werte in den Vector b geschrieben
    for (laufn=0; laufn<*n; laufn++)
        {
             b[laufn] = DPara_->Value[iPara][laufn];
        };
};
//---------------------------------------------------------------------------
extern void LoeseGleichungssystem(double a[], double b[], double x[], int lda, int n)
{

    // Loesen des Gleichungssystems mit linpack
    // ----------------------------------------
    dmula ( a, lda, n, b , a_hilf__ , x );

    dgefa ( a_hilf__, lda, lda, ipvt__ );

    dgesl ( a_hilf__, lda, lda, ipvt__, x, 0 );
};
//---------------------------------------------------------------------------
extern void KorrelationsAnalyse1(TDimPara *DPara_, int Index_rechteSeite, TDimPara *MeanPara_, TDimPara *SensiPara_, double steigung[], double *axenabschnitt, double *rquadrat, double EinzelFehler[], double schaetzer[], TPointSeries *Series1)
{

    int    i, iPara, indexPara, nPara;
    int    lda, n, n2;
    double mean, deviation, min_val, max_val;
    double iNewOutParameter;
    double fehler, varianz;


    // Rechte Seite bestimmen und Gleichungssystem loesen
    // --------------------------------------------------
    ExtractVector(DPara_, b__, &n2, Index_rechteSeite);
    for (i=0; i<DPara_->NumberofParameters; i++) steigung[i] = 0;

    iNewOutParameter = 0;
    MeanPara_->NumberofParameters = 0.;
    MeanPara_->NumberofValues = DPara_->NumberofValues;
    for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
    {
        if ( iPara!=Index_rechteSeite )    // Spalte nach der Aufgeloest wird faellt weg (rechte Seite)
        {
            iNewOutParameter++;

            getStatistics(DPara_, iPara, &mean, &deviation, &min_val, &max_val);
            ColumnMinusValue(DPara_, iPara, MeanPara_, iNewOutParameter, mean);
         };
    };
    MatrixAddOnes(MeanPara_);
    ExtractMatrix(MeanPara_, a__, &lda, &n);
    LoeseGleichungssystem(a__, b__, steigung, lda, n);

    // Korrelation plotten
    // -------------------
    /*
    FILE *testausgabe;
    testausgabe = fopen("Ausgabe.txt","w");
    for (i=0;i<DPara_->NumberofParameters;i++)
    {
        fprintf(testausgabe, FloatToStr(steigung[i]).c_str());  
        fprintf(testausgabe, "\t");
    };
    fclose(testausgabe);
    //*/


    // Korrelation plotten
    // -------------------
    damulv ( a__, lda, n, steigung, schaetzer);
    for (i=0;i<DPara_->NumberofValues;i++)
    {
        Series1->AddXY(DPara_->Value[Index_rechteSeite][i],schaetzer[i]);
    };

    // Bestimmtheit und Fehler ermitteln
    // ---------------------------------
    for (i=0;i<DPara_->NumberofValues; i++)
    {
        a_hilf__[i] = schaetzer[i] - DPara_->Value[Index_rechteSeite][i];
    };
    dvmulv ( a_hilf__, a_hilf__, n, &fehler);

    mean = 0.0;
    for (i=0; i<DPara_->NumberofValues; i++)
    {
        mean += DPara_->Value[Index_rechteSeite][i];
    };
    mean = mean/DPara_->NumberofValues;
    for (i=0;i<DPara_->NumberofValues; i++)
    {
        a_hilf__[i] = DPara_->Value[Index_rechteSeite][i] - mean;

    };
    dvmulv ( a_hilf__, a_hilf__, n, &varianz);

    *rquadrat = 1. - fehler/varianz;
    *axenabschnitt = steigung[DPara_->NumberofParameters-1];


    // A_hilf neu mit Sensitivitaeten belegen
    // -----------------------------------------

    // Alles erst 2mal mit Mittelwerten belegen
    for (n=0; n<2; n++)
    {
        for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
        {
            for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
            {
                if ( iPara!=Index_rechteSeite &&
                     nPara!=Index_rechteSeite   )
                   {
                      getStatistics(DPara_, iPara, &mean, &deviation, &min_val, &max_val);
                      indexPara = (n*(DPara_->NumberofParameters-1))+nPara;

                      SensiPara_->Names[iPara] = DPara_->Names[iPara];
                      if (iPara != (indexPara-n*(DPara_->NumberofParameters-1)))
                      {
                         SensiPara_->Value[iPara][indexPara-1] = 0.0;  //mean;
                      } else {
                         if (n==0)
                         {
                         SensiPara_->Value[iPara][indexPara-1] = min_val - mean;   //min_val;
                         };
                         if (n==1)
                         {
                         SensiPara_->Value[iPara][indexPara-1] = max_val - mean;   //max_val;
                         };
                      };

                   };
            };
        };
    };
    SensiPara_->NumberofParameters =    DPara_->NumberofParameters-1;
    SensiPara_->NumberofValues     = 2*(DPara_->NumberofParameters-1);

    ExtractMatrix(SensiPara_, a__, &lda, &n);
    damulv ( a__, lda, n, steigung, schaetzer);
/*
    for (i=0;i<DPara_->NumberofValues;i++)
    {
        Series1->AddXY(DPara_->Value[Index_rechteSeite][i],schaetzer[i]);
    };
*/
};
//---------------------------------------------------------------------------
extern void KorrelationsAnalyse2(TDimPara *DPara_, int Index_rechteSeite, TDimPara *MeanPara_, TDimPara *SensiPara_, double steigung[], double *axenabschnitt, double *rquadrat, double EinzelFehler[], double schaetzer[])
{

    int    i, iPara, indexPara, nPara;
    int    lda, n, n2;
    double mean, deviation, min_val, max_val;
    double iNewOutParameter;
    double fehler, varianz;
    double mean2;


    // Rechte Seite bestimmen und Gleichungssystem loesen
    // --------------------------------------------------
    ExtractVector(DPara_, b__, &n2, Index_rechteSeite);
    for (i=0; i<DPara_->NumberofParameters; i++) steigung[i] = 0;

    iNewOutParameter = 0;
    MeanPara_->NumberofParameters = 0.;
    MeanPara_->NumberofValues = DPara_->NumberofValues;
    for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
    {
        if ( iPara!=Index_rechteSeite )    // Spalte nach der Aufgeloest wird faellt weg (rechte Seite)
        {
            iNewOutParameter++;

            getStatistics(DPara_, iPara, &mean, &deviation, &min_val, &max_val);
            ColumnMinusValue(DPara_, iPara, MeanPara_, iNewOutParameter, mean);
         };
    };
    MatrixAddOnes(MeanPara_);
    ExtractMatrix(MeanPara_, a__, &lda, &n);
    LoeseGleichungssystem(a__, b__, steigung, lda, n);


    // Bestimmtheit und Fehler ermitteln
    // ---------------------------------
    damulv ( a__, lda, n, steigung, schaetzer);
    for (i=0;i<DPara_->NumberofValues; i++)
    {
        a_hilf__[i] = schaetzer[i] - DPara_->Value[Index_rechteSeite][i];
    };
    dvmulv ( a_hilf__, a_hilf__, n, &fehler);

    mean = 0.0;
    for (i=0; i<DPara_->NumberofValues; i++)
    {
        mean += DPara_->Value[Index_rechteSeite][i];
    };
    mean = mean/DPara_->NumberofValues;
    for (i=0;i<DPara_->NumberofValues; i++)
    {
        a_hilf__[i] = DPara_->Value[Index_rechteSeite][i] - mean;

    };
    dvmulv ( a_hilf__, a_hilf__, n, &varianz);

    *rquadrat = 1. - fehler/varianz;
    *axenabschnitt = steigung[DPara_->NumberofParameters-1];

};

//---------------------------------------------------------------------------

extern void DoOptimization(TDimPara *DPara_, int Index_rechteSeite, TDimPara *MeanPara_, TDimPara *SensiPara_, double steigung[], double schaetzer[],
                           int OptiPara1Index, double OptiPara1Value, int OptiPara2Index, double OptiPara2Value )
{

    int    i, iPara, indexPara, nPara;
    int    lda, n, n2;
    double mean, deviation, min_val, max_val;
    double iNewOutParameter;
    double fehler, varianz;
    double mean2;


    // A_hilf neu mit Sensitivitaeten belegen
    // -----------------------------------------

    // Alles erst 2mal mit Mittelwerten belegen
    for (n=0; n<2; n++)
    {
        for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
        {
            for (iPara=1; iPara<=DPara_->NumberofParameters; iPara++)
            {
                if ( iPara!=Index_rechteSeite &&
                     nPara!=Index_rechteSeite   )
                   {
                      getStatistics(DPara_, iPara, &mean, &deviation, &min_val, &max_val);
                      indexPara = (n*(DPara_->NumberofParameters-1))+nPara;

                      // Um Feld abzulaufen
                      // ------------------
                      mean2 = mean;
                      if (iPara == OptiPara1Index) mean2 = OptiPara1Value;
                      if (iPara == OptiPara2Index) mean2 = OptiPara2Value;


                      SensiPara_->Names[iPara] = DPara_->Names[iPara];
                      if (iPara != (indexPara-n*(DPara_->NumberofParameters-1)))
                      {
                         SensiPara_->Value[iPara][indexPara-1] = mean2   - mean;    // mean;
                      } else {
                         if (n==0)
                         {
                         SensiPara_->Value[iPara][indexPara-1] = mean -  min_val;   // min_val;
                         };
                         if (n==1)
                         {
                         SensiPara_->Value[iPara][indexPara-1] = max_val - mean;    // max_val;
                         };
                      };

                   };
            };
        };
    };
    SensiPara_->NumberofParameters =    DPara_->NumberofParameters-1;
    SensiPara_->NumberofValues     = 2*(DPara_->NumberofParameters-1);


    // Ab hier funktionierts automatisch
    // ---------------------------------
    ExtractMatrix(SensiPara_, a__, &lda, &n);
    damulv ( a__, lda, n, steigung, schaetzer);

};

//---------------------------------------------------------------------------

extern double Abstandsmethode( int Index_rechteSeite, TDimPara *DPara_, TDimPara *SensiPara_, int SensiIndex,
                               TDimPara *NormPara_, TDimPara *MeanPara_, int anzahl_stuetzstellen, double *mittlereEntfernung,
                               int LeaveOutParaFrom, int LeaveOutParaTo, int *min_index_abstandsv, int Kern_Funktion, double sigma_Gabriel,
                               TSolutionListe *Stuetzpunkte_ )
{
    int    nPara, nVal, iabstv;
    int    index_abstandsv[10000];

    double mean, deviation, min_val, max_val;
    double loesung, summe__;
    double abstandsv01[10000], abstandsv02[10000];
    double abst_help;
    double sigma;
    double TINY = 1.E-8;
    int    anzahl_stuetzstellen_aktuell;

    // Normieren der Parameterliste
    // ----------------------------
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        min_val=DPara_->min[nPara];
        max_val=DPara_->max[nPara];
        for (nVal=0; nVal<DPara_->NumberofValues; nVal++)
        {
            NormPara_->Value[nPara][nVal] = Normieren(DPara_->Value[nPara][nVal], min_val, max_val);
        };
    };

    // Normieren des Zielparameters
    // ----------------------------
    SensiPara_->NumberofParameters = DPara_->NumberofParameters;
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        min_val=DPara_->min[nPara];
        max_val=DPara_->max[nPara];
        SensiPara_->Value[nPara][SensiIndex] = Normieren(SensiPara_->Value[nPara][SensiIndex], min_val, max_val);
    };

    // Abstandsvektor berechnen
    // ------------------------
    for (nVal=0; nVal<DPara_->NumberofValues; nVal++)
    {
        abstandsv01[nVal] = 0.0;
    };
    for (nPara=1; nPara<=DPara_->NumberofParameters; nPara++)
    {
        if  (nPara!=Index_rechteSeite)
        if  (DPara_->OutFlag[nPara]==false)
        {
           for (nVal=0; nVal<DPara_->NumberofValues; nVal++)
           {
               abst_help = NormPara_->Value[nPara][nVal]-SensiPara_->Value[nPara][0];
               abstandsv01[nVal] += abst_help*abst_help;
           };
        };
    };

    // Abstandsvektor kopieren
    // -----------------------
    for (nVal=0; nVal<DPara_->NumberofValues; nVal++)
    {
        abstandsv01[nVal] = sqrt(abstandsv01[nVal]);
        abstandsv02[nVal] =      abstandsv01[nVal];
    };

    // Sortieren und Loesung ausrechnen
    // --------------------------------
    min_val = +1E+8;
    max_val = +1E+8;
    *mittlereEntfernung = 0.0;
    anzahl_stuetzstellen_aktuell = 0;
    for (iabstv=0; iabstv<anzahl_stuetzstellen; iabstv++ )
    {
        for (nVal=0; nVal<DPara_->NumberofValues; nVal++)
        {
           if (nVal<LeaveOutParaFrom || nVal>LeaveOutParaTo)
           if (abstandsv02[nVal]<min_val)
           if (abstandsv02[nVal]>TINY)
           {
              min_val = abstandsv02[nVal];
              index_abstandsv[iabstv] = nVal;
           };
        };
        *mittlereEntfernung += abstandsv02[index_abstandsv[iabstv]];
        abstandsv02[index_abstandsv[iabstv]] = max_val;
        Stuetzpunkte_->DNummer[iabstv] = DPara_->DNummer[index_abstandsv[iabstv]];   // Nummer von Datenpunkt

        min_val = +1E+8;
    };
    *mittlereEntfernung /= anzahl_stuetzstellen;
    Stuetzpunkte_->NumberofValues = anzahl_stuetzstellen;

    if (Kern_Funktion==0)
    {
       // Abstandmethode
       // --------------
       summe__ = 0.0;
       for (iabstv=0; iabstv<anzahl_stuetzstellen; iabstv++ )
       {
           summe__ += 1./max(abstandsv01[index_abstandsv[iabstv]],TINY);     // geht nur bei Anzahl Stuetzstellen groesser als 1
//           summe__ += 1./abstandsv01[index_abstandsv[iabstv]];     // geht nur bei Anzahl Stuetzstellen groesser als 1
       };

       loesung = 0.0;
       for (iabstv=0; iabstv<anzahl_stuetzstellen; iabstv++ )
       {
           loesung += DPara_->Value[Index_rechteSeite][index_abstandsv[iabstv]] / max(abstandsv01[index_abstandsv[iabstv]],TINY);
//           loesung += DPara_->Value[Index_rechteSeite][index_abstandsv[iabstv]] / abstandsv01[index_abstandsv[iabstv]];
       };
    };

    if (Kern_Funktion==1)
    {
       // e-Funktion
       // ----------
       sigma = sigma_Gabriel*(*mittlereEntfernung);
       summe__ = 0.0;
       for (iabstv=0; iabstv<anzahl_stuetzstellen; iabstv++ )
       {
           summe__ += 1./ (sigma*sqrt(2.*M_PI)) * exp( (abstandsv01[index_abstandsv[iabstv]])*(abstandsv01[index_abstandsv[iabstv]]) / (2.*sigma*sigma) );
 //          summe__ += (sigma*sqrt(2.*M_PI)) * exp( (abstandsv01[index_abstandsv[iabstv]])*(abstandsv01[index_abstandsv[iabstv]]) / (2.*sigma*sigma) );
       };

       loesung = 0.0;
       for (iabstv=0; iabstv<anzahl_stuetzstellen; iabstv++ )
       {
           loesung += DPara_->Value[Index_rechteSeite][index_abstandsv[iabstv]] / (sigma*sqrt(2.*M_PI)) * exp( (abstandsv01[index_abstandsv[iabstv]])*(abstandsv01[index_abstandsv[iabstv]]) / (2.*sigma*sigma) ) ;
       };
    };


    *min_index_abstandsv = index_abstandsv[0];
    return loesung = loesung / summe__;
};

//---------------------------------------------------------------------------

extern double Normieren( double Value, double min_val, double max_val)
{
    return ( Value - min_val ) / ( max_val - min_val );
};

//---------------------------------------------------------------------------

extern int CopyDimParameter( TDimPara *OutPara_, TDimPara *InPara_)
{
    int i, j, max_dim, max_length;

    OutPara_->SimpleLife = InPara_->SimpleLife;

    OutPara_->NumberofParameters = InPara_->NumberofParameters;
    max_dim = OutPara_->NumberofParameters;

    OutPara_->NumberofValues = InPara_->NumberofValues;
    max_length = OutPara_->NumberofValues;

    for (i=0; i<max_dim; i++)
    {
       OutPara_->Names[i]     = InPara_->Names[i];
       OutPara_->OutFlag[i]   = InPara_->OutFlag[i];

       OutPara_->mean[i]      = InPara_->mean[i];
       OutPara_->EquiValue[i] = InPara_->EquiValue[i];
       OutPara_->deviation[i] = InPara_->deviation[i];
       OutPara_->min[i]       = InPara_->min[i];
       OutPara_->max[i]       = InPara_->max[i];

       OutPara_->sigma[i]     = InPara_->sigma[i];

       for (j=0; j<max_length; j++)
       {
          OutPara_->Value[i][j] = InPara_->Value[i][j];
       };
    };

    for (j=0; j<max_length; j++)
    {
       OutPara_->DNummer[j] = InPara_->DNummer[j];
    };


    return 1;
};

//---------------------------------------------------------------------------

extern int CopyDimParameterWithoutValues( TDimPara *OutPara_, TDimPara *InPara_)
{
    int i, j, max_dim, max_length;

    OutPara_->SimpleLife = InPara_->SimpleLife;

    OutPara_->NumberofParameters = InPara_->NumberofParameters;
    max_dim = OutPara_->NumberofParameters;

    OutPara_->NumberofValues = InPara_->NumberofValues;
    max_length = OutPara_->NumberofValues;

    for (i=0; i<max_dim; i++)
    {
       OutPara_->Names[i]     = InPara_->Names[i];
       OutPara_->OutFlag[i]   = InPara_->OutFlag[i];

       /*
       OutPara_->mean[i]      = InPara_->mean[i];
       OutPara_->EquiValue[i] = InPara_->EquiValue[i];
       OutPara_->deviation[i] = InPara_->deviation[i];
       OutPara_->min[i]       = InPara_->min[i];
       OutPara_->max[i]       = InPara_->max[i];

       OutPara_->sigma[i]     = InPara_->sigma[i];

       for (j=0; j<max_length; j++)
       {
          OutPara_->Value[i][j] = InPara_->Value[i][j];
       };
       */
    };

    for (j=0; j<max_length; j++)
    {
       OutPara_->DNummer[j] = InPara_->DNummer[j];
    };

    return 1;
};

//---------------------------------------------------------------------------

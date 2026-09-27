#include "neuralnetwork.h"
//#include "NN.h"

#include "ui_neuralnetwork.h"

#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QLegend>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarSet>


#include <QBarSet>
#include <QtMath>

//---------------------------------------------------------------------------
/* This is Scott Fahlman's quickprop program translated from Common Lisp
 * into C by Terry Regier at the University of California, Berkeley.
 * Netmail address: regier@cogsci.berkeley.edu
 * This version is Quickprop 1 from September, 1988.
 *
 * An example of network setup data is included at the end of this file.
 *
 * The algorithm and some test results are described in Fahlman's paper
 * "Faster-Learning Variations on Back-Propagation: An Empirical Study"
 * in Proceedings of 1988 Connectionist Models Summer School, published
 * by Morgan Kaufmann.
 *
 * Note: the parameter called "mu" in the paper is called "max-factor" here.
 *
 * Changes made to quickprop.c version 1 by N Karunanithi netmail:
 * <karunani@handel.cs.colostate.edu>.
 *
 * Connections can now be specified for multiple ranges of units.
 * For example if you had 3 layers of hidden units and wanted the
 * third layer to have connections to inputs and the second layer,
 * but not the first hidden layer.
 *
 * Bug fix in CONNECT_LAYERS by Richard Dale Romero <rr2p+@andrew.cmu.edu>
 * inserted into the code on September 18, 1991
 *
 * You may specify hidden and output units as sigmoids with ranges
 * of -0.5 to 0.5 (SIGMOIDAL) or from 0.0 to 1.0 (ASYMSIGMOIDAL) in
 * the input file.
 *
 * The algorithm was transfered to Qt by Frank U. Rueckert:
 * <frank.rueckert@htwsaar.de>.
 */
//---------------------------------------------------------------------------


/*  Global variables */
  int   Epoch;               /* Current epoch number */
  float WeightRange;         /* Random-init weights in range [-WR,+WR] */
  float SigmoidPrimeOffset;  /* Add to sigmoid-prime to kill flat spots */
  int   HyperErr;            /* 1 => use atanh error function */
  int   SplitEpsilon;        /* 1 => divide epsilon by fan-in before use */
  float Epsilon;             /* For grad descent if last step was (almost) 0 */
  float Momentum;            /* Normal old momentum term */
  float ModeSwitchThreshold; /* Inside thresh, do grad descent; outside, jump. */
  float MaxFactor;           /* Don't jump more than this times last step */
  float Decay;               /* Weight decay */
  int   SinglePass;          /* 1 => Pause after forward/backward cycle */
  int   SingleEpoch;         /* 1 => Pause after each training epoch */
  int   Step;                /* Turned to 1 after each pause, briefly */
  int   Restart;             /* 1 => restart when max epochs reached */
  int   KeepScore;           /* 1 => accumulate error score for each epoch */
  float TotalError;          /* Total output error for one epoch */
  float ScoreThreshold;      /* This close to desired value => bit is correct */
  int   TotalErrorBits;      /* Total # bits in epoch that were wrong */
  int   DidGradient;         /* Total # patterns that did gradient descent */

  int   Nunits;              /* Total number of units in net */
  int   Ninputs;             /* Number of input units */
  int   FirstHidden;         /* Index of 1st hidden unit */
  int   Nhidden;             /* Number of hidden units */
  int   FirstOutput;         /* Index of 1st output unit */
  int   Noutputs;            /* Number of output units */
  int   Unit_type;           /* Type of hidden and Output Units: 1=> SIGMOID,and
                  2 => ASYMSIGMOID */

  float Outputs[NNN];          /* Final output value for each unit */
  float ErrorSums[NNN];        /* Total error activation for each unit */
  float Errors[NNN];           /* Final error value for each unit */
  int   Nconnections[NNN];     /* # of INCOMING connections per unit */
  int   Connections[NNN][NNN];   /* C[i][j] lists jth unit projecting to unit i */
  float Weights[NNN][NNN];       /* W[i][j] holds weight of C[i][j] */
  float DeltaWeights[NNN][NNN];  /* Change between previous weight and current one */
  float Slopes[NNN][NNN];        /* Accumulated slope value for each position */
  float PrevSlopes[NNN][NNN];    /* Similarly, for the last position visited */

  int   NTrainingPatterns;        /* !! Not in Lisp version.  Needed here. */
  int   NTestPatterns;            /* !! Not in Lisp version.  Needed here. */
  float TrainingInputs[NNN][50];
  float TrainingOutputs[NNN][50];
  float TestInputs[NNN][50];
  float TestOutputs[NNN][50];

  float tinputs[NNN];            /* Input vector to be tested. */
  float toutputs[NNN];           /* Output vector to be tested. */




  char fname[80];
  QString  FileName;
  QString  FileName_Blank;

//---------------------------------------------------------------------------

  QString BootDataLine[NNN];        /* BootDataLine[i] holds measurements data of the Campaign */
  QString BootData[NNN][NNN];       /* BootData[i][j] holds measurements data of the Campaign */

  float Referenz_Latitude;
  float Referenz_Longitude;

  QString TrainingPattern_Tiefe[NNN];

  float dz[NNN];

  QString TrainingPattern_Uhrzeit[NNN];

  QString TrainingPattern_Koord_N_Grad[NNN];
  QString TrainingPattern_Koord_N_Min[NNN];

  float dx[NNN];

  QString TrainingPattern_Koord_E_Grad[NNN];
  QString TrainingPattern_Koord_E_Min[NNN];

  float dy[NNN];

  float dx_min, dx_max;
  float dy_min, dy_max;
  float dz_min, dz_max;


  QString TrainingPattern_Metrische_Hoehe[NNN];
  int NTrainingPatternsBoot;

  QString TestPattern_Tiefe[NNN];
  QString TestPattern_Uhrzeit[NNN];
  QString TestPattern_Koord_N[NNN];
  QString TestPattern_Koord_E[NNN];
  QString TestPattern_Metrische_Hoehe[NNN];
  int NTestPatternsBoot;


//---------------------------------------------------------------------------

NeuralNetwork::NeuralNetwork(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::NeuralNetwork)
{
    ui->setupUi(this);

    ui->lineEdit_RND_seed->setText("1");
    ui->lineEdit_NumberOfEpochs->setText("34");

    ui->plainTextEdit->appendHtml(" -> Starting <b>optiflow Neural Network (ONN)</b>. Please, open a network file to start.");
    ui->plainTextEdit->appendHtml(" -> Copyright by <b>http://www.optiflow.htwsaar.de</b>");
    ui->plainTextEdit->appendHtml(" -> ");


    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);

    QBrush greenBrush(Qt::green);
    QBrush redBrush(Qt::red);
    QBrush blueBrush(Qt::blue);
    QPen   outlinePen(Qt::black);
    outlinePen.setWidth(2);

    //rectangle = scene->addRect(400, 0, 20, 20, outlinePen, blueBrush);

    // addEllipse(x,y,w,h,pen,brush)
    ellipse = scene->addEllipse(30, -40, 20, 20, outlinePen, redBrush);
    ellipse = scene->addEllipse(30, -70, 20, 20, outlinePen, redBrush);

    ellipse = scene->addEllipse(130, -70, 20, 20, outlinePen, blueBrush);
    ellipse = scene->addEllipse(130,-100, 20, 20, outlinePen, blueBrush);
    ellipse = scene->addEllipse(130, -40, 20, 20, outlinePen, blueBrush);
    ellipse = scene->addEllipse(130, -10, 20, 20, outlinePen, blueBrush);

    ellipse = scene->addEllipse(230, -60, 20, 20, outlinePen, greenBrush);


    text = scene->addText("input layer", QFont("Arial", 12) );
    // movable text
    text->setFlag(QGraphicsItem::ItemIsMovable);

    //rectangle->setFlag(QGraphicsItem::ItemIsMovable);

    ellipse->setFlag(QGraphicsItem::ItemIsMovable);

}

//---------------------------------------------------------------------------

NeuralNetwork::~NeuralNetwork()
{
    delete ui;
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_pushButton_Training_clicked()
{
    ui->plainTextEdit->appendPlainText(" -> starting training");

    long seed;
    long lrand48();

    int i, j, epox, response;
    float RANDOM_WEIGHT();

    /* Start up the random number generator */
    seed = (long)(ui->lineEdit_RND_seed->text().toFloat());
    ui->plainTextEdit->appendPlainText(" -> seed for random number generator: " + QString::number(seed));
    srand(time(0));

    ui->lineEdit_Number_Training_Data->setText(QString::number(NTrainingPatterns));
    //ui->lineEdit_Number_HiddenNodes->setText(QString::number(temp[1]));


    INITIALIZE_GLOBALS();

    HyperErr = ui->lineEdit_HyperErr->text().toInt();

    if (ui->checkBox_Restart->isChecked()) {
       Restart        = 1;
    } else {
       Restart        = 0;
    };

     /* Get network */
     FileName_Blank = FileName;
     FileName_Blank = FileName_Blank.replace(QString(".net"), QString(".wts"));
     ui->plainTextEdit->appendPlainText(" -> network: " + FileName_Blank);

     GET_NETWORK_CONFIGURATION(fname);

     if ( ui->action_Use_old_Weights->isChecked() )
     {
       ui->plainTextEdit->appendPlainText(" -> retrieve old weights.");
       GET_WEIGHTS(fname);
     } else {
       ui->plainTextEdit->appendPlainText(" -> generate new weights.");
     };


     /* Train the sucker. */
     epox = ui->lineEdit_NumberOfEpochs->text().toFloat();
     ui->plainTextEdit->appendPlainText(" ->  ");
     ui->plainTextEdit->appendPlainText(" -> ============================================================= ");
     ui->plainTextEdit->appendPlainText(" -> number of epochs to train: " + ui->lineEdit_NumberOfEpochs->text());
     while ( epox != 0 )
       {
         epox--;
         //scanf ("%d", &epox);
         if ( epox != 0 )
       TRAIN ( epox, ui->plainTextEdit ) ; //, Series1 );
       }
     ui->plainTextEdit->appendPlainText(" -> training finished.");
     ui->plainTextEdit->appendPlainText(" -> ============================================================= ");

     QMessageBox::information(this, FileName, tr("The training was successfully completed."));

}
//---------------------------------------------------------------------------
/*
 *  Initialize golobal variables.
 */
void INITIALIZE_GLOBALS()
{
  Unit_type   = SIGMOID;
  Epoch       = 0;
  WeightRange = 0.7;
  SigmoidPrimeOffset = 0.1;
  HyperErr     = 1;
  SplitEpsilon = 1;
  Epsilon      = 0.55; /* 1.0 */
  Momentum     = 0.9; /* 0.0 */
  ModeSwitchThreshold = 0.0;
  MaxFactor    = 1.75; /* 1.75 */
  Decay        = -0.0001; /* -0.0001 */
  SinglePass = SingleEpoch = 0;
  Step = KeepScore = 0;
  Restart        = 1;
  TotalError     = 0.0;
  ScoreThreshold = 0.35;
  TotalErrorBits = 0;
}
//---------------------------------------------------------------------------
/*
 *  Get and initialize a network.
 */
void GET_NETWORK_CONFIGURATION(char fname[])
{
  FILE  *infile; //, *fopen();
  char junk[5][80];
  char stringjunk[80];
  char realfname[80];
  char c;
  int  temp[10], i, j, connect;

  sprintf (realfname, "%s.net", fname);
  infile = fopen ( FileName.toStdString().c_str(), "r" );

  c = 'c';           /* Discard leading comments */
  while (c != '#')
    fscanf (infile, "%c", &c);

  /* Get numbers of inputs, hidden units, and output units */
  fscanf (infile, "%s %d %s %d %s %d", junk[0], &temp[0], junk[1], &temp[1], junk[2], &temp[2]);
  BUILD_DATA_STRUCTURES( temp[0], temp[1], temp[2] );

  /* Get the type units used in hidden and output layers. */
  fscanf (infile, "%s %d ", junk[0], &temp[0]);
  if (temp[0] == 1)
     Unit_type = SIGMOID;
  else if (temp[0] == 2)
     Unit_type = ASYMSIGMOID;

  /* Connect layers. */
  fscanf (infile, "%s %d", junk[0], &connect);

  for (i=0; i<connect; i++)          /* Reading CONNECT_LAYERS lines */
    {
      fscanf (infile, "%d %d %d %d", &temp[0], &temp[1], &temp[2], &temp[3]);
      CONNECT_LAYERS ( temp[0], temp[1], temp[2], temp[3] );
    }

  /* Read in number of training patterns, then patterns themselves */
  fscanf (infile, "%s %d", junk[0], &NTrainingPatterns);
  for (i=0; i<NTrainingPatterns; i++)
    {
      for (j=0; j<Ninputs; j++)
    fscanf (infile, "%f", &TrainingInputs[i][j]);
      for (j=0; j<Noutputs; j++)
    fscanf (infile, "%f", &TrainingOutputs[i][j]);
    }

  /* Read in number of test patterns, then patterns themselves */
  fscanf (infile, "%s %d", junk[0], &NTestPatterns);
  for (i=0; i<NTestPatterns; i++)
    {
      for (j=0; j<Ninputs; j++)
    fscanf (infile, "%f", &TestInputs[i][j]);
      for (j=0; j<Noutputs; j++)
    fscanf (infile, "%f", &TestOutputs[i][j]);
    }

    //ui->lineEdit_Number_Training_Data->setText(QString::number(NTrainingPatterns));
    //ui->lineEdit_Number_HiddenNodes->setText(QString::number(temp[1]));


  fclose(infile);
}
//---------------------------------------------------------------------------
/*
 *  Get weights from the specified file.
 */
void GET_WEIGHTS(char fname[])
{
  FILE   *infile; //, *fopen();
  int     i, j;
  float   inweight;
  QString WeightsName;

  FileName_Blank = FileName;
  WeightsName = FileName_Blank.replace(QString(".net"), QString(".wts"));

  /* Get weights */
  infile = fopen ( WeightsName.toStdString().c_str(), "r" );
  for (i=0; i<NNN; i++)
    for (j=0; j<NNN; j++)
      Weights[i][j] = 0.0;         /* Default weight */

  i = 11;                          /* Arbitrary +ive */
  while ( i >= 0 )
    {
      fscanf (infile, "%d %d %f", &i, &j, &inweight);
      if ( i >= 0 )
         Weights[i][j] = inweight;
    }

  fclose (infile);
}
//---------------------------------------------------------------------------
/*
 *  Dump weights in the specified file.
 */
void DUMP_WEIGHTS(char fname[], QString &WeightsName, QPlainTextEdit *Memo1)
{
  FILE  *outfile;
  int  i, j;


  /* Biases matrices B1 and B2
     Weights matrices W1 and W2 that contain the weights of each input for each output.
     The two scaling matrices that allow to normalize the inputs and outputs for the neural network's computation. */

  QDir directoryPath  = QFileInfo(FileName).absoluteDir();
  QString B1_dataName = (directoryPath.absolutePath() + "/B1.data");
  QString B2_dataName = (directoryPath.absolutePath() + "/B2.data");
  QString W1_dataName = (directoryPath.absolutePath() + "/W1.data");
  QString W2_dataName = (directoryPath.absolutePath() + "/W2.data");
  QString scaling_in_dataName = (directoryPath.absolutePath() + "/scaling_in.data");
  QString scaling_out_dataName = (directoryPath.absolutePath() + "/scaling_out.data");

  FileName_Blank = FileName;
  WeightsName = FileName_Blank.replace(QString(".net"), QString(".wts"));


  /* Dump weights for optiFlow NeuralNetwork tool*/
  outfile = fopen ( WeightsName.toStdString().c_str(), "w" );
  for (i=0; i<NNN; i++)
    for (j=0; j<NNN; j++)
      if ( Weights[i][j] != 0.0 )
    fprintf (outfile, "%d %d %f ", i, j, Weights[i][j]);

  fprintf (outfile, "%d %d %f ", -1, -1, -1.0);   /* Signal EOF */

  fclose (outfile);



  /* Dump B1.data weights for Simcenter Amesim The biases matrix B1 contains the biases for all neurons of the hidden layer*/

  Memo1->appendPlainText(" -> save Amesim weights: " + B1_dataName );

  outfile = fopen ( B1_dataName.toStdString().c_str(), "w" );
  fprintf (outfile, "# Table format: XY\n");
  fprintf (outfile, "# axis1_unit = Null\n");
  for (i=(Ninputs+1); i<(Ninputs+Nhidden+1); i++)
      {
         j=0;
         //fprintf (outfile, "%d %d %f \n", i, j, Weights[i][j]);
         fprintf (outfile, "\t %e \n", Weights[i][j]);
      }

  fclose (outfile);


  /* The B2 contains the biases for all outputs in same column. For example, a B2 matrix for just one output. */

  Memo1->appendPlainText(" -> save Amesim weights: " + B2_dataName );

  outfile = fopen ( B2_dataName.toStdString().c_str(), "w" );
  fprintf (outfile, "# Table format: XY\n");
  fprintf (outfile, "# axis1_unit = Null\n");
  for (i=(Ninputs+Nhidden+1); i<(Ninputs+Nhidden+Noutputs+1); i++)
      {
         j=0;
         //fprintf (outfile, "%d %d %f \n", i, j, Weights[i][j]);
         fprintf (outfile, "\t %e \n", Weights[i][j]);
      }

  fclose (outfile);

  /* In the propagation of the signal, all connections between the neurons are weighted.
   * These parameters are adjusted during the neural network's training phase.
   * The weights must be stored as a matrix, being also an Simcenter Amesim standard XY table.
   * Weights matrix 1 contains all the weights for each input that allow to connect with each neurons in the hidden layer.
   *  The weights for one input are placed in the same column. */

  Memo1->appendPlainText(" -> save Amesim weights: " + W1_dataName );

  outfile = fopen ( W1_dataName.toStdString().c_str(), "w" );
  fprintf (outfile, "# Table format: XY\n");
  for (i=1; i<Ninputs+1; i++) {
      fprintf (outfile, "# axis%d_unit = Null\n", i);
  }
  for (i=0; i<NNN; i++) {
    for (j=0; j<NNN; j++) {
      if ( Weights[i][j] != 0.0 ) {
         if ( j > 0 ) {
             if ( i < Ninputs+Nhidden+1 ) {
              //  fprintf (outfile, "%d %d %f ", i, j, Weights[i][j]);
                fprintf (outfile, "\t %e", Weights[i][j]);
             }
         }
      }
    }
    if ( i > Ninputs ) fprintf (outfile, "\n");
 }

 fclose (outfile);

 /* Weights matrix 2, contains each weight of the connections between the neurons and the outputs.
  * Each column contains the weights of the connections between each neuron and all the outputs. */

 Memo1->appendPlainText(" -> save Amesim weights: " + W2_dataName );

 outfile = fopen ( W2_dataName.toStdString().c_str(), "w" );
 fprintf (outfile, "# Table format: XY\n");
 for (i=1; i<Nhidden+1; i++) {
     fprintf (outfile, "# axis%d_unit = Null\n", i);
 }
 for (i=0; i<NNN; i++) {
   for (j=0; j<NNN; j++) {
     if ( Weights[i][j] != 0.0 ) {
        if ( j > 0 ) {
            if ( i > Ninputs+Nhidden ) {
             //  fprintf (outfile, "%d %d %f ", i, j, Weights[i][j]);
               fprintf (outfile, "\t %e", Weights[i][j]);
            }
        }
     }
   }
   if ( i > Ninputs+Nhidden ) fprintf (outfile, "\n");
 }

 fclose (outfile);


 /* In the hidden layer, the signals are transmitted in a normalized scale.
  * Scaling matrices allow to normalize the network's inputs and to reapply the original scales to the outputs.
  * These matrices are also defined as Simcenter Amesim standard XY tables.
  * The first matrix, Scaling in matrix, contains all the normalization factors for the inputs.  */

 /* scaling matrix for inputs */
 Memo1->appendPlainText(" -> save Amesim weights: " + scaling_in_dataName );

 outfile = fopen ( scaling_in_dataName.toStdString().c_str(), "w" );
 fprintf (outfile, "# Table format: XY\n");
 for (i=1; i<Ninputs+1; i++) {
     fprintf (outfile, "# axis%d_unit = Null\n", i);
 }

 /* Lower limits */
 for (i=0; i<Ninputs; i++)
              fprintf (outfile, "\t %e", 0.0);
 fprintf (outfile, "\n");

 /* Upper limits */
 for (i=0; i<Ninputs; i++)
              fprintf (outfile, "\t %e", 1.0);
 fprintf (outfile, "\n");
 fclose (outfile);


 /* scaling matrix for outputs */
 Memo1->appendPlainText(" -> save Amesim weights: " + scaling_out_dataName );

 outfile = fopen ( scaling_out_dataName.toStdString().c_str(), "w" );
 fprintf (outfile, "# Table format: XY\n");
 for (i=1; i<Noutputs+1; i++) {
     fprintf (outfile, "# axis%d_unit = Null\n", i);
 }

 /* Lower limits */
 for (i=0; i<Noutputs; i++)
              fprintf (outfile, "\t %e", 0.0);
 fprintf (outfile, "\n");

 /* Upper limits */
 for (i=0; i<Noutputs; i++)
              fprintf (outfile, "\t %e", 1.0);
 fprintf (outfile, "\n");

 fclose (outfile);

}
//---------------------------------------------------------------------------
void BUILD_DATA_STRUCTURES (int ninputs, int nhidden, int noutputs)
{
  int i;

  Nunits      = 1 + ninputs + nhidden + noutputs;
  Ninputs     = ninputs;
  FirstHidden = 1 + ninputs;
  Nhidden     = nhidden;
  FirstOutput = 1 + ninputs + nhidden;
  Noutputs    = noutputs;

  for (i=0; i<=Nunits; i++) Outputs[i]      = 0.0;
  for (i=0; i<=Nunits; i++) ErrorSums[i]    = 0.0;
  for (i=0; i<=Nunits; i++) Errors[i]       = 0.0;
  for (i=0; i<=Nunits; i++) Nconnections[i] = 0;

  Outputs[0] = 1.0;        /* The bias unit */
}
//---------------------------------------------------------------------------
/*
 * Return a float between -range and +range.
 */
float RANDOM_WEIGHT (float range)
//     float range;
{
  return ( (float) (range * (rand()%1000 / 500.0)) - range );
}
//---------------------------------------------------------------------------
/*
 *  Build a connection from every unit in range1 to every unit in range2.
 *  Also add a connection from the bias unit (unit 0) to every unit in
 *  range2.  Set up random weights on links.
 */
void CONNECT_LAYERS (int start1, int end1, int start2, int end2)
{

  int n, i, j, k;

  Epoch = 0;

  for (i=start2; i<=end2; i++)
    {
      if(Nconnections[i] == 0){
        Nconnections[i]   += 1;
        Connections[i][0]  = 0;
        Weights[i][0]      = RANDOM_WEIGHT(WeightRange);
        DeltaWeights[i][0] = 0.0;
        Slopes[i][0]       = 0.0;
        PrevSlopes[i][0]   = 0.0;
        k = 1;
      }
      else
      k = Nconnections[i];
      /*	k =  start1;           Bug found by
        Richard Dale Romero <rr2p+@andrew.cmu.edu> */

      for (j=start1; j<=end1; j++){
          Nconnections[i]   += 1;
          Connections[i][k]  = j;
          Weights[i][k]      = RANDOM_WEIGHT(WeightRange);
          DeltaWeights[i][k] = 0.0;
          Slopes[i][k]       = 0.0;
          PrevSlopes[i][k]   = 0.0;
          k++;
      }
    }
}
//---------------------------------------------------------------------------
/*
 *  For each connection, select a random initial weight between WeightRange
 *  and its negative.  Clear delta and previous delta values.
 */
void INIT_WEIGHTS()
{
  int i, j;

  for (i=0; i<Nunits; i++)
    for (j=0; j<Nconnections[i]; j++)
      {
         Weights[i][j] = RANDOM_WEIGHT(WeightRange);
         DeltaWeights[i][j] = 0.0;
         Slopes[i][j]       = 0.0;
         PrevSlopes[i][j]   = 0.0;
      }
}
//---------------------------------------------------------------------------
/*
 *  Save the current slope values as PrevSlopes, and "clear" all current
 *  slopes (actually set to corresponding weight, decayed a bit).
 */
void CLEAR_SLOPES()
{
  int i, j;

  for (i=FirstHidden; i<Nunits; i++)
    for (j=0; j<Nconnections[i]; j++)
      {
        PrevSlopes[i][j] = Slopes[i][j];
        Slopes[i][j] = ( Decay * Weights[i][j] );
      }
}
//---------------------------------------------------------------------------
/*
 * Given the sum of weighted inputs, compute the unit's activation value.
 * Defined unit types are SIGMOID and ASYMSIGMOID.
 */
float ACTIVATION(float sum)
{
  switch(Unit_type){
  case SIGMOID:
    /* Symmetrical sigmoid function in range -0.5 to +0.5. */
    if (sum < -15.0)
      return(-0.5);
    else if (sum > 15.0)
      return(0.5);
    else
      return (1.0 /(1.0 + exp(-sum)) - 0.5);
  case ASYMSIGMOID:
    /* asymmetrical sigmoid function in range 0.0 to 1.0. */
    if (sum < -15.0)
      return(0.0);
    else if (sum > 15.0)
      return(1.0);
    else
      return (1.0 /(1.0 + exp(-sum)));
  }
}
//---------------------------------------------------------------------------
/*
 * Given the unit's activation value and sum of weighted inputs, compute
 * the derivative of the activation with respect to the sum.  Defined unit
 * types are SIGMOID and ASYMSIGMOID.
 */
float ACTIVATION_PRIME(float value)
{
  switch(Unit_type){
  case SIGMOID:
    /* Symmetrical sigmoid function. */
    return (SigmoidPrimeOffset + (0.25 -  value*value));
  case ASYMSIGMOID:
    /* asymmetrical sigmoid function in range 0.0 to 1.0. */
    return (SigmoidPrimeOffset + (value * (1.0 - value)));
  }
}
//---------------------------------------------------------------------------
/*
 *  Compute the error for one output unit.
 *  HyperErr==0 => use squared error.
 *  HyperErr==1 => use atanh.
 */
float ERRFUN (float desired, float actual)
{
  float dif;

  dif = desired - actual;

  if ( KeepScore )
    {
      TotalError += dif*dif;
      if ( fabs(dif) >= ScoreThreshold )
        TotalErrorBits++;
    }

  if ( HyperErr == 0 )         /* Not using atanh for error */
    {
      if ((-0.1 < dif) && (dif < 0.1))
    return (0.0);
      else
    return (dif);
    }
  else                         /* Using atanh for error */
    {
      if ( dif < -.9999999 )
    return (-17.0);
      else if ( dif > .9999999 )
    return (17.0);
      else
    return ( log ( (1.0+dif) / (1.0-dif) ) );
    }
}
//---------------------------------------------------------------------------
/*
 *  This is it, ya Habaayib:  the forward pass in BP.
 */
void FORWARD_PASS (float input[])
{
  int i, j;
  float sum;

/* Load in the input vector */
  for (i=0; i<Ninputs; i++)
    Outputs[i+1] = input[i];

/* For each unit, collect incoming activation and pass through sigmoid. */
  for (j=FirstHidden; j<Nunits; j++)
    {
      sum = 0.0;
      for (i=0; i<Nconnections[j]; i++)
    sum += ( Outputs[ Connections[j][i] ] * Weights[j][i] );
      Outputs[j] = ACTIVATION(sum);
    }
}
//---------------------------------------------------------------------------
/*
 *  Goal is a vector of desired values for the output units.  Propagate
 *  the error back through the net, accumulating weight deltas.
 */
void BACKWARD_PASS (float goal[])
{
  int i, j, cix;     /* cix is "connection index" */

  /* Compute error sums for output and other nodes */
  for (i=FirstOutput; i<Nunits; i++)     /*  !! should it really be "<"? */
    ErrorSums[i] = ERRFUN( goal[i-FirstOutput], Outputs[i]);
  for (i=0; i<FirstOutput; i++)
    ErrorSums[i] = 0.0;

  /* Back-prop.  When we reach a given unit in loop, error from all later
   * units will have been collected.
   */
  for (j=Nunits-1; j>=FirstHidden; j--)
    {
      Errors[j] = ACTIVATION_PRIME(Outputs[j]) * ErrorSums[j];
      for (i=0; i<Nconnections[j]; i++)
    {
      cix = Connections[j][i];
      ErrorSums[cix] += ( Errors[j] * Weights[j][i] );
      Slopes[j][i]   += ( Errors[j] * Outputs[cix] );
    }
    }
}
//---------------------------------------------------------------------------
/*
 *  Update all weights in the network as a function of each weight's current
 *  slope, previous slope, and the size of the last jump.
 */
void UPDATE_WEIGHTS()
{
  int i, j;
  float next_step, shrink_factor;

  shrink_factor = MaxFactor / ( 1.0 + MaxFactor );

  for (j=FirstHidden; j<Nunits; j++)
    for (i=0; i<Nconnections[j]; i++)
      {
    next_step = 0.0;

    if ( DeltaWeights[j][i] > ModeSwitchThreshold )
      {                            /* Last step was signif. +ive..... */
        if ( Slopes[j][i] > 0.0 )  /* Add in epsilon if +ive slope */
          next_step += (SplitEpsilon ?
                ( (Epsilon * Slopes[j][i]) / Nconnections[j] ) :
                ( Epsilon * Slopes[j][i] ));
        /* If slope > (or close to) prev slope, take max size step. */
        if ( Slopes[j][i] > (shrink_factor * PrevSlopes[j][i]) )
          next_step += ( MaxFactor * DeltaWeights[j][i] );
        else        /*  Use quadratic estimate */
          next_step += ( (Slopes[j][i]/(PrevSlopes[j][i]-Slopes[j][i]))
                * DeltaWeights[j][i] );
      }
    else if ( DeltaWeights[j][i] < -ModeSwitchThreshold )
      {                          /* Last step was signif. -ive.... */
        if ( Slopes[j][i] < 0.0 )/* Add in epsilon if -ive slope */
          next_step += (SplitEpsilon ?
                ( (Epsilon * Slopes[j][i]) / Nconnections[j] ) :
                ( Epsilon * Slopes[j][i] ));
        /* If slope < (or close to) prev slope, take max size step. */
        if ( Slopes[j][i] < (shrink_factor * PrevSlopes[j][i]) )
          next_step += ( MaxFactor * DeltaWeights[j][i] );
        else        /*  Use quadratic estimate */
          next_step += ( (Slopes[j][i]/(PrevSlopes[j][i]-Slopes[j][i]))
                * DeltaWeights[j][i] );
      }
    else       /* Normal gradient descent, complete with momentum */
      {
        DidGradient++;
        next_step += ((SplitEpsilon ?
               ( (Epsilon * Slopes[j][i]) / Nconnections[j] ) :
               ( Epsilon * Slopes[j][i] ))
              + (Momentum * DeltaWeights[j][i]) );
      }

      /* Set delta weight, and adjust the weight itself. */
      DeltaWeights[j][i] = next_step;
      Weights[j][i] += next_step;
      }
}
//---------------------------------------------------------------------------
/*
 *  Perform forward and back propagation once for each pattern in the
 *  training set, collecting deltas.  Then burn in the weights.
 */
void TRAIN_ONE_EPOCH()
{
  int i;

  CLEAR_SLOPES();

  for (i=0; i<NTrainingPatterns; i++)
    {
      FORWARD_PASS ( TrainingInputs[i] );
      BACKWARD_PASS ( TrainingOutputs[i] );
    }

  UPDATE_WEIGHTS();
  Epoch++;
}
//---------------------------------------------------------------------------
/*
 *  Train the network for the specified number of epochs, printing out
 *  performance stats every 10 epochs.
 */
void TRAIN ( int times, QPlainTextEdit *Memo1 ) //, TLineSeries *Series1)
{
  int i, report;

  report = 50;
  QString dummy = " ";

  for (i=0; i<times; i++)
    {
      if ( Epoch % report == 0 )     /* Time to report status */
    {
      DidGradient    = 0;
      KeepScore      = 1;
      TotalError     = 0.0;
      TotalErrorBits = 0;
      TRAIN_ONE_EPOCH();

      Memo1->appendPlainText(" -> Epoch\t" + QString::number((Epoch - 1)) + ":\t" + QString::number(TotalErrorBits) + " Bits Wrong,\tTotal Error = " + QString::number(TotalError) + ",\tDidGradient = " + QString::number(DidGradient)  );

          //Series1->AddXY((double)(Epoch - 1), TotalError);  //,dummy,clRed);
      KeepScore = 0;
    }
    else
      TRAIN_ONE_EPOCH();
    }

}

//---------------------------------------------------------------------------

void TEST (QPlainTextEdit *Memo1, QAction *Excel_Output )
{
  int i,j,j_patern;

  tinputs[0]  = 1.0;          /* Initial nonzero value */
  toutputs[0] = 1.0;          /* Initial nonzero value */

  while (tinputs[0] >= 0.0)
    {
    /* printf ("Enter the %d input values [first one less than 0.0 => quit]: ",
          Ninputs);
      for (i=0; i<Ninputs; i++)
    scanf ("%f", &tinputs[i]);
   */
    for(j=0; j<NTestPatterns; j++) {
      for (i=0; i<Ninputs; i++) {
             tinputs[i]  = TestInputs[j][i];
             toutputs[i] = TestOutputs[j][i];
          }
          FORWARD_PASS(tinputs);
          j_patern = j + 1;

          Memo1->appendPlainText(" -> Output for test pattern " + QString::number(j_patern) + " is:");
          for (i=0; i<Noutputs; i++)

             /* (testoutput / output from network) */
             Memo1->appendPlainText(" -> \t " + QString::number(toutputs[i])  + " \t --> \t " + QString::number(Outputs[FirstOutput+i])   );
          }

          tinputs[0] = -0.5;
    }

  if (Excel_Output->isChecked()) {
  Memo1->appendPlainText(" -> ============================================================= ");

  tinputs[0]  = 1.0;          /* Initial nonzero value */
  toutputs[0] = 1.0;          /* Initial nonzero value */

  Memo1->appendPlainText(" -> You can copy this columns to Excel for vizualisation.");
  Memo1->appendPlainText(" -> patern   /   given output   /    test output");
  while (tinputs[0] >= 0.0)
    {

    for(j=0; j<NTestPatterns; j++) {
      for (i=0; i<Ninputs; i++) {
             tinputs[i]  = TestInputs[j][i];
             toutputs[i] = TestOutputs[j][i];
          }
          FORWARD_PASS(tinputs);
          j_patern = j + 1;

          //QString TextLineOutput = "";
          for (i=0; i<Noutputs; i++)

             /* (testoutput / output from network) */
             Memo1->appendPlainText( " " + QString::number(j_patern)  + " \t " +  QString::number(toutputs[i])  + " \t " + QString::number(Outputs[FirstOutput+i]) );
          }
//          Memo1->appendPlainText(TextLineOutput);

          tinputs[0] = -0.5;
    }
    };


  // QBarSeries *series = new QBarSeries();

     /*
   QBarSet *set0 = new QBarSet("Jane");
   QBarSet *set1 = new QBarSet("John");
   QBarSet *set2 = new QBarSet("Axel");
   QBarSet *set3 = new QBarSet("Mary");
   QBarSet *set4 = new QBarSet("Samantha");

   *set0 << 1 << 2 << 3 << 4 << 5 << 6;
   *set1 << 5 << 0 << 0 << 4 << 0 << 7;
   *set2 << 3 << 5 << 8 << 13 << 8 << 5;
   *set3 << 5 << 6 << 7 << 3 << 4 << 5;
   *set4 << 9 << 7 << 5 << 3 << 1 << 2;


   QBarSeries *series = new QBarSeries();
   series->append(set0);
   series->append(set1);
   series->append(set2);
   series->append(set3);
   series->append(set4);


   QChart *chart = new QChart();
   chart->addSeries(series);
   chart->setTitle("Simple barchart example");
   chart->setAnimationOptions(QChart::SeriesAnimations);

   QStringList categories;
   categories << "Jan" << "Feb" << "Mar" << "Apr" << "May" << "Jun";
   QBarCategoryAxis *axisX = new QBarCategoryAxis();
   axisX->append(categories);
   chart->addAxis(axisX, Qt::AlignBottom);
   series->attachAxis(axisX);

   QValueAxis *axisY = new QValueAxis();
   axisY->setRange(0,15);
   chart->addAxis(axisY, Qt::AlignLeft);
   series->attachAxis(axisY);

   chart->legend()->setVisible(true);
   chart->legend()->setAlignment(Qt::AlignBottom);

   QChartView *chartView = new QChartView(chart);
   chartView->setRenderHint(QPainter::Antialiasing);

   QMainWindow window;
   window.setCentralWidget(chartView);
   window.resize(420, 300);
   window.show();

   */

}

//---------------------------------------------------------------------------

void NeuralNetwork::on_pushButton_Test_clicked()
{
    /* Test the sucker. */
    ui->plainTextEdit->appendPlainText(" ->  ");
    ui->plainTextEdit->appendHtml(" -> testing the <b>optiflow neural network (ONN)</b>. (testoutput / output from network)");

    ui->plainTextEdit->appendPlainText(" -> ============================================================= ");


    TEST(ui->plainTextEdit, ui->action_Excel_output);

    ui->plainTextEdit->appendPlainText(" -> ============================================================= ");
    ui->plainTextEdit->appendPlainText(" -> test finished.");
    ui->plainTextEdit->appendPlainText(" ->  ");

}

//---------------------------------------------------------------------------

void NeuralNetwork::on_pushButton_clicked()
{
    ui->plainTextEdit->setPlainText("Hello\n");
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_textEdit_textChanged()
{

}

//---------------------------------------------------------------------------

void NeuralNetwork::on_plainTextEdit_textChanged()
{

}

//---------------------------------------------------------------------------

void NeuralNetwork::about()
{
    QMessageBox::about(this, tr("About optiFlow Neural Network (ONN)"), tr("This is how the frog learns. Version 1.03 \n\nCopyright by Frank Rückert in 2025 (frank.rueckert@htwsaar.de)"));
}

//---------------------------------------------------------------------------

void NeuralNetwork::aboutQt()
{
    QMessageBox::aboutQt(this, tr("About Qt"));
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_AboutNeuralNetwork_clicked()
{

}

void NeuralNetwork::on_AboutQt_clicked()
{

}

//---------------------------------------------------------------------------

void NeuralNetwork::on_actionAboutQt_triggered()
{
    QMessageBox::aboutQt(this, tr("About Qt"));
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_actionAbout_triggered()
{
    QMessageBox::about(this, tr("About optiFlow Neural Network (ONN)"), tr("This AI Tool is used to generate river-bed data. Version 1.12 \n\nCopyright by Frank U. Rückert in 2025 \n\nfrank.rueckert@htwsaar.de\nhttw://www.optiflow.htwsaar.de"));
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_actionE_xit_triggered()
{
  close();
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_actionOpen_Network_triggered()
{
    QString fileName_intern;

    fileName_intern = QFileDialog::getOpenFileName(this, tr("Load .net Files"), "/", tr("Net files (*.net)|*.net"));

    /*
    OpenDialog1->Title = "Load Files";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Net files (*.net)|*.net|All files (*.*)|*.*";
    OpenDialog1->FilterIndex = 1; // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = ""; //ExtractFilePath(FileName);
    OpenDialog1->Execute();
    */
    FileName = fileName_intern;

    ui->plainTextEdit->appendPlainText(" -> network file loaded: " + FileName);

    ui->pushButton_Training->setEnabled(true);
    ui->pushButton_Test->setEnabled(true);
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_actionSave_Weights_triggered()
{
    QString WeightsName;

    DUMP_WEIGHTS ( fname, WeightsName, ui->plainTextEdit );
    ui->plainTextEdit->appendPlainText(" -> weights saved: " + WeightsName);

    QMessageBox::information(this, WeightsName, tr("The weights file has been saved."));
}

//---------------------------------------------------------------------------

void NeuralNetwork::on_actionOpen_Weights_triggered()
{
    GET_WEIGHTS( fname );
    ui->plainTextEdit->appendPlainText(" -> retrieve old weights.");
}

void NeuralNetwork::on_actionImport_raw_File_triggered()
{

    QString fileName_intern;

    fileName_intern = QFileDialog::getOpenFileName(this, tr("Load .raw Files"), "/", tr("raw files (*.raw)|*.raw"));

    /*
    OpenDialog1->Title = "Load Files";
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->Filter = "Net files (*.net)|*.net|All files (*.*)|*.*";
    OpenDialog1->FilterIndex = 1; // Dialogfeld mit allen Dateien anzeigen
    OpenDialog1->InitialDir = ""; //ExtractFilePath(FileName);
    OpenDialog1->Execute();
    */
    FileName = fileName_intern;

    ui->plainTextEdit->appendPlainText(" -> import .raw2 file: " + FileName);

    /*
    width = 100;
    height = 100;
    ccnt=width*height;
    fileID = fopen('TestBC.raw','r');
    KartenMatrix=fread(fileID,ccnt,'uint16=>uint16');
    fclose(fileID);
    */

    FILE  *infile; //, *fopen();
    char junk[5][80];
    char stringjunk[80];
    char realfname[80];
    char c;
    int  temp[10], i, j, connect;


    int raw_width = 256;
    int raw_height = 256;
    int raw_ccnt=raw_width*raw_height;

    uint16_t xy[raw_ccnt];

   // infile = fopen ( fileName_intern.toStdString().c_str(), "r" );

    readRAWFile(fileName_intern);

    /*
    c = 'c';           /* Discard leading comments */
/*
    quint16 uuintxy;

    int iii = 1;
    //while (c != '#')
    while (iii <= raw_ccnt)
    {
      fscanf (infile, "%c", &c);

          ui->plainTextEdit->appendPlainText(" -> " + QString::number(iii) + "  " + c);
      iii++;
    };
    /* Get numbers of inputs, hidden units, and output units */
    //fscanf (infile, "%s %d %s %d %s %d", junk[0], &temp[0], junk[1], &temp[1], junk[2], &temp[2]);
    //BUILD_DATA_STRUCTURES( temp[0], temp[1], temp[2] );

/*
    int A = 5;
    A = A+1;

    fclose (infile);
*/
   // ui->pushButton_Training->setEnabled(true);
   // ui->pushButton_Test->setEnabled(true);

}

void NeuralNetwork::on_actionExport_raw_File_triggered()
{
    ui->plainTextEdit->appendPlainText(" -> export .raw file.");
}

bool NeuralNetwork::writeRAWFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, tr("Spreadsheet"),
                             tr("Cannot write file %1:\n%2.")
                             .arg(file.fileName())
                             .arg(file.errorString()));
        return false;
    }
    QDataStream out(&file);
    out.setVersion(QDataStream::Qt_4_3);

    int MagicNumber = 1000;

    out << quint32(MagicNumber);

    /* hier muss noch weiter gearbeitet werden

    QApplication::setOverrideCursor(Qt::WaitCursor);
    for (int row = 0; row < RowCount; ++row) {

        for (int column = 0; column < ColumnCount; ++column) {
            QString str = formula(row, column);
            if (!str.isEmpty())
                out << quint16(row) << quint16(column) << str;
        }
    }
    hier muss noch weiter gearbeitet werden */


    QApplication::restoreOverrideCursor();
    return true;
}

bool NeuralNetwork::readRAWFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Spreadsheet"),
                             tr("Cannot read file %1:\n%2.")
                             .arg(file.fileName())
                             .arg(file.errorString()));
        return false;
    }

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_4_3);

    int MagicNumber = 1000;

    quint32 magic;
    in >> magic;
    if (magic != MagicNumber) {
        QMessageBox::warning(this, tr("Spreadsheet"),
                             tr("The file is not a Spreadsheet file."));
        return false;
    }
/* hier muss noch weiter gearbeitet werden
    clear();

    quint16 row;
    quint16 column;
    QString str;

    QApplication::setOverrideCursor(Qt::WaitCursor);
    while (!in.atEnd()) {
        in >> row >> column >> str;
        setFormula(row, column, str);
    }
    hier muss noch weitzer gearbeitet werden */

    QApplication::restoreOverrideCursor();
    return true;
}


void NeuralNetwork::on_actionImport_Boat_Data_triggered()
{
    QString fileName_intern;
    fileName_intern = QFileDialog::getOpenFileName(this, tr("Load boot Files"), "/", tr("boot files (*.txt)|*.txt"));

    ui->plainTextEdit->appendPlainText(" -> import boot file: " + fileName_intern);

    FILE   *infile,*outfile;
    QString NewLine;

    /* Get Boat Data */
    //  Datenformat
    //        tiefe  7                   tiefe                       Uhrzeit   60       Koord_N  70        Koord_E  85                Metri_Hoehe 121
    // $SDDPT,4.66,0.000,17.14*62$SDDPT,4.68,0.000,17.14*6C,$GNGGA,123334.20,4913.2910565,N,00701.0475921,E,4,12,0.59,188.314,M,47.135,M,1.2,4095*61
    infile = fopen ( fileName_intern.toStdString().c_str(), "r" );
    //outfile = fopen ( "C:\\Work\\pro\\NeuralNetwork\\Rohdaten\\Test_Data.prn", "w" );

      int iii=0;

      float lat, lat1, lat2, lon1, lon2; // DD (decimal degrees from GPS)*
      QString dx_s, dy_s, dz_s;
      float dx_iii, dy_iii, dz_iii;
      char buffer_Zeile[500];

      while (fscanf(infile, "%s", buffer_Zeile) != EOF)
      {
          NewLine.clear();
          NewLine.append(buffer_Zeile);

          if (NewLine.mid(138, 1) == "*") {
             TrainingPattern_Tiefe[iii] = NewLine.mid(7, 4);
             dz_s = TrainingPattern_Tiefe[iii];
             dz_iii = dz_s.toFloat();

             TrainingPattern_Uhrzeit[iii]   = NewLine.mid(60, 9);

             TrainingPattern_Koord_N_Grad[iii]  = NewLine.mid(70, 2);  // DMS format (degrees)
             TrainingPattern_Koord_N_Min[iii]   = NewLine.mid(72, 10);  // DMS format (minutes)

             TrainingPattern_Koord_E_Grad[iii]  = NewLine.mid(85, 3);  // DMS format (degrees)
             TrainingPattern_Koord_E_Min[iii]   = NewLine.mid(88, 10);  // DMS format (minutes)

             TrainingPattern_Metrische_Hoehe[iii]   = NewLine.mid(121, 6);


             float N_Grad  = TrainingPattern_Koord_N_Grad[iii].toFloat(); // DMS format (degrees)
             float N_Min   = TrainingPattern_Koord_N_Min[iii].toFloat();  // DMS format (minutes)

             float E_Grad  = TrainingPattern_Koord_E_Grad[iii].toFloat(); // DMS format (degrees)
             float E_Min   = TrainingPattern_Koord_E_Min[iii].toFloat();  // DMS format (minutes)


             // Quelle fuer die Formel: https://www.kompf.de/gps/distcalc.html


             // Beispiel:
             // Nehmen wir an, wir haben die Koordinaten 48° 50' 49.82" N.
             //                  Grad: 48
             //                  Minuten: 50 / 60 = 0.8333...
             //                  Sekunden: 49.82 / 3600 = 0.0138... (fällt weg)
             // Die Dezimalgradkoordinate wäre dann: 48 + 0.8333... + 0.0138... = 48.84717

             if (iii==0) {
                 lat1 = E_Grad + (E_Min / 60); // + (E_Sec / 3600 );
                 lon1 = N_Grad + (N_Min / 60); // + (N_Sec / 3600 );

                 // Referenz_Latitude  = lat1; // Referenzpunkt fuer das Gitter
                 // Referenz_Longitude = lon1;
                 dy_iii = 0.0;
                 dx_iii = 0.0;

                 // dx und dy min, max Werte fuer Rechengebietsgroesse initialisieren
                 dx_min =  1e+8;
                 dx_max = -1e+8;
                 dy_min =  1e+8;
                 dy_max = -1e+8;
                 dz_min =  1e+8;
                 dz_max = -1e+8;


                 ui->lineEdit_Reference_Latitude->setText(QString::number(lat1));
                 ui->lineEdit_Reference_Longitude->setText(QString::number(lon1));

                 ui->actionAdd_Boat_Data->setEnabled(true);
                 ui->actionExport_Network->setEnabled(true);
                 ui->actionGenerate_Land_Data->setEnabled(true);
                 ui->actionExport_Network_2->setEnabled(true);

                 ui->plainTextEdit->appendPlainText(" -> set reference from GPS file to: Lateral: " + QString::number(lat1) + " / Longitudinal: " + QString::number(lon1) );

             } else {
                 lat2 = E_Grad + (E_Min / 60); // + (E_Sec / 3600 );
                 lon2 = N_Grad + (N_Min / 60); // + (N_Sec / 3600 );

                // mit distance: Entfernung in km
                 dy_iii = 111.3 * (lat1 - lat2);
                 lat = (lat1 + lat2) * 0.5 * 0.01745;
                 dx_iii = 111.3 * qCos(lat) * (lon1 - lon2);
                // lat1, lat2, lon1, lon2: Breite, Länge in Grad
             }
             dx_s = QString::number(dx_iii);
             dy_s = QString::number(dy_iii);
             // distance = sqrt(dx * dx + dy * dy)


             // Globale Daten belegen
             dx[iii] = dx_iii * 1000;  // Konvertieren von km in m;
             dy[iii] = dy_iii * 1000;  // Konvertieren von km in m;
             dz[iii] =-dz_iii;

             // dx und dy min, max Werte fuer Rechengebietsgroesse
             dx_min =  qMin(dx_min, dx[iii]);
             dx_max =  qMax(dx_max, dx[iii]);
             dy_min =  qMin(dy_min, dy[iii]);
             dy_max =  qMax(dy_max, dy[iii]);
             dz_min =  qMin(dz_min, dz[iii]);
             dz_max =  qMax(dz_max, dz[iii]);


             // Nördliche / Östliche Breite Umrechnen !

             // Quelle: https://www.kompf.de/gps/distcalc.html
             ui->plainTextEdit->appendPlainText(QString::number(iii) + " ;  " + dx_s + " ;  " +  dy_s  + " ;  " +  dz_s );
             //fprintf (outfile, "%i ,   %f ,   %f  ,   %f \n", iii, dx_iii, dy_iii, dz_iii);

             //ui->plainTextEdit->appendPlainText(" -> dy:  " + TrainingPattern_Koord_E_Grad[iii] + "  " + TrainingPattern_Koord_E_Min[iii] + "  " + TrainingPattern_Koord_E_Sec[iii] );

            iii++;
          }

      }
      ui->plainTextEdit->appendPlainText(" -> NTrainingPatterns: " + QString::number(iii-1));
      ui->plainTextEdit->appendPlainText(" -> dx - min/max-values: " + QString::number(dx_min) + " [m]/ " + QString::number(dx_max) + " [m]");
      ui->plainTextEdit->appendPlainText(" -> dy - min/max-values: " + QString::number(dy_min) + " [m]/ " + QString::number(dy_max) + " [m]");
      ui->plainTextEdit->appendPlainText(" -> dz - min/max-values: " + QString::number(dz_min) + " [m]/ " + QString::number(dz_max) + " [m]");

      ui->lineEdit_Number_Training_Data->setText(QString::number(iii-1));
      ui->lineEdit_Old_Boat_Data->setText(QString::number(iii-1));


     fclose (infile);
     //fclose(outfile);
}


void NeuralNetwork::on_actionAdd_Boat_Data_triggered()
{
    QString fileName_intern;
    fileName_intern = QFileDialog::getOpenFileName(this, tr("Load boot Files"), "/", tr("boot files (*.txt)|*.txt"));

    ui->plainTextEdit->appendPlainText(" -> add boot file to training data: " + fileName_intern);

    FILE   *infile;
    QString NewLine;

    /* Get Boat Data */
    //  Datenformat
    //        tiefe  7                   tiefe                       Uhrzeit   60       Koord_N  70        Koord_E  85                Metri_Hoehe 121
    // $SDDPT,4.66,0.000,17.14*62$SDDPT,4.68,0.000,17.14*6C,$GNGGA,123334.20,4913.2910565,N,00701.0475921,E,4,12,0.59,188.314,M,47.135,M,1.2,4095*61
    infile = fopen ( fileName_intern.toStdString().c_str(), "r" );

    // Initialisieren mit dem Wert des letzten Datensatzes
    int iii = ui->lineEdit_Number_Training_Data->text().toInt()+1;

    float lat, lat1, lat2, lon1, lon2; // DD (decimal degrees from GPS)*
    QString dx_s, dy_s, dz_s;
    float dx_iii, dy_iii, dz_iii;
    char buffer_Zeile[500];

    bool Schalter = true;

    while (fscanf(infile, "%s", buffer_Zeile) != EOF)
    {
        NewLine.clear();
        NewLine.append(buffer_Zeile);

        if (NewLine.mid(138, 1) == "*") {
            TrainingPattern_Tiefe[iii] = NewLine.mid(7, 4);
            dz_s = TrainingPattern_Tiefe[iii];
            dz_iii = dz_s.toFloat();

            TrainingPattern_Uhrzeit[iii]   = NewLine.mid(60, 9);

            TrainingPattern_Koord_N_Grad[iii]  = NewLine.mid(70, 2);  // DMS format (degrees)
            TrainingPattern_Koord_N_Min[iii]   = NewLine.mid(72, 10);  // DMS format (minutes)

            TrainingPattern_Koord_E_Grad[iii]  = NewLine.mid(85, 3);  // DMS format (degrees)
            TrainingPattern_Koord_E_Min[iii]   = NewLine.mid(88, 10);  // DMS format (minutes)

            TrainingPattern_Metrische_Hoehe[iii]   = NewLine.mid(121, 6);


            float N_Grad  = TrainingPattern_Koord_N_Grad[iii].toFloat(); // DMS format (degrees)
            float N_Min   = TrainingPattern_Koord_N_Min[iii].toFloat();  // DMS format (minutes)

            float E_Grad  = TrainingPattern_Koord_E_Grad[iii].toFloat(); // DMS format (degrees)
            float E_Min   = TrainingPattern_Koord_E_Min[iii].toFloat();  // DMS format (minutes)


            // Quelle fuer die Formel: https://www.kompf.de/gps/distcalc.html


            // Beispiel:
            // Nehmen wir an, wir haben die Koordinaten 48° 50' 49.82" N.
            //                  Grad: 48
            //                  Minuten: 50 / 60 = 0.8333...
            //                  Sekunden: 49.82 / 3600 = 0.0138... (fällt weg)
            // Die Dezimalgradkoordinate wäre dann: 48 + 0.8333... + 0.0138... = 48.84717

            if (Schalter) {
               lat1 = ui->lineEdit_Reference_Latitude->text().toDouble();
               lon1 = ui->lineEdit_Reference_Longitude->text().toDouble();

               ui->plainTextEdit->appendPlainText(" -> get reference from first GPS file to: Lateral: " + QString::number(lat1) + " / Longitudinal: " + QString::number(lon1) );
               Schalter = false;
            }

            lat2 = E_Grad + (E_Min / 60); // + (E_Sec / 3600 );
            lon2 = N_Grad + (N_Min / 60); // + (N_Sec / 3600 );

            // mit distance: Entfernung in km
            dy_iii = 111.3 * (lat1 - lat2);
            lat = (lat1 + lat2) * 0.5 * 0.01745;
            dx_iii = 111.3 * qCos(lat) * (lon1 - lon2);
            // lat1, lat2, lon1, lon2: Breite, Länge in Grad

            dx_s = QString::number(dx_iii);
            dy_s = QString::number(dy_iii);
            // distance = sqrt(dx * dx + dy * dy)


             // Globale Daten belegen
            dx[iii] = dx_iii * 1000;  // Konvertieren von km in m
            dy[iii] = dy_iii * 1000;  // Konvertieren von km in m
            dz[iii] =-dz_iii ;        // ist schon in m

            // dx und dy min, max Werte fuer Rechengebietsgroesse
            dx_min =  qMin(dx_min, dx[iii]);
            dx_max =  qMax(dx_max, dx[iii]);
            dy_min =  qMin(dy_min, dy[iii]);
            dy_max =  qMax(dy_max, dy[iii]);
            dz_min =  qMin(dz_min, dz[iii]);
            dz_max =  qMax(dz_max, dz[iii]);


            // Noerdliche / Oestliche Breite Umrechnen !

            // Quelle: https://www.kompf.de/gps/distcalc.html
            ui->plainTextEdit->appendPlainText(QString::number(iii) + " ;  " + dx_s + " ;  " +  dy_s  + " ;  " +  dz_s );

            //ui->plainTextEdit->appendPlainText(" -> dy:  " + TrainingPattern_Koord_E_Grad[iii] + "  " + TrainingPattern_Koord_E_Min[iii] + "  " + TrainingPattern_Koord_E_Sec[iii] );
            iii++;
        }

    }
    ui->plainTextEdit->appendPlainText(" -> NTrainingPatterns: " + QString::number(iii-1));
    ui->plainTextEdit->appendPlainText(" -> dx - min/max-values: " + QString::number(dx_min) + " [m]/ " + QString::number(dx_max) + " [m]");
    ui->plainTextEdit->appendPlainText(" -> dy - min/max-values: " + QString::number(dy_min) + " [m]/ " + QString::number(dy_max) + " [m]");
    ui->plainTextEdit->appendPlainText(" -> dz - min/max-values: " + QString::number(dz_min) + " [m]/ " + QString::number(dz_max) + " [m]");

    ui->lineEdit_Number_Training_Data->setText(QString::number(iii-1));
    ui->lineEdit_Old_Boat_Data->setText(QString::number(iii-1));

    fclose (infile);

}


void NeuralNetwork::on_actionGenerate_Land_Data_triggered()
{
    ui->plainTextEdit->appendPlainText(" -> Generate x,y,z Land data");

    // Delta Schritte auf dem Land
    float delta_x_plan, delta_y_plan;
    float dx_new, dy_new, dz_new;
    float dx_old, dy_old, dz_old, distance_xy, distance_z;
    float Min_distance_xy, Min_distance_z;

    float dx_smallest, dy_smallest, dz_smallest;

    int N_dx_Land_Plan = ui->lineEdit_Resolution_Land_dx->text().toInt();
    int N_dy_Land_Plan = ui->lineEdit_Resolution_Land_dy->text().toInt();

    float dx_Land[40][40], dy_Land[40][40];

    int N_Land_Points_Plan;
    N_Land_Points_Plan = N_dx_Land_Plan * N_dy_Land_Plan;

    int iii, jjj, kkk;
    int kkk_max = ui->lineEdit_Number_Training_Data->text().toInt();  // Alte Anzahl an Boot Data
    int mesh_resolution = ui->lineEdit_Mesh_Resolution->text().toInt();


    // dx und dy min, max Werte fuer Rechengebietsgroesse
    delta_x_plan = (dx_max - dx_min) / N_dx_Land_Plan;
    delta_y_plan = (dy_max - dy_min) / N_dy_Land_Plan;

    int index = kkk_max;

    float dummy_x=dx_min, dummy_y=dy_min;
    for(jjj=0; jjj<=N_dy_Land_Plan; jjj++) {
        dummy_x  = dx_min;
        dummy_y += delta_y_plan;

       for(iii=0; iii<=N_dx_Land_Plan; iii++) {
          dummy_x += delta_x_plan;

          // Distance Check with boot data, loeschen von Land Data
          Min_distance_xy = 1.0e+8;
          for(kkk=0; kkk<=kkk_max; kkk++) {
              dx_old = dx[kkk];  // Alle alten Boots-Daten durchsuchen
              dy_old = dy[kkk];
              dz_old = dz[kkk];

              //Abstandsberechnung
              distance_xy = qSqrt( (dx_old-dummy_x)*(dx_old-dummy_x) + (dy_old-dummy_y)*(dy_old-dummy_y) );
              if (Min_distance_xy<distance_xy) {
                  dx_smallest = dx_old;  // Alle alten Boots-Daten durchsuchen
                  dy_smallest = dy_old;
                  dz_smallest = dz_old;
              };
              Min_distance_xy = qMin(Min_distance_xy, distance_xy);

          }
//          ui->plainTextEdit->appendPlainText(" -> " + QString::number(distance ) );

          if (Min_distance_xy>mesh_resolution) {  // Land neu schreiben wenn ausserhalb von Fluss
             index++;

             dx[index] = dummy_x;       // Hier startet das Rechengebiet fuer das Land
             dy[index] = dummy_y;
             dz[index] = 0.0;           // Land ist 0.0 m hoch (geschaetzt)
          } else {
             index++;

             dx[index] = dummy_x;       // Wenn Rechengebiet im Fluss liegt, hier starten
             dy[index] = dummy_y;

             Min_distance_z = 1.0e+8;
             for(kkk=0; kkk<=kkk_max; kkk++) {
                 dx_old = dx[kkk];  // Alle alten Boots-Daten durchsuchen
                 dy_old = dy[kkk];
                 dz_old = dz[kkk];

               //Abstandsberechnung
               distance_z = qSqrt( (dx_old-dummy_x)*(dx_old-dummy_x) + (dy_old-dummy_y)*(dy_old-dummy_y) );

               if (distance_z<Min_distance_z) {
                   dz_smallest = dz_old;
               };
               Min_distance_z = qMin(Min_distance_z, distance_z);
             }
             dz[index] = dz_smallest; //dz_smallest;          // Niedrigste Flussstelle

          }
       }
    }

    ui->lineEdit_Number_Training_Data->setText(QString::number(index));
    ui->plainTextEdit->appendPlainText(" -> Land/River Data is generated." );

    // Filterung durchfuehren




    // 3 mal smoothen
    // ---------------
    if (ui->actionSmoothing->isChecked()) {

    float dz_x_mean[1600];

    int NSmoothing_Runs = ui->lineEdit_Number_of_Smoothing_Runs->text().toInt();  // Anzahl der Smoothing Runs

    for (kkk=1; kkk<=NSmoothing_Runs; kkk++) {

        index = kkk_max;
    for(jjj=0; jjj<=N_dy_Land_Plan; jjj++) {

        for(iii=0; iii<=N_dx_Land_Plan; iii++) {
            index++;

            if (iii!=0 && iii!=N_dx_Land_Plan) {
                if (jjj==0) {
                    dz_x_mean[index] = (  dz[index] + dz[index-1] + dz[index+1] + dz[index + N_dy_Land_Plan]) / 4.0;
                }
                if (jjj==N_dy_Land_Plan) {
                    dz_x_mean[index] = (  dz[index] + dz[index-1] + dz[index+1] + dz[index - N_dy_Land_Plan]) / 4.0;
                }
                if (jjj!=0 && jjj!=N_dy_Land_Plan) {
                    dz_x_mean[index] = (  dz[index] + dz[index-1] + dz[index+1] + dz[index - N_dy_Land_Plan] + dz[index + N_dy_Land_Plan]) / 5.0;
                }
            }

            if (iii==0) {
                  if (jjj==0) {
                      dz_x_mean[index] = ( dz[index] + dz[index+1] + dz[index + N_dy_Land_Plan]) / 3.0;
                  }
                  if (jjj==N_dy_Land_Plan) {
                      dz_x_mean[index] = ( dz[index] + dz[index+1] + dz[index - N_dy_Land_Plan]) / 3.0;
                  }
                  if (jjj!=0 && jjj!=N_dy_Land_Plan) {
                      dz_x_mean[index] = ( dz[index] + dz[index+1] + dz[index - N_dy_Land_Plan] + dz[index + N_dy_Land_Plan]) / 4.0;
                  }
            }

            if (iii==N_dx_Land_Plan) {
                if (jjj==0) {
                    dz_x_mean[index] = ( dz[index] + dz[index-1] + dz[index - N_dy_Land_Plan]) / 3.0;
                }
                if (jjj==N_dy_Land_Plan) {
                    dz_x_mean[index] = ( dz[index] + dz[index-1] + dz[index + N_dy_Land_Plan] ) / 3.0;
                }
                if (jjj!=0 && jjj!=N_dy_Land_Plan) {
                    dz_x_mean[index] = ( dz[index] + dz[index-1] + dz[index + N_dy_Land_Plan] ) / 3.0;
                }
            }
        }
    }

    index = kkk_max;
    for(jjj=0; jjj<=N_dy_Land_Plan; jjj++) {

        for(iii=0; iii<=N_dx_Land_Plan; iii++) {
            index++;

            dz[index] = dz_x_mean[index];
        }
    }

    }

    ui->plainTextEdit->appendPlainText(" -> Land/River Data is filtered with smoothing." );
    }

}


void NeuralNetwork::on_actionExport_Network_triggered()
{
    // Datenausgabe
    //
    QString fileName_intern;
    fileName_intern = QFileDialog::getSaveFileName(this, tr("Save x,y,z data"), "/", tr("data files (*.txt)|*.txt"));

    ui->plainTextEdit->appendPlainText(" -> export x,y,z data-file: " + fileName_intern);


     FILE   *fid;
     fid = fopen ( fileName_intern.toStdString().c_str(), "w" );

     int iii;
//     int iii_min = ui->lineEdit_Old_Boat_Data->text().toInt()+1;
//     int iii_max = ui->lineEdit_Number_Training_Data->text().toInt();

     int iii_min = 0;
     int iii_max = ui->lineEdit_Old_Boat_Data->text().toInt();



     for(iii=iii_min; iii<=iii_max; iii++){

         fprintf (fid, "%f      %f      %f \n", dx[iii], dy[iii], dz[iii]);
     };

    ui->plainTextEdit->appendPlainText(" -> Data export: x,y,z-data");

     fclose(fid);

}


void NeuralNetwork::on_actionExport_Network_2_triggered()
{
    // Datenausgabe
    //
    QString fileName_intern;
    fileName_intern = QFileDialog::getSaveFileName(this, tr("Save Network"), "/", tr("data files (*.net)|*.net"));

    ui->plainTextEdit->appendPlainText(" -> export network-file: " + fileName_intern);


    FILE   *fid;
    fid = fopen ( fileName_intern.toStdString().c_str(), "w" );

    int iii, jjj;
    int iii_max = ui->lineEdit_Number_Training_Data->text().toInt();
    int Nhidden = ui->lineEdit_Number_HiddenNodes->text().toInt();
    int NStep_TestData = ui->lineEdit_Step_for_Test_Data->text().toInt();

    int N_dx_Land_Plan = 30;
    int N_dy_Land_Plan = 30;
    float delta_x_plan, delta_y_plan;

    int N_Land_Points_Plan;
    N_Land_Points_Plan = N_dx_Land_Plan * N_dy_Land_Plan;

    // dx und dy min, max Werte fuer Rechengebietsgroesse
    delta_x_plan = (dx_max - dx_min) / N_dx_Land_Plan;
    delta_y_plan = (dy_max - dy_min) / N_dy_Land_Plan;

    fprintf (fid, "This is a sample input network.  All characters before the pound sign\n");
    fprintf (fid, "below are ignored.\n");
    fprintf (fid, "#\n");
    fprintf (fid, "Ninputs 2          Nhidden %i          Noutputs 1\n", Nhidden);
    fprintf (fid, "UnitType 2\n");
    fprintf (fid, "Connectcalls 2\n");


    fprintf (fid, "1 2     3 %i\n", Nhidden+2);
    fprintf (fid, "3 %i   %i %i\n", Nhidden+2, Nhidden+3, Nhidden+4);

    float rest;

    int icount_Training=0;
    int icount_Test=0;
    for(iii=0; iii<=iii_max; iii++){

        rest = std::fmod(iii,NStep_TestData);
        if (rest==0){
            icount_Test++;
        } else {
            icount_Training++;
        };
    };

    fprintf (fid, "NTrainingPatterns %i\n", icount_Training);

    for(iii=0; iii<=iii_max; iii++){

        rest = std::fmod(iii,NStep_TestData);
        if (rest==0){
          //fprintf (fid, "%f  %f         %f \n", dx[iii], dy[iii], dz[iii]);
        } else {
          fprintf (fid, "%f  %f         %f \n", dx[iii], dy[iii], dz[iii]);
        };
    };

    fprintf (fid, "NTestPatterns %i\n", icount_Test);

    for(iii=0; iii<=iii_max; iii++){

        rest = std::fmod(iii,NStep_TestData);
        if (rest==0){
            fprintf (fid, "%f  %f         %f \n", dx[iii], dy[iii], dz[iii]);
        } else {
            //fprintf (fid, "%f  %f         %f \n", dx[iii], dy[iii], dz[iii]);
        };
    };


    /* Neu
    float dummy_x=dx_min, dummy_y=dy_min;
    fprintf (fid, "NTestPatterns %i\n", N_Land_Points_Plan);

    for(jjj=0; jjj<=N_dy_Land_Plan; jjj++) {
        dummy_x  = dx_min;
        dummy_y += delta_y_plan;

        for(iii=0; iii<=N_dx_Land_Plan; iii++) {
            dummy_x += delta_x_plan;


            fprintf (fid, "%f  %f         %f \n", dummy_x, dummy_y, 0.0);
        }

    };
    */

    ui->plainTextEdit->appendPlainText(" -> Data export: Network file");

    fclose(fid);

}


void NeuralNetwork::on_dial_Mesh_Resolution_actionTriggered(int action)
{
    ui->lineEdit_Mesh_Resolution->setText(QString::number(ui->dial_Mesh_Resolution->value()));
}


void NeuralNetwork::on_actionSmoothing_triggered()
{

}


void NeuralNetwork::on_actionExport_obj_File_triggered()
{
    // Datenausgabe
    //
    int N_dx_Land_Plan = ui->lineEdit_Resolution_Land_dx->text().toInt();
    int N_dy_Land_Plan = ui->lineEdit_Resolution_Land_dy->text().toInt();

    int I_MAX, J_MAX;
    I_MAX = N_dx_Land_Plan;
    J_MAX = N_dy_Land_Plan;

    QString fileName_intern;
    fileName_intern = QFileDialog::getSaveFileName(this, tr("Save .obj geometry file"), "/", tr("geometry files (*.obj)|*.obj"));

    ui->plainTextEdit->appendPlainText(" -> export .obj geometry file: " + fileName_intern);

    FILE  *fid;
    fid = fopen ( fileName_intern.toStdString().c_str(), "w" );

    int iii, jjj;
    int iii_min = ui->lineEdit_Old_Boat_Data->text().toInt()+1;
    int iii_max = ui->lineEdit_Number_Training_Data->text().toInt();

    fprintf (fid, "# OBJ File created by optiflowNeuralNetwork\n");
    fprintf (fid, "# www.optiflow.htwsaar.de\n");
    fprintf (fid, "o Plane\n");

    // Vertex Data
    for(iii=iii_min; iii<=iii_max; iii++){

        fprintf (fid, "v  %f      %f      %f\n", dx[iii], dy[iii], dz[iii]);
    };
    fprintf (fid, "s 0\n");
    // Faces
    int itx_max = I_MAX+1; // Anzahl Zeilen
    int ity_max = J_MAX+1;   // Anzahl Spalten
    int it_y, it_x;
    int vA, vB, vC, vD;

    for (it_x=0; it_x<=itx_max-2; it_x++) {
        for (it_y=1; it_y<=ity_max-1; it_y++) {

        // Faces berechnen
        vA = (it_x*itx_max+it_y);
        vB = ((it_x+1)*(itx_max)+it_y);
        vC = ((it_x+1)*(itx_max)+it_y+1);
        vD = (it_x*itx_max+it_y+1);


        //fprintf (fid, "f     %i      %i \n", it_x, it_y );
        fprintf (fid, "f     %i      %i      %i    %i\n",vB, vC, vD, vA );



        }
    };

    ui->plainTextEdit->appendPlainText(" -> Geometry export in OBJ completed.");

    fclose(fid);
}


void NeuralNetwork::on_lineEdit_cursorPositionChanged(int arg1, int arg2)
{

}


void NeuralNetwork::on_actionKarlsHeinz_triggered()
{


}


void NeuralNetwork::on_actionNormalisation_triggered()
{

}


void NeuralNetwork::on_actionTest_triggered()
{
     ui->plainTextEdit->appendPlainText(" -> Test bestanden.");
}


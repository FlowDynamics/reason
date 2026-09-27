#ifndef NEURALNETWORK_H
#define NEURALNETWORK_H

#include <QMainWindow>
#include <QFileDialog>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QTextStream>
#include <QToolButton>
#include <QPlainTextEdit>


#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QLegend>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarSet>


#include <QDialog>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsItem>


//---------------------------------------------------------------------------
#include <math.h>

#define NNN 6000              /* Max number of units allowed in net */

#define SIGMOID        1  /* Unit_type is SIGMOID with output = +0.5 to -0.5 */
#define ASYMSIGMOID    2  /* ASYMSIGMOID with output = 0.0 to 1.0 */
//---------------------------------------------------------------------------


namespace Ui {
class NeuralNetwork;
}

class NeuralNetwork : public QMainWindow
{
    Q_OBJECT

public:
    explicit NeuralNetwork(QWidget *parent = 0);
    ~NeuralNetwork();

private slots:
    void on_pushButton_clicked();

    void on_textEdit_textChanged();

    void on_plainTextEdit_textChanged();


    void on_pushButton_Training_clicked();

    void on_pushButton_Test_clicked();

    void on_AboutNeuralNetwork_clicked();

    void on_AboutQt_clicked();

    void on_actionAboutQt_triggered();

    void on_actionAbout_triggered();

    void on_actionE_xit_triggered();

    void on_actionOpen_Network_triggered();

    void on_actionSave_Weights_triggered();

    void on_actionOpen_Weights_triggered();

    void on_actionImport_raw_File_triggered();

    void on_actionExport_raw_File_triggered();

    //---------------------------------------------------------------------------

    bool  writeRAWFile(const QString &fileName);

    bool  readRAWFile(const QString &fileName);



    void on_actionImport_Boat_Data_triggered();

    void on_actionExport_Network_triggered();

    void on_actionAdd_Boat_Data_triggered();

    void on_actionGenerate_Land_Data_triggered();

    void on_actionExport_Network_2_triggered();

    void on_dial_Mesh_Resolution_actionTriggered(int action);

    void on_actionSmoothing_triggered();

    void on_actionExport_obj_File_triggered();

    void on_lineEdit_cursorPositionChanged(int arg1, int arg2);

    void on_actionKarlsHeinz_triggered();

    void on_actionNormalisation_triggered();

    void on_actionTest_triggered();

public slots:
    //void openDocument();
    //void saveDocument();
    //void closeDocument();
    //void newDocument();

    //void addShape();
    //void removeShape();
    //void setShapeColor();

    //void addSnowman();
    //void addRobot();

    void about();
    void aboutQt();


private:
    Ui::NeuralNetwork *ui;


    QGraphicsScene *scene;
    QGraphicsEllipseItem *ellipse;
    QGraphicsRectItem *rectangle;
    QGraphicsTextItem *text;



};



//---------------------------------------------------------------------------
void  INITIALIZE_GLOBALS();
void  GET_NETWORK_CONFIGURATION(char fname[]);
void  GET_WEIGHTS(char fname[]);
void  DUMP_WEIGHTS(char fname[], QString *WeightsName, QPlainTextEdit *Memo1);
float RANDOM_WEIGHT (float range);
void  CONNECT_LAYERS (int start1, int end1, int start2, int end2);
void  INIT_WEIGHTS();
void  CLEAR_SLOPES();
float ACTIVATION(float sum);
float ACTIVATION_PRIME(float value);
float ERRFUN (float desired, float actual);
void  FORWARD_PASS (float input[]);
void  BACKWARD_PASS (float goal[]);
void  UPDATE_WEIGHTS();
void  TRAIN_ONE_EPOCH();
void  TRAIN ( int times, QPlainTextEdit *Memo1 ); //, TLineSeries *Series1)void TRAIN ( int times, TMemo *Memo1, TLineSeries *Series1 );
void  TEST (QPlainTextEdit *Memo1);
void  BUILD_DATA_STRUCTURES (int ninputs, int nhidden, int noutputs);
//---------------------------------------------------------------------------



#endif // NEURALNETWORK_H

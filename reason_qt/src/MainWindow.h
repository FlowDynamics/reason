#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QPushButton>
#include <QRadioButton>
#include <QButtonGroup>
#include <QLabel>
#include <QLineEdit>
#include <QTableWidget>
#include <QProgressBar>
#include <QSlider>
#include <QStackedWidget>
#include <QScrollArea>
#include <QActionGroup>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#if __has_include(<QtCharts/QChartView>)
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QScatterSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QAreaSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#else
#include "QtChartsCompat.h"
#endif

#include "ReasonData.h"
#include "ReasonSolver.h"
#include "GLSurfaceWidget.h"
#include "neural/NeuralNetModel.h"
#include "neural/OnnxIO.h"
#include "neural/GLNeuralNetWidget.h"
#include <atomic>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

public slots:
    void openFile(const QString &filePath = QString());
    void saveFile();
    void setCurrentTab(int index) { if (m_tabs && index >= 0 && index < m_tabs->count()) m_tabs->setCurrentIndex(index); }
    void trainNeuralNetwork() { onTrainNeuralNetwork(); }
    bool exportOnnxToFile(const QString &filePath, bool physicalScaling = true);
    bool importOnnxFromFile(const QString &filePath);

private slots:
    // Tab 1: Anthill Plot
    void onReplotAnthill();
    void onCalculateAnthillCorrelation();
    void onApplyAnthillBounds();
    void onResetAnthillBounds();

    // Tab 2: Distribution
    void onReplotDistribution();

    // Tab 3: Parameter Variation
    void onReplotVariation();
    void onVarModeToggled(bool checked);
    void onVarSetPlaneMinMax();
    void onVarSliderMoved(int paramIdx, int sliderVal);
    void onVarEditFinished(int paramIdx);
    void onVarSupPointsChanged(int val);

    // Tab 4: Sensitivity
    void onCalculateSensitivity();

    // Tab 5: Optimization
    void onReplotOptimization();
    void onOptSliderMoved(int paramIdx, int sliderVal);
    void onOptEditFinished(int paramIdx);
    void onOptAccuracyChanged(int val);
    void onOptToggleGrid(bool checked);
    void onOptScaleAxes();

    // Tab 6: Validation
    void onRunValidation();

    // Tab 8: Neural Network (ONNX)
    void onTrainNeuralNetwork();
    void onStopNeuralNetworkTraining();
    void onExportOnnx();
    void onImportOnnx();
    void onEvaluateNeuralNetwork();
    void onNNSliderMoved(int paramIdx, int sliderVal);
    void onNNEditFinished(int paramIdx);

    // Menus & Dialogs
    void onWhichFile();
    void onGenerateGrid();
    void onOpenSolverSettings();
    void onOpenCorrelationDialog();
    void onHelpContext();
    void onAbout();
    void setColorTheme(const QString &theme);
    void onColorMapSelected(const QString &mapName);
    void onCopyPlotToClipboard();
    void onCopy3DToFile();
    void onToggleShowError(bool checked);
    void onLeaveOneOutSinglePoint();
    void onCheckSupportingPoints();

private:
    void setupUi();
    void setupMenus();
    QWidget *createAnthillTab();
    QWidget *createDistributionTab();
    QWidget *createVariationTab();
    QWidget *createOptimizationTab();
    QWidget *createSensitivityTab();
    QWidget *createValidationTab();
    QWidget *createRateShapingTab();
    QWidget *createNeuralNetworkTab();

    void populateAllParameterLists();
    void logMessage(const QString &msg);
    QColor getThemeColor() const;

    // Core Data & Settings
    TDimPara m_data;
    SolverConfig m_solverConfig;
    QString m_currentFilePath;
    QString m_colorTheme = "Fire"; // Fire, Ice, Grass
    QString m_activeColorMap = "Jet";
    std::vector<double> m_baselineInputs; // 1-based, size N+1

    // UI Elements
    QTabWidget *m_tabs;
    QPlainTextEdit *m_console;

    // Menus
    QMenu *m_menuFiles;
    QMenu *m_menuStatistics;
    QMenu *m_menuSolver;
    QMenu *m_menuResults2D;
    QMenu *m_menuResults3D;
    QMenu *m_menuHelp;
    QAction *m_actShowError;
    QActionGroup *m_groupColormaps;
    QActionGroup *m_groupThemes;

    // Tab 1: Anthill Plot
    QButtonGroup *m_btnGroupAnthillX;
    QButtonGroup *m_btnGroupAnthillY;
    QVBoxLayout *m_layoutAnthillRadiosX;
    QVBoxLayout *m_layoutAnthillRadiosY;
    QLineEdit *m_editAnthillRaster;
    QLineEdit *m_editAnthillMinX;
    QLineEdit *m_editAnthillMaxX;
    QLineEdit *m_editAnthillMinY;
    QLineEdit *m_editAnthillMaxY;
    QChart *m_chartAnthill;
    QChartView *m_chartViewAnthill;
    QScatterSeries *m_seriesAnthillScatter;
    QLineSeries *m_seriesAnthillLine;
    QValueAxis *m_axisAnthillX;
    QValueAxis *m_axisAnthillY;

    // Tab 2: Distribution
    QButtonGroup *m_btnGroupDistBoundary;
    QButtonGroup *m_btnGroupDistPlot;
    QVBoxLayout *m_layoutDistBoundaryRadios;
    QVBoxLayout *m_layoutDistPlotRadios;
    QLineEdit *m_editDistBoundary;
    QLineEdit *m_editDistColumns;
    QLineEdit *m_editDistMin;
    QLineEdit *m_editDistMax;
    QLineEdit *m_editDistSchubladen;
    QChart *m_chartDist;
    QChartView *m_chartViewDist;

    // Tab 3: Parameter Variation
    QPushButton *m_btnVarReplot;
    QPushButton *m_btnVarCopy;
    QPushButton *m_btnVarClearAll;
    QRadioButton *m_radioVar1Param;
    QRadioButton *m_radioVar2Param;
    QStackedWidget *m_stackVar;

    // 1-Parameter Mode Widgets
    QButtonGroup *m_btnGroupVar1PExp;
    QVBoxLayout *m_layoutVar1PExpRadios;
    QScrollArea *m_scrollVar1P;
    QWidget *m_containerVar1PPlots;
    QHBoxLayout *m_layoutVar1PPlots;
    QChart *m_chartVar1PAccuracy;
    QChartView *m_chartViewVar1PAccuracy;

    struct Var1PMiniPlot {
        int paramIndex = 0;
        QChart *chart = nullptr;
        QChartView *chartView = nullptr;
        QLineSeries *modelSeries = nullptr;
        QLineSeries *upperSeries = nullptr;
        QLineSeries *lowerSeries = nullptr;
        QLineEdit *editVal = nullptr;
        QSlider *slider = nullptr;
        QLabel *labelVal = nullptr;
    };
    std::vector<Var1PMiniPlot> m_miniPlots;

    // 2-Parameter Mode Widgets
    QButtonGroup *m_btnGroupVarOpti;
    QButtonGroup *m_btnGroupVarXAxis;
    QButtonGroup *m_btnGroupVarYAxis;
    QVBoxLayout *m_layoutVarOptiRadios;
    QVBoxLayout *m_layoutVarXAxisRadios;
    QVBoxLayout *m_layoutVarYAxisRadios;
    GLSurfaceWidget *m_glSurface;
    QLineEdit *m_editVarPlaneMin;
    QLineEdit *m_editVarPlaneMax;
    QLineEdit *m_editVarYMin;
    QLineEdit *m_editVarYMax;
    QLineEdit *m_editVarXMin;
    QLineEdit *m_editVarXMax;
    QSlider *m_sliderVarSupPoints;
    QLabel *m_labelVarSupPoints;
    QChart *m_chartVar2PAccuracy;
    QChartView *m_chartViewVar2PAccuracy;

    // Tab 4: Sensitivity
    QButtonGroup *m_btnGroupSensiIn;
    QButtonGroup *m_btnGroupSensiOut;
    QVBoxLayout *m_layoutSensiInRadios;
    QVBoxLayout *m_layoutSensiOutRadios;
    QChart *m_chartSensi;
    QChartView *m_chartViewSensi;
    QPlainTextEdit *m_memoSensiLegend;
    QLineEdit *m_editSensiMean;
    QLineEdit *m_editSensiToler;
    QLineEdit *m_editSensiMin;
    QLineEdit *m_editSensiMax;
    QLineEdit *m_editSensiYMin;
    QLineEdit *m_editSensiYMax;
    QChart *m_chartSensiAccuracy;
    QChartView *m_chartViewSensiAccuracy;

    // Tab 5: Optimization (Experience / Multi-Parameter Equalizer Dashboard)
    QPushButton *m_btnOptReplot;
    QPushButton *m_btnOptCopy;
    QPushButton *m_btnOptClearAll;
    QCheckBox *m_chkOptShowGrid;
    QPushButton *m_btnOptScaleAxes;
    QCheckBox *m_chkOptPlotFocus;
    QProgressBar *m_progressOpt;

    QLabel *m_labelExPName;
    QLabel *m_labelExPValue;
    QLabel *m_labelLoOName;
    QLabel *m_labelLoOValue;

    QButtonGroup *m_btnGroupOptRadios;
    QVBoxLayout *m_layoutOptRadios;
    QSlider *m_sliderOptAccuracy;
    QChart *m_chartOptAccuracy;
    QChartView *m_chartViewOptAccuracy;

    QScrollArea *m_scrollOptInputs;
    QWidget *m_containerOptInputs;
    QHBoxLayout *m_layoutOptInputCards;

    struct OptiMiniCard {
        int paramIndex = 0;
        QChart *chart = nullptr;
        QChartView *chartView = nullptr;
        QLineSeries *modelSeries = nullptr;
        QLineSeries *upperSeries = nullptr;
        QLineSeries *lowerSeries = nullptr;
        QScatterSeries *dataScatter = nullptr;
        QScatterSeries *focusPoint = nullptr;
        QLineSeries *focusLineV = nullptr;
        QLineSeries *focusLineH = nullptr;
        QValueAxis *axisX = nullptr;
        QValueAxis *axisY = nullptr;
        QLineEdit *editVal = nullptr;
        QSlider *slider = nullptr;
        QLabel *labelMean = nullptr;
    };
    std::vector<OptiMiniCard> m_optiCards;

    // Tab 6: Validation
    QComboBox *m_comboValiOutput;
    QProgressBar *m_progressVali;
    QLabel *m_labelValiStats;
    QChart *m_chartValiScatter;
    QChartView *m_chartViewValiScatter;
    QChart *m_chartValiResiduals;
    QChartView *m_chartViewValiResiduals;

    // Tab 7: Rate Shaping
    QChart *m_chartRate;
    QChartView *m_chartViewRate;

    // Tab 8: Neural Network (ONNX)
    NeuralNetModel m_nnModel;
    std::atomic<bool> m_nnStopTraining{false};

    QComboBox *m_comboNNTarget = nullptr;
    QLineEdit *m_editNNHiddenLayers = nullptr;
    QComboBox *m_comboNNActivation = nullptr;
    QSpinBox *m_spinNNEpochs = nullptr;
    QDoubleSpinBox *m_spinNNLearnRate = nullptr;
    QPushButton *m_btnNNTrain = nullptr;
    QPushButton *m_btnNNStop = nullptr;
    QPushButton *m_btnNNExportOnnx = nullptr;
    QPushButton *m_btnNNImportOnnx = nullptr;
    QCheckBox *m_chkNNPhysicalScaling = nullptr;
    QProgressBar *m_progNNTraining = nullptr;
    QLabel *m_lblNNStatus = nullptr;

    QLabel *m_lblNNR2 = nullptr;
    QLabel *m_lblNNRMSE = nullptr;
    QLabel *m_lblNNMaxErr = nullptr;
    QLabel *m_lblNNFinalLoss = nullptr;
    QChart *m_chartNNLoss = nullptr;
    QChartView *m_chartViewNNLoss = nullptr;
    QLineSeries *m_seriesNNLoss = nullptr;
    QValueAxis *m_axisNNLossEpoch = nullptr;
    QValueAxis *m_axisNNLossVal = nullptr;

    QLabel *m_lblNNPrediction = nullptr;
    QLabel *m_lblNNDistPrediction = nullptr;

    struct NNInputControl {
        int paramIdx = 0;
        QLabel *labelName = nullptr;
        QLineEdit *editVal = nullptr;
        QSlider *slider = nullptr;
    };
    std::vector<NNInputControl> m_nnInputControls;
    QVBoxLayout *m_layoutNNInputControls = nullptr;

    GLNeuralNetWidget *m_glNeuralNet = nullptr;
    QSlider *m_sliderNNWeightFilter = nullptr;
    QLabel *m_lblNNHoverInfo = nullptr;
};

#endif // MAINWINDOW_H

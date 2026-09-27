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
#include <QLabel>
#include <QTableWidget>
#include <QProgressBar>
#include <QSlider>
#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QScatterSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>

#include "ReasonData.h"
#include "ReasonSolver.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

public slots:
    void openFile(const QString &filePath = QString());
    void saveFile();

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
    void onOpenEqualizer();

    // Tab 4: Sensitivity
    void onCalculateSensitivity();

    // Tab 5: Optimization
    void onRunOptimization();

    // Tab 6: Validation
    void onRunValidation();

    // Menus & Dialogs
    void onOpenSolverSettings();
    void onOpenCorrelationDialog();
    void onAbout();
    void setColorTheme(const QString &theme);

private:
    void setupUi();
    void setupMenus();
    QWidget *createAnthillTab();
    QWidget *createDistributionTab();
    QWidget *createVariationTab();
    QWidget *createSensitivityTab();
    QWidget *createOptimizationTab();
    QWidget *createValidationTab();
    QWidget *createRateShapingTab();

    void updateParameterCombos();
    void logMessage(const QString &msg);
    QColor getThemeColor() const;

    // Core Data & Settings
    TDimPara m_data;
    SolverConfig m_solverConfig;
    QString m_currentFilePath;
    QString m_colorTheme = "Fire"; // Fire, Ice, Grass

    // UI Elements
    QTabWidget *m_tabs;
    QPlainTextEdit *m_console;

    // Tab 1: Anthill Plot
    QComboBox *m_comboAnthillX;
    QComboBox *m_comboAnthillY;
    QDoubleSpinBox *m_spinAnthillMinX;
    QDoubleSpinBox *m_spinAnthillMaxX;
    QDoubleSpinBox *m_spinAnthillMinY;
    QDoubleSpinBox *m_spinAnthillMaxY;
    QCheckBox *m_checkAnthillAuto;
    QLabel *m_labelAnthillStats;
    QChart *m_chartAnthill;
    QChartView *m_chartViewAnthill;
    QScatterSeries *m_seriesAnthillScatter;
    QLineSeries *m_seriesAnthillLine;
    QValueAxis *m_axisAnthillX;
    QValueAxis *m_axisAnthillY;

    // Tab 2: Distribution
    QComboBox *m_comboDistParam;
    QSpinBox *m_spinDistBins;
    QDoubleSpinBox *m_spinDistThreshold;
    QLabel *m_labelDistStats;
    QChart *m_chartDist;
    QChartView *m_chartViewDist;

    // Tab 3: Parameter Variation
    QComboBox *m_comboVarOutput;
    QComboBox *m_comboVarInput;
    QWidget *m_containerVarSliders;
    QChart *m_chartVar;
    QChartView *m_chartViewVar;
    struct VarSliderControl {
        int paramIdx;
        QSlider *slider;
        QDoubleSpinBox *spin;
    };
    std::vector<VarSliderControl> m_varControls;

    // Tab 4: Sensitivity
    QComboBox *m_comboSensiOutput;
    QChart *m_chartSensi;
    QChartView *m_chartViewSensi;
    QTableWidget *m_tableSensi;

    // Tab 5: Optimization
    QComboBox *m_comboOptOutput;
    QComboBox *m_comboOptGoal; // Min, Max, Target
    QDoubleSpinBox *m_spinOptTarget;
    QLabel *m_labelOptResult;
    QTableWidget *m_tableOptResult;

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
};

#endif // MAINWINDOW_H

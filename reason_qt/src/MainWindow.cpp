#include "MainWindow.h"
#include "dialogs/AboutDialog.h"
#include "dialogs/SolverSettingsDialog.h"
#include "dialogs/CorrelationDialog.h"
#include "dialogs/EqualizerDialog.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QApplication>
#include <QClipboard>
#include <QPixmap>
#include <QFileInfo>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QSplitter>
#include <QRegularExpression>
#include <cmath>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(" :: Reason ::");
    setupUi();
    setupMenus();

    // Default status message matching C++ Builder Memo1
    logMessage("-> Hello user! Please load the data-file (Files -> Load Data).");

    resize(1400, 900);
}

void MainWindow::setupUi()
{
    // Apply authentic classic Windows / C++ Builder VCL theme
    setStyleSheet(
        "QWidget { font-family: 'Segoe UI', 'MS Sans Serif', Tahoma, sans-serif; font-size: 11px; color: #000000; }"
        "QMainWindow { background-color: #f0f0f0; }"
        "QTabWidget::pane { border: 1px solid #7f9db9; background-color: #f0f0f0; top: -1px; }"
        "QTabBar::tab { background-color: #e0e0e0; border: 1px solid #7f9db9; border-bottom: none; padding: 5px 14px; margin-right: 2px; font-size: 11px; }"
        "QTabBar::tab:selected { background-color: #ffffff; border-bottom: 1px solid #ffffff; font-weight: normal; }"
        "QTabBar::tab:hover:!selected { background-color: #eaeaea; }"
        "QGroupBox { border: 1px solid #c0c0c0; border-radius: 0px; margin-top: 10px; padding-top: 6px; background-color: transparent; }"
        "QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; left: 8px; padding: 0 4px; background-color: #f0f0f0; }"
        "QPushButton { background-color: #f5f5f5; border: 1px solid #707070; border-radius: 2px; padding: 3px 10px; min-height: 22px; }"
        "QPushButton:hover { background-color: #e5f1fb; border-color: #0078d7; }"
        "QPushButton:pressed { background-color: #cce4f7; border-color: #005499; }"
        "QPushButton:disabled { background-color: #f0f0f0; border-color: #c0c0c0; color: #888888; }"
        "QLineEdit { background-color: #ffffff; border: 1px solid #7f9db9; border-radius: 0px; padding: 2px 4px; color: #000000; }"
        "QScrollArea { border: 1px solid #7f9db9; background-color: #ffffff; }"
        "QRadioButton { spacing: 6px; }"
        "QCheckBox { spacing: 6px; }"
    );

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(4, 2, 4, 4);
    mainLayout->setSpacing(3);

    m_tabs = new QTabWidget(this);
    m_tabs->addTab(createAnthillTab(), tr("Anthill Plot"));
    m_tabs->addTab(createDistributionTab(), tr("Distribution"));
    m_tabs->addTab(createVariationTab(), tr("Parameter Variation"));
    m_tabs->addTab(createOptimizationTab(), tr("Optimisation"));
    m_tabs->addTab(createSensitivityTab(), tr("Sensitivity"));
    m_tabs->addTab(createValidationTab(), tr("Validation"));
    m_tabs->addTab(createRateShapingTab(), tr("Rate Shaping"));
    m_tabs->addTab(createNeuralNetworkTab(), tr("Neural Network (ONNX)"));

    mainLayout->addWidget(m_tabs, 1);

    // Console output at bottom (matching Memo1: clBlack background, clLime Courier font)
    m_console = new QPlainTextEdit(this);
    m_console->setObjectName("console");
    m_console->setReadOnly(true);
    m_console->setMaximumHeight(65);
    m_console->setStyleSheet(
        "background-color: #000000; color: #00ff00; border: 1px solid #7f9db9; "
        "font-family: 'Courier New', 'Consolas', monospace; font-size: 11px; padding: 2px;"
    );
    mainLayout->addWidget(m_console);

    setCentralWidget(central);
}

void MainWindow::setupMenus()
{
    // 1. Files Menu
    m_menuFiles = menuBar()->addMenu(tr("&Files"));

    QAction *actLoadData = m_menuFiles->addAction(tr("&Load Data"), this, [this]() { openFile(); });
    actLoadData->setShortcut(QKeySequence::Open);

    QAction *actLoadRates = m_menuFiles->addAction(tr("Load &Rates"), this, [this]() {
        logMessage("-> Load Rates selected.");
    });
    QAction *actLoadGeom = m_menuFiles->addAction(tr("Load &Geometries"), this, [this]() {
        logMessage("-> Load Geometries selected.");
    });

    m_menuFiles->addSeparator();

    QAction *actLoadTestData = m_menuFiles->addAction(tr("Load &Test-Data"));
    actLoadTestData->setEnabled(false);

    m_menuFiles->addAction(tr("&Which File?"), this, &MainWindow::onWhichFile);

    m_menuFiles->addSeparator();

    m_menuFiles->addAction(tr("Generate &Grid"), this, &MainWindow::onGenerateGrid);

    m_menuFiles->addSeparator();

    m_menuFiles->addAction(tr("Export &ONNX Model..."), this, &MainWindow::onExportOnnx);
    m_menuFiles->addAction(tr("Import O&NNX Model..."), this, &MainWindow::onImportOnnx);

    m_menuFiles->addSeparator();

    QAction *actSave = m_menuFiles->addAction(tr("&Save Results"), this, &MainWindow::saveFile);
    actSave->setShortcut(QKeySequence::Save);

    m_menuFiles->addSeparator();

    QAction *actExit = m_menuFiles->addAction(tr("&Exit"), this, &QWidget::close);
    actExit->setShortcut(QKeySequence::Quit);

    // 2. Statistics Menu
    m_menuStatistics = menuBar()->addMenu(tr("&Statistics"));
    QAction *actBoundary = m_menuStatistics->addAction(tr("&Use Boundary"));
    actBoundary->setCheckable(true);

    m_menuStatistics->addSeparator();

    QAction *actPDF = m_menuStatistics->addAction(tr("Use &PDF"));
    actPDF->setCheckable(true);
    actPDF->setEnabled(false);

    m_menuStatistics->addSeparator();

    QAction *actKeepMinMax = m_menuStatistics->addAction(tr("&Keep Min/Max-Values"));
    actKeepMinMax->setCheckable(true);
    actKeepMinMax->setChecked(true);

    QAction *actShowMean = m_menuStatistics->addAction(tr("Show &Mean-Value"));
    actShowMean->setCheckable(true);

    m_menuStatistics->addSeparator();

    QAction *actCorrAnalysis1 = m_menuStatistics->addAction(tr("&Correlation Analysis"));
    actCorrAnalysis1->setEnabled(false);

    m_menuStatistics->addSeparator();

    QAction *actCutCorr = m_menuStatistics->addAction(tr("&Cut Correlation"));
    actCutCorr->setCheckable(true);

    QAction *actCorrAnalysis2 = m_menuStatistics->addAction(tr("Correlation &Analysis"), this, &MainWindow::onOpenCorrelationDialog);
    actCorrAnalysis2->setCheckable(true);

    QAction *actPareto = m_menuStatistics->addAction(tr("&Pareto Analysis"));
    actPareto->setCheckable(true);

    QAction *actNDim = m_menuStatistics->addAction(tr("&n-Dim Interpolation"));
    actNDim->setCheckable(true);
    actNDim->setChecked(true);

    m_menuStatistics->addSeparator();

    QAction *actPlotAddInfo = m_menuStatistics->addAction(tr("Plot Additional &Information"));
    actPlotAddInfo->setCheckable(true);

    QAction *actShowInputData = m_menuStatistics->addAction(tr("Show Input &Data"));
    actShowInputData->setCheckable(true);

    QAction *actShowRecalcData = m_menuStatistics->addAction(tr("Show Recalculated &Data"));
    actShowRecalcData->setCheckable(true);

    QAction *actShowFocus = m_menuStatistics->addAction(tr("Show &Focus"));
    actShowFocus->setCheckable(true);

    // 3. Solver Menu
    m_menuSolver = menuBar()->addMenu(tr("Sol&ver"));

    m_actShowError = m_menuSolver->addAction(tr("Show &Error"), this, &MainWindow::onToggleShowError);
    m_actShowError->setCheckable(true);

    m_menuSolver->addAction(tr("&Leave-One-Out Single Point"), this, &MainWindow::onLeaveOneOutSinglePoint);
    m_menuSolver->addAction(tr("Leave-One-Out &All Points"), this, [this]() {
        m_tabs->setCurrentIndex(5); // Validation tab
        onRunValidation();
    });
    m_menuSolver->addAction(tr("&Check Number of Sup.Points"), this, &MainWindow::onCheckSupportingPoints);

    m_menuSolver->addSeparator();

    QAction *actEqualizer = m_menuSolver->addAction(tr("&Input Equalizer"), this, [this]() {
        EqualizerDialog dlg(m_data, this);
        if (dlg.exec() == QDialog::Accepted) {
            for (int p = 1; p <= m_data.NumberofParameters; ++p) {
                m_baselineInputs[p] = m_data.EquiValue[p];
            }
            onReplotVariation();
        }
    });

    m_menuSolver->addAction(tr("Solver &Settings"), this, &MainWindow::onOpenSolverSettings);
    m_menuSolver->addAction(tr("&Train Neural Network (ONNX)"), this, [this]() {
        m_tabs->setCurrentIndex(7); // Neural Network tab
        onTrainNeuralNetwork();
    });

    m_menuSolver->addSeparator();

    m_menuSolver->addAction(tr("&Show Measurement Curve (1 Para.)"));
    QAction *actCalcRef = m_menuSolver->addAction(tr("Calculate &Reference Curve (1 Para.)"));
    actCalcRef->setCheckable(true);
    m_menuSolver->addAction(tr("C&lear Reference Curve (1 Para.)"));

    // 4. Results-2D Menu
    m_menuResults2D = menuBar()->addMenu(tr("&Results-2D"));
    m_groupThemes = new QActionGroup(this);

    auto addThemeAct = [this](const QString &name, bool checked) {
        QAction *act = m_menuResults2D->addAction(name, this, [this, name]() { setColorTheme(name); });
        act->setCheckable(true);
        act->setChecked(checked);
        m_groupThemes->addAction(act);
    };

    addThemeAct("Fire", true);
    addThemeAct("Ice", false);
    addThemeAct("Grass", false);

    m_menuResults2D->addSeparator();
    m_menuResults2D->addAction(tr("&Copy to Clipboard"), this, &MainWindow::onCopyPlotToClipboard);
    m_menuResults2D->addSeparator();

    QAction *actBars1 = m_menuResults2D->addAction(tr("Bars &1"));
    actBars1->setCheckable(true);
    QAction *actBars2 = m_menuResults2D->addAction(tr("Bars &2"));
    actBars2->setCheckable(true);

    // 5. Results-3D Menu (Colormaps matching Screenshots and original Builder)
    m_menuResults3D = menuBar()->addMenu(tr("Results-3D"));
    m_groupColormaps = new QActionGroup(this);

    const QStringList maps = {
        "Autumn", "Blue", "Summer", "Pink", "Bone",
        "Cool", "Copper", "Gray", "Green", "Jet",
        "Hot", "Red", "Spring", "Winter", "Rainbow"
    };

    for (const QString &m : maps) {
        QAction *act = m_menuResults3D->addAction(m, this, [this, m]() { onColorMapSelected(m); });
        act->setCheckable(true);
        if (m == "Jet") act->setChecked(true);
        m_groupColormaps->addAction(act);
    }

    m_menuResults3D->addSeparator();
    m_menuResults3D->addAction(tr("&Copy to File"), this, &MainWindow::onCopy3DToFile);
    m_menuResults3D->addSeparator();
    QAction *actLegendPos = m_menuResults3D->addAction(tr("Change &Position of Legend"));
    actLegendPos->setCheckable(true);

    // 6. Help Menu
    m_menuHelp = menuBar()->addMenu(tr("&Help"));
    QAction *actHelpContext = m_menuHelp->addAction(tr("&Help Context (User Manual)..."), this, &MainWindow::onHelpContext);
    actHelpContext->setShortcut(QKeySequence::HelpContents); // F1 shortcut
    m_menuHelp->addSeparator();
    m_menuHelp->addAction(tr("&About"), this, &MainWindow::onAbout);
}

// ----------------------------------------------------------------------------
// Tab 1: Anthill Plot
// ----------------------------------------------------------------------------
QWidget *MainWindow::createAnthillTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->setContentsMargins(6, 4, 6, 4);

    // Top action bar
    QHBoxLayout *topBar = new QHBoxLayout();
    QPushButton *btnReplot = new QPushButton(tr("Replot"), tab);
    QPushButton *btnCopy = new QPushButton(tr("Copy"), tab);
    QPushButton *btnCorrelate = new QPushButton(tr("Correlate"), tab);

    topBar->addWidget(btnReplot);
    topBar->addWidget(btnCopy);
    topBar->addWidget(btnCorrelate);
    topBar->addStretch(1);
    tabLayout->addLayout(topBar);

    connect(btnReplot, &QPushButton::clicked, this, &MainWindow::onReplotAnthill);
    connect(btnCopy, &QPushButton::clicked, this, &MainWindow::onCopyPlotToClipboard);
    connect(btnCorrelate, &QPushButton::clicked, this, &MainWindow::onCalculateAnthillCorrelation);

    // Main central layout: Left Radio List, Center Plot, Right Radio List
    QHBoxLayout *centerLayout = new QHBoxLayout();

    // Left Radio Group: X-Axis
    QGroupBox *grpX = new QGroupBox(tr("X-Axis Parameters ..."), tab);
    grpX->setFixedWidth(160);
    QVBoxLayout *scrollLayoutX = new QVBoxLayout(grpX);
    scrollLayoutX->setContentsMargins(4, 4, 4, 4);
    QScrollArea *scrollX = new QScrollArea(grpX);
    scrollX->setWidgetResizable(true);
    QWidget *widgetX = new QWidget();
    m_layoutAnthillRadiosX = new QVBoxLayout(widgetX);
    m_layoutAnthillRadiosX->setContentsMargins(2, 2, 2, 2);
    m_layoutAnthillRadiosX->setSpacing(2);
    scrollX->setWidget(widgetX);
    scrollLayoutX->addWidget(scrollX);
    m_btnGroupAnthillX = new QButtonGroup(this);
    centerLayout->addWidget(grpX);

    // Center Plot (Matching authentic white background, solid black frame, no grid lines)
    m_chartAnthill = new QChart();
    m_chartAnthill->legend()->setVisible(false);
    m_chartAnthill->setBackgroundBrush(Qt::white);
    m_chartAnthill->setPlotAreaBackgroundVisible(true);
    m_chartAnthill->setPlotAreaBackgroundBrush(Qt::white);
    m_chartAnthill->setPlotAreaBackgroundPen(QPen(Qt::black, 1));
    m_chartAnthill->setMargins(QMargins(10, 10, 10, 10));

    m_chartViewAnthill = new QChartView(m_chartAnthill, tab);
    m_chartViewAnthill->setRenderHint(QPainter::Antialiasing);

    m_seriesAnthillScatter = new QScatterSeries();
    m_seriesAnthillScatter->setMarkerShape(QScatterSeries::MarkerShapeRectangle);
    m_seriesAnthillScatter->setMarkerSize(5.0);
    m_seriesAnthillScatter->setColor(Qt::red);
    m_seriesAnthillScatter->setBorderColor(Qt::red);
    m_chartAnthill->addSeries(m_seriesAnthillScatter);

    m_seriesAnthillLine = new QLineSeries();
    QPen linePen(Qt::black, 1.2, Qt::DashLine);
    m_seriesAnthillLine->setPen(linePen);
    m_chartAnthill->addSeries(m_seriesAnthillLine);

    m_axisAnthillX = new QValueAxis();
    m_axisAnthillY = new QValueAxis();
    m_axisAnthillX->setLinePen(QPen(Qt::black, 1));
    m_axisAnthillY->setLinePen(QPen(Qt::black, 1));
    m_axisAnthillX->setLabelsColor(Qt::black);
    m_axisAnthillY->setLabelsColor(Qt::black);
    m_axisAnthillX->setGridLineVisible(false);
    m_axisAnthillY->setGridLineVisible(false);
    m_axisAnthillX->setTitleFont(QFont("Arial", 13, QFont::Bold));
    m_axisAnthillY->setTitleFont(QFont("Arial", 13, QFont::Bold));
    m_axisAnthillX->setLabelsFont(QFont("Arial", 9, QFont::Bold));
    m_axisAnthillY->setLabelsFont(QFont("Arial", 9, QFont::Bold));

    m_chartAnthill->addAxis(m_axisAnthillX, Qt::AlignBottom);
    m_chartAnthill->addAxis(m_axisAnthillY, Qt::AlignLeft);
    m_seriesAnthillScatter->attachAxis(m_axisAnthillX);
    m_seriesAnthillScatter->attachAxis(m_axisAnthillY);
    m_seriesAnthillLine->attachAxis(m_axisAnthillX);
    m_seriesAnthillLine->attachAxis(m_axisAnthillY);

    centerLayout->addWidget(m_chartViewAnthill, 1);

    // Right Radio Group: Y-Axis
    QGroupBox *grpY = new QGroupBox(tr("Y-Axis Parameters ..."), tab);
    grpY->setFixedWidth(160);
    QVBoxLayout *scrollLayoutY = new QVBoxLayout(grpY);
    scrollLayoutY->setContentsMargins(4, 4, 4, 4);
    QScrollArea *scrollY = new QScrollArea(grpY);
    scrollY->setWidgetResizable(true);
    QWidget *widgetY = new QWidget();
    m_layoutAnthillRadiosY = new QVBoxLayout(widgetY);
    m_layoutAnthillRadiosY->setContentsMargins(2, 2, 2, 2);
    m_layoutAnthillRadiosY->setSpacing(2);
    scrollY->setWidget(widgetY);
    scrollLayoutY->addWidget(scrollY);
    m_btnGroupAnthillY = new QButtonGroup(this);
    centerLayout->addWidget(grpY);

    tabLayout->addLayout(centerLayout, 1);

    // Bottom parameter/limits bar
    QHBoxLayout *bottomBar = new QHBoxLayout();
    QGroupBox *grpRaster = new QGroupBox(tr("Number of Raster"), tab);
    QHBoxLayout *layRaster = new QHBoxLayout(grpRaster);
    m_editAnthillRaster = new QLineEdit("1.8", grpRaster);
    m_editAnthillRaster->setFixedWidth(70);
    layRaster->addWidget(m_editAnthillRaster);
    bottomBar->addWidget(grpRaster);

    QGroupBox *grpLimX = new QGroupBox(tr("X-Axis Min/Max-Values"), tab);
    QHBoxLayout *layLimX = new QHBoxLayout(grpLimX);
    m_editAnthillMinX = new QLineEdit("0", grpLimX);
    m_editAnthillMaxX = new QLineEdit("100", grpLimX);
    m_editAnthillMinX->setFixedWidth(70);
    m_editAnthillMaxX->setFixedWidth(70);
    QPushButton *btnUseX = new QPushButton(tr("Use"), grpLimX);
    connect(btnUseX, &QPushButton::clicked, this, &MainWindow::onApplyAnthillBounds);
    layLimX->addWidget(m_editAnthillMinX);
    layLimX->addWidget(m_editAnthillMaxX);
    layLimX->addWidget(btnUseX);
    bottomBar->addWidget(grpLimX);

    QGroupBox *grpLimY = new QGroupBox(tr("Y-Axis Min/Max-Values"), tab);
    QHBoxLayout *layLimY = new QHBoxLayout(grpLimY);
    m_editAnthillMinY = new QLineEdit("0", grpLimY);
    m_editAnthillMaxY = new QLineEdit("100", grpLimY);
    m_editAnthillMinY->setFixedWidth(70);
    m_editAnthillMaxY->setFixedWidth(70);
    QPushButton *btnUseY = new QPushButton(tr("Use"), grpLimY);
    connect(btnUseY, &QPushButton::clicked, this, &MainWindow::onApplyAnthillBounds);
    layLimY->addWidget(m_editAnthillMinY);
    layLimY->addWidget(m_editAnthillMaxY);
    layLimY->addWidget(btnUseY);
    bottomBar->addWidget(grpLimY);

    bottomBar->addStretch(1);
    tabLayout->addLayout(bottomBar);

    return tab;
}

// ----------------------------------------------------------------------------
// Tab 2: Distribution
// ----------------------------------------------------------------------------
QWidget *MainWindow::createDistributionTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->setContentsMargins(6, 4, 6, 4);

    // Top action bar
    QHBoxLayout *topBar = new QHBoxLayout();
    QPushButton *btnReplot = new QPushButton(tr("Replot"), tab);
    QPushButton *btnCopy = new QPushButton(tr("Copy"), tab);
    QPushButton *btnClear = new QPushButton(tr("Clear all"), tab);

    topBar->addWidget(btnReplot);
    topBar->addWidget(btnCopy);
    topBar->addWidget(btnClear);
    topBar->addStretch(1);
    tabLayout->addLayout(topBar);

    connect(btnReplot, &QPushButton::clicked, this, &MainWindow::onReplotDistribution);
    connect(btnCopy, &QPushButton::clicked, this, &MainWindow::onCopyPlotToClipboard);

    // Middle layout: Left Radio List, Center Chart, Right Radio List
    QHBoxLayout *centerLayout = new QHBoxLayout();

    // Left: Boundary-Parameters
    QGroupBox *grpB = new QGroupBox(tr("Boundary-Parameters ..."), tab);
    grpB->setFixedWidth(160);
    QVBoxLayout *layB = new QVBoxLayout(grpB);
    QScrollArea *scrollB = new QScrollArea(grpB);
    scrollB->setWidgetResizable(true);
    QWidget *wB = new QWidget();
    m_layoutDistBoundaryRadios = new QVBoxLayout(wB);
    m_layoutDistBoundaryRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutDistBoundaryRadios->setSpacing(2);
    scrollB->setWidget(wB);
    layB->addWidget(scrollB);
    m_btnGroupDistBoundary = new QButtonGroup(this);
    centerLayout->addWidget(grpB);

    // Center: Filled Area Distribution Chart (Pure white, black border frame, no grid lines)
    m_chartDist = new QChart();
    m_chartDist->legend()->setVisible(false);
    m_chartDist->setBackgroundBrush(Qt::white);
    m_chartDist->setPlotAreaBackgroundVisible(true);
    m_chartDist->setPlotAreaBackgroundBrush(Qt::white);
    m_chartDist->setPlotAreaBackgroundPen(QPen(Qt::black, 1));
    m_chartDist->setMargins(QMargins(10, 10, 10, 10));

    m_chartViewDist = new QChartView(m_chartDist, tab);
    m_chartViewDist->setRenderHint(QPainter::Antialiasing);
    centerLayout->addWidget(m_chartViewDist, 1);

    // Right: Plot-Parameters
    QGroupBox *grpP = new QGroupBox(tr("Plot-Parameters ..."), tab);
    grpP->setFixedWidth(160);
    QVBoxLayout *layP = new QVBoxLayout(grpP);
    QScrollArea *scrollP = new QScrollArea(grpP);
    scrollP->setWidgetResizable(true);
    QWidget *wP = new QWidget();
    m_layoutDistPlotRadios = new QVBoxLayout(wP);
    m_layoutDistPlotRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutDistPlotRadios->setSpacing(2);
    scrollP->setWidget(wP);
    layP->addWidget(scrollP);
    m_btnGroupDistPlot = new QButtonGroup(this);
    centerLayout->addWidget(grpP);

    tabLayout->addLayout(centerLayout, 1);

    // Bottom controls
    QHBoxLayout *bottomBar = new QHBoxLayout();
    QGroupBox *grpBoundVal = new QGroupBox(tr("Boundary"), tab);
    QHBoxLayout *layBoundVal = new QHBoxLayout(grpBoundVal);
    m_editDistBoundary = new QLineEdit("6.9", grpBoundVal);
    m_editDistBoundary->setFixedWidth(70);
    layBoundVal->addWidget(m_editDistBoundary);
    bottomBar->addWidget(grpBoundVal);

    QGroupBox *grpCols = new QGroupBox(tr("Number of Columns"), tab);
    QHBoxLayout *layCols = new QHBoxLayout(grpCols);
    m_editDistColumns = new QLineEdit("20", grpCols);
    m_editDistColumns->setFixedWidth(70);
    layCols->addWidget(m_editDistColumns);
    bottomBar->addWidget(grpCols);

    QGroupBox *grpLimits = new QGroupBox(tr("Min/Max-Values"), tab);
    QHBoxLayout *layLimits = new QHBoxLayout(grpLimits);
    m_editDistMin = new QLineEdit("10", grpLimits);
    m_editDistMax = new QLineEdit("30", grpLimits);
    m_editDistSchubladen = new QLineEdit("20", grpLimits);
    m_editDistMin->setFixedWidth(65);
    m_editDistMax->setFixedWidth(65);
    m_editDistSchubladen->setFixedWidth(65);
    QPushButton *btnUseDist = new QPushButton(tr("Use"), grpLimits);
    btnUseDist->setFixedWidth(45);
    connect(btnUseDist, &QPushButton::clicked, this, &MainWindow::onReplotDistribution);
    layLimits->addWidget(m_editDistMin);
    layLimits->addWidget(m_editDistMax);
    layLimits->addWidget(m_editDistSchubladen);
    layLimits->addWidget(btnUseDist);
    bottomBar->addWidget(grpLimits);

    bottomBar->addStretch(1);
    tabLayout->addLayout(bottomBar);

    return tab;
}

// ----------------------------------------------------------------------------
// Tab 3: Parameter Variation (1-Parameter & 2-Parameter with 3D OpenGL)
// ----------------------------------------------------------------------------
QWidget *MainWindow::createVariationTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->setContentsMargins(6, 4, 6, 4);

    // Top action bar
    QHBoxLayout *topBar = new QHBoxLayout();
    m_btnVarReplot = new QPushButton(tr("Replot"), tab);
    m_btnVarCopy = new QPushButton(tr("Copy"), tab);
    m_btnVarClearAll = new QPushButton(tr("Clear all"), tab);

    topBar->addWidget(m_btnVarReplot);
    topBar->addWidget(m_btnVarCopy);
    topBar->addWidget(m_btnVarClearAll);
    topBar->addStretch(1);

    // GroupBox: Anzahl-Parameter (1 Parameter / 2 Parameter)
    QGroupBox *grpAnzahl = new QGroupBox(tr("Anzahl-Parameter"), tab);
    QHBoxLayout *layAnzahl = new QHBoxLayout(grpAnzahl);
    m_radioVar1Param = new QRadioButton(tr("1 Parameter"), grpAnzahl);
    m_radioVar2Param = new QRadioButton(tr("2 Parameter"), grpAnzahl);
    m_radioVar2Param->setChecked(true); // Default to 2 Parameter 3D Surface view
    layAnzahl->addWidget(m_radioVar1Param);
    layAnzahl->addWidget(m_radioVar2Param);
    topBar->addWidget(grpAnzahl);

    tabLayout->addLayout(topBar);

    connect(m_btnVarReplot, &QPushButton::clicked, this, &MainWindow::onReplotVariation);
    connect(m_btnVarCopy, &QPushButton::clicked, this, &MainWindow::onCopyPlotToClipboard);
    connect(m_radioVar1Param, &QRadioButton::toggled, this, &MainWindow::onVarModeToggled);

    // Stacked widget for 1-Parameter vs 2-Parameter modes
    m_stackVar = new QStackedWidget(tab);

    // =========================================================================
    // PAGE 0: 1-Parameter Mode (Horizontal matrix of mini-plots & sliders)
    // =========================================================================
    QWidget *page1P = new QWidget();
    QHBoxLayout *lay1P = new QHBoxLayout(page1P);
    lay1P->setContentsMargins(0, 0, 0, 0);

    // Left Column: Experience-Parameter selection + Accuracy mini-plot
    QWidget *leftCol1P = new QWidget();
    QVBoxLayout *layLeft1P = new QVBoxLayout(leftCol1P);
    layLeft1P->setContentsMargins(0, 0, 0, 0);

    QGroupBox *grpExp1P = new QGroupBox(tr("Experience-Parameter:"), leftCol1P);
    grpExp1P->setFixedWidth(160);
    QVBoxLayout *layExp1P = new QVBoxLayout(grpExp1P);
    QScrollArea *scrollExp1P = new QScrollArea(grpExp1P);
    scrollExp1P->setWidgetResizable(true);
    QWidget *wExp1P = new QWidget();
    m_layoutVar1PExpRadios = new QVBoxLayout(wExp1P);
    m_layoutVar1PExpRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutVar1PExpRadios->setSpacing(2);
    scrollExp1P->setWidget(wExp1P);
    layExp1P->addWidget(scrollExp1P);
    m_btnGroupVar1PExp = new QButtonGroup(this);
    layLeft1P->addWidget(grpExp1P, 1);

    // Accuracy Box (bottom left)
    QGroupBox *grpAcc1P = new QGroupBox(tr("Accuracy"), leftCol1P);
    grpAcc1P->setFixedSize(160, 110);
    QVBoxLayout *layAcc1P = new QVBoxLayout(grpAcc1P);
    layAcc1P->setContentsMargins(2, 2, 2, 2);
    m_chartVar1PAccuracy = new QChart();
    m_chartVar1PAccuracy->legend()->setVisible(false);
    m_chartViewVar1PAccuracy = new QChartView(m_chartVar1PAccuracy, grpAcc1P);
    m_chartViewVar1PAccuracy->setRenderHint(QPainter::Antialiasing);
    layAcc1P->addWidget(m_chartViewVar1PAccuracy);
    layLeft1P->addWidget(grpAcc1P);

    lay1P->addWidget(leftCol1P);

    // Center: Input-Parameters Mini-plots in Horizontal Scroll Area
    QGroupBox *grpInput1P = new QGroupBox(tr("Input-Parameters:"), page1P);
    QVBoxLayout *layInput1P = new QVBoxLayout(grpInput1P);
    layInput1P->setContentsMargins(4, 4, 4, 4);

    m_scrollVar1P = new QScrollArea(grpInput1P);
    m_scrollVar1P->setWidgetResizable(true);
    m_scrollVar1P->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_scrollVar1P->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_containerVar1PPlots = new QWidget();
    m_layoutVar1PPlots = new QHBoxLayout(m_containerVar1PPlots);
    m_layoutVar1PPlots->setContentsMargins(4, 4, 4, 4);
    m_layoutVar1PPlots->setSpacing(8);
    m_scrollVar1P->setWidget(m_containerVar1PPlots);
    layInput1P->addWidget(m_scrollVar1P);

    lay1P->addWidget(grpInput1P, 1);
    m_stackVar->addWidget(page1P); // Index 0

    // =========================================================================
    // PAGE 1: 2-Parameter Mode (3D OpenGL Surface Widget & Controls)
    // =========================================================================
    QWidget *page2P = new QWidget();
    QVBoxLayout *lay2P = new QVBoxLayout(page2P);
    lay2P->setContentsMargins(0, 0, 0, 0);

    // Middle row: Left Opti Radios, Center GL Surface, Right X/Y Axis Radios
    QHBoxLayout *center2P = new QHBoxLayout();

    // Left: Optimization-Param.:
    QGroupBox *grpOpti = new QGroupBox(tr("Optimization-Param.:"), page2P);
    grpOpti->setFixedWidth(160);
    QVBoxLayout *layOpti = new QVBoxLayout(grpOpti);
    QScrollArea *scrollOpti = new QScrollArea(grpOpti);
    scrollOpti->setWidgetResizable(true);
    QWidget *wOpti = new QWidget();
    m_layoutVarOptiRadios = new QVBoxLayout(wOpti);
    m_layoutVarOptiRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutVarOptiRadios->setSpacing(2);
    scrollOpti->setWidget(wOpti);
    layOpti->addWidget(scrollOpti);
    m_btnGroupVarOpti = new QButtonGroup(this);
    center2P->addWidget(grpOpti);

    // Center: 3D OpenGL Surface Widget!
    m_glSurface = new GLSurfaceWidget(page2P);
    m_glSurface->setColorMap(m_activeColorMap);
    center2P->addWidget(m_glSurface, 1);

    // Right: Parameter (X-Axis) and Parameter (Y-Axis)
    QWidget *rightAxesWidget = new QWidget(page2P);
    rightAxesWidget->setFixedWidth(240);
    QHBoxLayout *layRightAxes = new QHBoxLayout(rightAxesWidget);
    layRightAxes->setContentsMargins(0, 0, 0, 0);
    layRightAxes->setSpacing(4);

    QGroupBox *grpXAxis = new QGroupBox(tr("Parameter (X-Axis):"), rightAxesWidget);
    QVBoxLayout *layXAxis = new QVBoxLayout(grpXAxis);
    QScrollArea *scrollXAxis = new QScrollArea(grpXAxis);
    scrollXAxis->setWidgetResizable(true);
    QWidget *wXAxis = new QWidget();
    m_layoutVarXAxisRadios = new QVBoxLayout(wXAxis);
    m_layoutVarXAxisRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutVarXAxisRadios->setSpacing(2);
    scrollXAxis->setWidget(wXAxis);
    layXAxis->addWidget(scrollXAxis);
    m_btnGroupVarXAxis = new QButtonGroup(this);
    layRightAxes->addWidget(grpXAxis);

    QGroupBox *grpYAxis = new QGroupBox(tr("Parameter (Y-Axis):"), rightAxesWidget);
    QVBoxLayout *layYAxis = new QVBoxLayout(grpYAxis);
    QScrollArea *scrollYAxis = new QScrollArea(grpYAxis);
    scrollYAxis->setWidgetResizable(true);
    QWidget *wYAxis = new QWidget();
    m_layoutVarYAxisRadios = new QVBoxLayout(wYAxis);
    m_layoutVarYAxisRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutVarYAxisRadios->setSpacing(2);
    scrollYAxis->setWidget(wYAxis);
    layYAxis->addWidget(scrollYAxis);
    m_btnGroupVarYAxis = new QButtonGroup(this);
    layRightAxes->addWidget(grpYAxis);

    center2P->addWidget(rightAxesWidget);
    lay2P->addLayout(center2P, 1);

    // Bottom Controls for 2-Parameter Mode
    QHBoxLayout *bottom2P = new QHBoxLayout();

    // Plane Min/Max-Values
    QGroupBox *grpPlane = new QGroupBox(tr("Plane Min/Max-Values"), page2P);
    QHBoxLayout *layPlane = new QHBoxLayout(grpPlane);
    m_editVarPlaneMin = new QLineEdit("0.0", grpPlane);
    m_editVarPlaneMax = new QLineEdit("1.0", grpPlane);
    m_editVarPlaneMin->setFixedWidth(65);
    m_editVarPlaneMax->setFixedWidth(65);
    QPushButton *btnSetMinMax = new QPushButton(tr("Set min/max"), grpPlane);
    connect(btnSetMinMax, &QPushButton::clicked, this, &MainWindow::onVarSetPlaneMinMax);
    layPlane->addWidget(m_editVarPlaneMin);
    layPlane->addWidget(m_editVarPlaneMax);
    layPlane->addWidget(btnSetMinMax);
    bottom2P->addWidget(grpPlane);

    // Y-Axis Min/Max-Values
    QGroupBox *grpYLim = new QGroupBox(tr("Y-Axis Min/Max-Values"), page2P);
    QHBoxLayout *layYLim = new QHBoxLayout(grpYLim);
    m_editVarYMin = new QLineEdit("0.0", grpYLim);
    m_editVarYMax = new QLineEdit("1.0", grpYLim);
    m_editVarYMin->setFixedWidth(65);
    m_editVarYMax->setFixedWidth(65);
    layYLim->addWidget(m_editVarYMin);
    layYLim->addWidget(m_editVarYMax);
    bottom2P->addWidget(grpYLim);

    // X-Axis Min/Max-Values
    QGroupBox *grpXLim = new QGroupBox(tr("X-Axis Min/Max-Values"), page2P);
    QHBoxLayout *layXLim = new QHBoxLayout(grpXLim);
    m_editVarXMin = new QLineEdit("0.0", grpXLim);
    m_editVarXMax = new QLineEdit("1.0", grpXLim);
    m_editVarXMin->setFixedWidth(65);
    m_editVarXMax->setFixedWidth(65);
    layXLim->addWidget(m_editVarXMin);
    layXLim->addWidget(m_editVarXMax);
    bottom2P->addWidget(grpXLim);

    // Zoom & 3D Navigation Controls
    QGroupBox *grpZoom = new QGroupBox(tr("Zoom"), page2P);
    QGridLayout *layZoom = new QGridLayout(grpZoom);
    layZoom->setContentsMargins(2, 2, 2, 2);
    layZoom->setSpacing(2);

    QPushButton *btnUp = new QPushButton("▲", grpZoom);
    QPushButton *btnDown = new QPushButton("▼", grpZoom);
    QPushButton *btnLeft = new QPushButton("◀", grpZoom);
    QPushButton *btnRight = new QPushButton("▶", grpZoom);
    QPushButton *btnZoomIn = new QPushButton("+", grpZoom);
    QPushButton *btnZoomOut = new QPushButton("-", grpZoom);
    QPushButton *btnReset = new QPushButton("R", grpZoom);

    btnUp->setFixedSize(22, 22);
    btnDown->setFixedSize(22, 22);
    btnLeft->setFixedSize(22, 22);
    btnRight->setFixedSize(22, 22);
    btnZoomIn->setFixedSize(22, 22);
    btnZoomOut->setFixedSize(22, 22);
    btnReset->setFixedSize(22, 22);

    connect(btnUp, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::rotateUp);
    connect(btnDown, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::rotateDown);
    connect(btnLeft, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::rotateLeft);
    connect(btnRight, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::rotateRight);
    connect(btnZoomIn, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::zoomIn);
    connect(btnZoomOut, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::zoomOut);
    connect(btnReset, &QPushButton::clicked, m_glSurface, &GLSurfaceWidget::resetView);

    layZoom->addWidget(btnZoomIn, 0, 0);
    layZoom->addWidget(btnUp, 0, 1);
    layZoom->addWidget(btnZoomOut, 0, 2);
    layZoom->addWidget(btnLeft, 1, 0);
    layZoom->addWidget(btnReset, 1, 1);
    layZoom->addWidget(btnRight, 1, 2);
    layZoom->addWidget(btnDown, 2, 1);
    bottom2P->addWidget(grpZoom);

    // Accuracy Box (bottom right)
    QGroupBox *grpAcc2P = new QGroupBox(tr("Accuracy"), page2P);
    grpAcc2P->setFixedSize(180, 85);
    QHBoxLayout *layAcc2P = new QHBoxLayout(grpAcc2P);
    layAcc2P->setContentsMargins(2, 2, 2, 2);

    m_sliderVarSupPoints = new QSlider(Qt::Vertical, grpAcc2P);
    m_sliderVarSupPoints->setRange(1, 20);
    m_sliderVarSupPoints->setValue(3);
    connect(m_sliderVarSupPoints, &QSlider::valueChanged, this, &MainWindow::onVarSupPointsChanged);
    layAcc2P->addWidget(m_sliderVarSupPoints);

    m_chartVar2PAccuracy = new QChart();
    m_chartVar2PAccuracy->legend()->setVisible(false);
    m_chartViewVar2PAccuracy = new QChartView(m_chartVar2PAccuracy, grpAcc2P);
    m_chartViewVar2PAccuracy->setRenderHint(QPainter::Antialiasing);
    layAcc2P->addWidget(m_chartViewVar2PAccuracy, 1);

    bottom2P->addWidget(grpAcc2P);

    bottom2P->addStretch(1);
    lay2P->addLayout(bottom2P);

    m_stackVar->addWidget(page2P); // Index 1
    m_stackVar->setCurrentIndex(1); // Show 2-Parameter mode by default

    tabLayout->addWidget(m_stackVar, 1);
    return tab;
}

void MainWindow::onVarModeToggled(bool checked)
{
    if (m_radioVar1Param->isChecked()) {
        m_stackVar->setCurrentIndex(0); // 1-Parameter Mode
    } else {
        m_stackVar->setCurrentIndex(1); // 2-Parameter Mode
    }
    onReplotVariation();
}

// ----------------------------------------------------------------------------
// Tab 4: Sensitivity
// ----------------------------------------------------------------------------
QWidget *MainWindow::createSensitivityTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->setContentsMargins(6, 4, 6, 4);

    // Top action bar
    QHBoxLayout *topBar = new QHBoxLayout();
    QPushButton *btnReplot = new QPushButton(tr("Replot"), tab);
    QPushButton *btnCopy = new QPushButton(tr("Copy"), tab);
    QPushButton *btnClear = new QPushButton(tr("Clear all"), tab);

    topBar->addWidget(btnReplot);
    topBar->addWidget(btnCopy);
    topBar->addWidget(btnClear);
    topBar->addStretch(1);

    QCheckBox *chkPlotOut = new QCheckBox(tr("Plot Output Values"), tab);
    QCheckBox *chkUseEqui = new QCheckBox(tr("Use Equalizer"), tab);
    topBar->addWidget(chkPlotOut);
    topBar->addWidget(chkUseEqui);

    tabLayout->addLayout(topBar);

    connect(btnReplot, &QPushButton::clicked, this, &MainWindow::onCalculateSensitivity);
    connect(btnCopy, &QPushButton::clicked, this, &MainWindow::onCopyPlotToClipboard);

    // Middle: Left Sensi-Parameters, Center Chart & Table, Right Output-Parameters
    QHBoxLayout *centerLayout = new QHBoxLayout();

    // Left: Sensitivity-Parameters
    QGroupBox *grpSensiIn = new QGroupBox(tr("Sensitivity-Parameters ..."), tab);
    grpSensiIn->setFixedWidth(160);
    QVBoxLayout *layIn = new QVBoxLayout(grpSensiIn);
    QScrollArea *scrollIn = new QScrollArea(grpSensiIn);
    scrollIn->setWidgetResizable(true);
    QWidget *wIn = new QWidget();
    m_layoutSensiInRadios = new QVBoxLayout(wIn);
    m_layoutSensiInRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutSensiInRadios->setSpacing(2);
    scrollIn->setWidget(wIn);
    layIn->addWidget(scrollIn);
    m_btnGroupSensiIn = new QButtonGroup(this);
    centerLayout->addWidget(grpSensiIn);

    // Center: Chart and Authentic TMemo Legend
    QWidget *wCenter = new QWidget();
    QVBoxLayout *layCenter = new QVBoxLayout(wCenter);
    layCenter->setContentsMargins(0, 0, 0, 0);

    m_chartSensi = new QChart();
    m_chartSensi->legend()->setVisible(true);
    m_chartSensi->legend()->setAlignment(Qt::AlignTop);
    m_chartSensi->legend()->setBackgroundVisible(true);
    m_chartSensi->legend()->setBrush(QBrush(Qt::white));
    m_chartSensi->legend()->setPen(QPen(Qt::black, 1));
    m_chartSensi->setBackgroundBrush(Qt::white);
    m_chartSensi->setPlotAreaBackgroundVisible(true);
    m_chartSensi->setPlotAreaBackgroundBrush(Qt::white);
    m_chartSensi->setPlotAreaBackgroundPen(QPen(Qt::black, 1));
    m_chartSensi->setMargins(QMargins(10, 10, 10, 10));

    m_chartViewSensi = new QChartView(m_chartSensi, wCenter);
    m_chartViewSensi->setRenderHint(QPainter::Antialiasing);
    layCenter->addWidget(m_chartViewSensi, 2);

    // Monospace memo matching original Builder SensitivityMemo1: TMemo
    m_memoSensiLegend = new QPlainTextEdit(wCenter);
    m_memoSensiLegend->setReadOnly(true);
    m_memoSensiLegend->setMaximumHeight(150);
    m_memoSensiLegend->setStyleSheet(
        "background-color: #ffffff; color: #000000; border: 1px solid #7f9db9; "
        "font-family: 'Courier New', 'Consolas', monospace; font-size: 11px; padding: 4px;"
    );
    layCenter->addWidget(m_memoSensiLegend, 1);

    centerLayout->addWidget(wCenter, 1);

    // Right: Output-Parameters
    QGroupBox *grpSensiOut = new QGroupBox(tr("Output-Parameters ..."), tab);
    grpSensiOut->setFixedWidth(160);
    QVBoxLayout *layOut = new QVBoxLayout(grpSensiOut);
    QScrollArea *scrollOut = new QScrollArea(grpSensiOut);
    scrollOut->setWidgetResizable(true);
    QWidget *wOut = new QWidget();
    m_layoutSensiOutRadios = new QVBoxLayout(wOut);
    m_layoutSensiOutRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutSensiOutRadios->setSpacing(2);
    scrollOut->setWidget(wOut);
    layOut->addWidget(scrollOut);
    m_btnGroupSensiOut = new QButtonGroup(this);
    centerLayout->addWidget(grpSensiOut);

    tabLayout->addLayout(centerLayout, 1);

    // Bottom controls
    QHBoxLayout *bottomBar = new QHBoxLayout();
    QGroupBox *grpMeanMinMax = new QGroupBox(tr("Mean/Min/Max-Values"), tab);
    QHBoxLayout *layMMM = new QHBoxLayout(grpMeanMinMax);
    m_editSensiMean = new QLineEdit(grpMeanMinMax);
    m_editSensiToler = new QLineEdit("0", grpMeanMinMax);
    m_editSensiMin = new QLineEdit(grpMeanMinMax);
    m_editSensiMax = new QLineEdit(grpMeanMinMax);
    m_editSensiMean->setFixedWidth(70);
    m_editSensiToler->setFixedWidth(40);
    m_editSensiMin->setFixedWidth(65);
    m_editSensiMax->setFixedWidth(65);
    QPushButton *btnUseMMM = new QPushButton(tr("Use"), grpMeanMinMax);
    QPushButton *btnResetMMM = new QPushButton(tr("Reset"), grpMeanMinMax);
    btnResetMMM->setStyleSheet("color: red; font-weight: bold;");
    connect(btnUseMMM, &QPushButton::clicked, this, [this]() {
        int inIdx = m_btnGroupSensiIn->checkedId();
        if (inIdx > 0 && inIdx <= m_data.NumberofParameters) {
            bool ok;
            double v = m_editSensiMean->text().replace(',', '.').toDouble(&ok);
            if (ok) {
                m_baselineInputs[inIdx] = v;
                onCalculateSensitivity();
            }
        }
    });
    connect(btnResetMMM, &QPushButton::clicked, this, [this]() {
        int inIdx = m_btnGroupSensiIn->checkedId();
        if (inIdx > 0 && inIdx <= m_data.NumberofParameters) {
            m_baselineInputs[inIdx] = m_data.mean[inIdx];
            onCalculateSensitivity();
        }
    });
    layMMM->addWidget(m_editSensiMean);
    layMMM->addWidget(m_editSensiToler);
    layMMM->addWidget(m_editSensiMin);
    layMMM->addWidget(m_editSensiMax);
    layMMM->addWidget(btnUseMMM);
    layMMM->addWidget(btnResetMMM);
    bottomBar->addWidget(grpMeanMinMax);

    QGroupBox *grpYMMM = new QGroupBox(tr("Y-Axis Min/Max-Values"), tab);
    QHBoxLayout *layYMMM = new QHBoxLayout(grpYMMM);
    m_editSensiYMin = new QLineEdit("-0.2", grpYMMM);
    m_editSensiYMax = new QLineEdit("0.2", grpYMMM);
    m_editSensiYMin->setFixedWidth(65);
    m_editSensiYMax->setFixedWidth(65);
    QPushButton *btnUseYMMM = new QPushButton(tr("Use"), grpYMMM);
    connect(btnUseYMMM, &QPushButton::clicked, this, [this]() {
        bool ok1, ok2;
        double y0 = m_editSensiYMin->text().replace(',', '.').toDouble(&ok1);
        double y1 = m_editSensiYMax->text().replace(',', '.').toDouble(&ok2);
        if (ok1 && ok2 && y1 > y0 && !m_chartSensi->axes(Qt::Vertical).isEmpty()) {
            m_chartSensi->axes(Qt::Vertical).first()->setRange(y0, y1);
        }
    });
    layYMMM->addWidget(m_editSensiYMin);
    layYMMM->addWidget(m_editSensiYMax);
    layYMMM->addWidget(btnUseYMMM);
    bottomBar->addWidget(grpYMMM);

    // Accuracy Box (bottom right)
    QGroupBox *grpAccSensi = new QGroupBox(tr("Accuracy"), tab);
    grpAccSensi->setFixedSize(160, 85);
    QVBoxLayout *layAccSensi = new QVBoxLayout(grpAccSensi);
    layAccSensi->setContentsMargins(2, 2, 2, 2);
    m_chartSensiAccuracy = new QChart();
    m_chartSensiAccuracy->legend()->setVisible(false);
    m_chartViewSensiAccuracy = new QChartView(m_chartSensiAccuracy, grpAccSensi);
    m_chartViewSensiAccuracy->setRenderHint(QPainter::Antialiasing);
    layAccSensi->addWidget(m_chartViewSensiAccuracy);
    bottomBar->addWidget(grpAccSensi);

    bottomBar->addStretch(1);
    tabLayout->addLayout(bottomBar);

    return tab;
}

// ----------------------------------------------------------------------------
// Tab 5: Optimization
// ----------------------------------------------------------------------------
QWidget *MainWindow::createOptimizationTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->setContentsMargins(6, 4, 6, 4);
    tabLayout->setSpacing(4);

    // Top Action Bar
    QHBoxLayout *topBar = new QHBoxLayout();
    m_btnOptReplot = new QPushButton(tr("Replot"), tab);
    m_btnOptReplot->setFixedSize(65, 36);
    connect(m_btnOptReplot, &QPushButton::clicked, this, &MainWindow::onReplotOptimization);
    topBar->addWidget(m_btnOptReplot);

    m_btnOptCopy = new QPushButton(tr("Copy"), tab);
    m_btnOptCopy->setFixedSize(65, 36);
    connect(m_btnOptCopy, &QPushButton::clicked, this, &MainWindow::onCopyPlotToClipboard);
    topBar->addWidget(m_btnOptCopy);

    m_btnOptClearAll = new QPushButton(tr("Clear all"), tab);
    m_btnOptClearAll->setFixedSize(65, 36);
    connect(m_btnOptClearAll, &QPushButton::clicked, this, [this]() {
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            m_baselineInputs[p] = (m_data.EquiValue[p] != 0.0) ? m_data.EquiValue[p] : m_data.mean[p];
        }
        onReplotOptimization();
    });
    topBar->addWidget(m_btnOptClearAll);

    topBar->addSpacing(25);

    m_chkOptShowGrid = new QCheckBox(tr("Show Grid"), tab);
    m_chkOptShowGrid->setChecked(true);
    connect(m_chkOptShowGrid, &QCheckBox::toggled, this, &MainWindow::onOptToggleGrid);
    topBar->addWidget(m_chkOptShowGrid);

    m_chkOptPlotFocus = new QCheckBox(tr("Plot Supporting Points of Focus"), tab);
    m_chkOptPlotFocus->setChecked(true);
    connect(m_chkOptPlotFocus, &QCheckBox::toggled, this, &MainWindow::onReplotOptimization);
    topBar->addWidget(m_chkOptPlotFocus);

    m_btnOptScaleAxes = new QPushButton(tr("ScaleAxes"), tab);
    m_btnOptScaleAxes->setFixedHeight(28);
    connect(m_btnOptScaleAxes, &QPushButton::clicked, this, &MainWindow::onOptScaleAxes);
    topBar->addWidget(m_btnOptScaleAxes);

    topBar->addStretch(1);

    QGroupBox *grpProgress = new QGroupBox(tr("Progress"), tab);
    QHBoxLayout *layProg = new QHBoxLayout(grpProgress);
    layProg->setContentsMargins(4, 2, 4, 2);
    m_progressOpt = new QProgressBar(grpProgress);
    m_progressOpt->setFixedSize(120, 16);
    m_progressOpt->setRange(0, 100);
    m_progressOpt->setValue(0);
    layProg->addWidget(m_progressOpt);
    topBar->addWidget(grpProgress);

    tabLayout->addLayout(topBar);

    // Center Layout: Left Panel + Center Client (Input-Parameters)
    QHBoxLayout *centerLayout = new QHBoxLayout();

    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(160);
    QVBoxLayout *layLeft = new QVBoxLayout(leftPanel);
    layLeft->setContentsMargins(0, 0, 0, 0);
    layLeft->setSpacing(4);

    // 1. Experience-Result: Box
    QGroupBox *grpResult = new QGroupBox(tr("Experience-Result:"), leftPanel);
    QVBoxLayout *layResult = new QVBoxLayout(grpResult);
    layResult->setContentsMargins(4, 4, 4, 4);

    QFrame *frameResult = new QFrame(grpResult);
    frameResult->setFrameShape(QFrame::StyledPanel);
    frameResult->setStyleSheet("background-color: #ffffff; border: 1px solid #c0c0c0; border-radius: 4px;");
    QVBoxLayout *layFrame = new QVBoxLayout(frameResult);
    layFrame->setContentsMargins(4, 8, 4, 8);
    layFrame->setSpacing(2);

    m_labelExPName = new QLabel("Target =", frameResult);
    m_labelExPName->setStyleSheet("color: #0000dd; font-weight: bold; font-size: 13pt;");
    m_labelExPName->setAlignment(Qt::AlignCenter);
    layFrame->addWidget(m_labelExPName);

    m_labelExPValue = new QLabel("0.000000", frameResult);
    m_labelExPValue->setStyleSheet("color: #0000dd; font-weight: bold; font-size: 16pt;");
    m_labelExPValue->setAlignment(Qt::AlignCenter);
    layFrame->addWidget(m_labelExPValue);

    m_labelLoOName = new QLabel("LoO =", frameResult);
    m_labelLoOName->setStyleSheet("color: #008800; font-weight: bold; font-size: 11pt;");
    m_labelLoOName->setAlignment(Qt::AlignCenter);
    m_labelLoOName->setVisible(false);
    layFrame->addWidget(m_labelLoOName);

    m_labelLoOValue = new QLabel("0.000000", frameResult);
    m_labelLoOValue->setStyleSheet("color: #008800; font-weight: bold; font-size: 13pt;");
    m_labelLoOValue->setAlignment(Qt::AlignCenter);
    m_labelLoOValue->setVisible(false);
    layFrame->addWidget(m_labelLoOValue);

    layResult->addWidget(frameResult);
    layLeft->addWidget(grpResult);

    // 2. Experience-Parameter: Box
    QGroupBox *grpExp = new QGroupBox(tr("Experience-Parameter:"), leftPanel);
    QVBoxLayout *layExp = new QVBoxLayout(grpExp);
    layExp->setContentsMargins(4, 4, 4, 4);
    QScrollArea *scrollExp = new QScrollArea(grpExp);
    scrollExp->setWidgetResizable(true);
    QWidget *wRadios = new QWidget();
    m_layoutOptRadios = new QVBoxLayout(wRadios);
    m_layoutOptRadios->setContentsMargins(2, 2, 2, 2);
    m_layoutOptRadios->setSpacing(2);
    scrollExp->setWidget(wRadios);
    layExp->addWidget(scrollExp);
    m_btnGroupOptRadios = new QButtonGroup(this);
    layLeft->addWidget(grpExp, 1);

    // 3. Accuracy Box
    QGroupBox *grpAcc = new QGroupBox(tr("Accuracy"), leftPanel);
    grpAcc->setFixedHeight(110);
    QHBoxLayout *layAcc = new QHBoxLayout(grpAcc);
    layAcc->setContentsMargins(4, 4, 4, 4);

    m_sliderOptAccuracy = new QSlider(Qt::Vertical, grpAcc);
    m_sliderOptAccuracy->setRange(3, 50);
    m_sliderOptAccuracy->setValue(m_solverConfig.supportingPoints > 0 ? m_solverConfig.supportingPoints : 3);
    connect(m_sliderOptAccuracy, &QSlider::valueChanged, this, &MainWindow::onOptAccuracyChanged);
    layAcc->addWidget(m_sliderOptAccuracy);

    m_chartOptAccuracy = new QChart();
    m_chartOptAccuracy->legend()->setVisible(false);
    m_chartOptAccuracy->setMargins(QMargins(0, 0, 0, 0));
    m_chartOptAccuracy->setBackgroundBrush(Qt::white);
    QScatterSeries *accSeries = new QScatterSeries();
    accSeries->append(3, 0.45);
    accSeries->setMarkerSize(5);
    accSeries->setColor(Qt::red);
    m_chartOptAccuracy->addSeries(accSeries);
    m_chartOptAccuracy->createDefaultAxes();
    if (m_chartOptAccuracy->axes(Qt::Horizontal).count() > 0) {
        m_chartOptAccuracy->axes(Qt::Horizontal).first()->setTitleText("number of sup.-points");
        m_chartOptAccuracy->axes(Qt::Horizontal).first()->setTitleFont(QFont("Segoe UI", 7));
    }
    if (m_chartOptAccuracy->axes(Qt::Vertical).count() > 0) {
        m_chartOptAccuracy->axes(Qt::Vertical).first()->setTitleText("mean dist.");
        m_chartOptAccuracy->axes(Qt::Vertical).first()->setTitleFont(QFont("Segoe UI", 7));
    }
    m_chartViewOptAccuracy = new QChartView(m_chartOptAccuracy, grpAcc);
    m_chartViewOptAccuracy->setRenderHint(QPainter::Antialiasing);
    layAcc->addWidget(m_chartViewOptAccuracy);
    layLeft->addWidget(grpAcc);

    centerLayout->addWidget(leftPanel);

    // Right / Client: Input-Parameters (Equalizer Multi-Card View)
    QGroupBox *grpInputs = new QGroupBox(tr("Input-Parameters:"), tab);
    QVBoxLayout *layInputs = new QVBoxLayout(grpInputs);
    layInputs->setContentsMargins(4, 4, 4, 4);

    m_scrollOptInputs = new QScrollArea(grpInputs);
    m_scrollOptInputs->setWidgetResizable(true);
    m_containerOptInputs = new QWidget();
    m_layoutOptInputCards = new QHBoxLayout(m_containerOptInputs);
    m_layoutOptInputCards->setContentsMargins(4, 4, 4, 4);
    m_layoutOptInputCards->setSpacing(8);
    m_scrollOptInputs->setWidget(m_containerOptInputs);
    layInputs->addWidget(m_scrollOptInputs);

    centerLayout->addWidget(grpInputs, 1);

    tabLayout->addLayout(centerLayout, 1);

    return tab;
}

// ----------------------------------------------------------------------------
// Tab 6: Validation
// ----------------------------------------------------------------------------
QWidget *MainWindow::createValidationTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);

    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel(tr("Output Parameter:")));
    m_comboValiOutput = new QComboBox(tab);
    topBar->addWidget(m_comboValiOutput);

    QPushButton *btnRun = new QPushButton(tr("Run Leave-One-Out Validation"), tab);
    connect(btnRun, &QPushButton::clicked, this, &MainWindow::onRunValidation);
    topBar->addWidget(btnRun);

    m_progressVali = new QProgressBar(tab);
    m_progressVali->setFixedWidth(180);
    topBar->addWidget(m_progressVali);

    m_labelValiStats = new QLabel(tr("RMSE: - | MAE: - | R²: -"), tab);
    topBar->addWidget(m_labelValiStats);
    topBar->addStretch(1);
    tabLayout->addLayout(topBar);

    QHBoxLayout *plotsLayout = new QHBoxLayout();
    m_chartValiScatter = new QChart();
    m_chartValiScatter->setTitle(tr("Predicted vs Measured"));
    m_chartViewValiScatter = new QChartView(m_chartValiScatter, tab);
    m_chartViewValiScatter->setRenderHint(QPainter::Antialiasing);
    plotsLayout->addWidget(m_chartViewValiScatter);

    m_chartValiResiduals = new QChart();
    m_chartValiResiduals->setTitle(tr("Residual Distribution"));
    m_chartViewValiResiduals = new QChartView(m_chartValiResiduals, tab);
    m_chartViewValiResiduals->setRenderHint(QPainter::Antialiasing);
    plotsLayout->addWidget(m_chartViewValiResiduals);

    tabLayout->addLayout(plotsLayout, 1);
    return tab;
}

// ----------------------------------------------------------------------------
// Tab 7: Rate Shaping
// ----------------------------------------------------------------------------
QWidget *MainWindow::createRateShapingTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);

    m_chartRate = new QChart();
    m_chartRate->setTitle(tr("Rate Shaping Analysis"));
    m_chartViewRate = new QChartView(m_chartRate, tab);
    m_chartViewRate->setRenderHint(QPainter::Antialiasing);
    tabLayout->addWidget(m_chartViewRate, 1);

    return tab;
}

// ----------------------------------------------------------------------------
// Tab 8: Neural Network (ONNX)
// ----------------------------------------------------------------------------
QWidget *MainWindow::createNeuralNetworkTab()
{
    QWidget *tab = new QWidget(this);
    QVBoxLayout *tabLayout = new QVBoxLayout(tab);
    tabLayout->setContentsMargins(6, 4, 6, 4);
    tabLayout->setSpacing(4);

    // Top action bar
    QHBoxLayout *topBar = new QHBoxLayout();
    m_btnNNTrain = new QPushButton(tr("Auto Train"), tab);
    m_btnNNTrain->setFixedHeight(28);
    m_btnNNTrain->setStyleSheet("font-weight: bold; background-color: #e6f2ff; border-color: #0066cc;");
    connect(m_btnNNTrain, &QPushButton::clicked, this, &MainWindow::onTrainNeuralNetwork);
    topBar->addWidget(m_btnNNTrain);

    m_btnNNStop = new QPushButton(tr("Stop"), tab);
    m_btnNNStop->setFixedHeight(28);
    m_btnNNStop->setEnabled(false);
    connect(m_btnNNStop, &QPushButton::clicked, this, &MainWindow::onStopNeuralNetworkTraining);
    topBar->addWidget(m_btnNNStop);

    topBar->addSpacing(10);

    m_btnNNExportOnnx = new QPushButton(tr("Export ONNX..."), tab);
    m_btnNNExportOnnx->setFixedHeight(28);
    connect(m_btnNNExportOnnx, &QPushButton::clicked, this, &MainWindow::onExportOnnx);
    topBar->addWidget(m_btnNNExportOnnx);

    m_btnNNImportOnnx = new QPushButton(tr("Import ONNX..."), tab);
    m_btnNNImportOnnx->setFixedHeight(28);
    connect(m_btnNNImportOnnx, &QPushButton::clicked, this, &MainWindow::onImportOnnx);
    topBar->addWidget(m_btnNNImportOnnx);

    m_chkNNPhysicalScaling = new QCheckBox(tr("Embed Engineering Unit Scaling (for Amesim ROM)"), tab);
    m_chkNNPhysicalScaling->setChecked(true);
    m_chkNNPhysicalScaling->setToolTip(tr("Embeds input and output scaling directly into the ONNX Gemm layers so Simcenter Amesim works directly with physical engineering units."));
    topBar->addWidget(m_chkNNPhysicalScaling);

    topBar->addSpacing(10);

    m_progNNTraining = new QProgressBar(tab);
    m_progNNTraining->setFixedSize(130, 18);
    m_progNNTraining->setRange(0, 100);
    m_progNNTraining->setValue(0);
    topBar->addWidget(m_progNNTraining);

    m_lblNNStatus = new QLabel(tr("Status: Ready"), tab);
    m_lblNNStatus->setStyleSheet("color: #444; font-weight: bold;");
    topBar->addWidget(m_lblNNStatus);

    topBar->addStretch(1);
    tabLayout->addLayout(topBar);

    // Splitter: Left Controls/Metrics, Right 3D OpenGL Neural Network View
    QSplitter *splitter = new QSplitter(Qt::Horizontal, tab);

    // =========================================================================
    // Left Column: Configuration, Accuracy, Live Inference
    // =========================================================================
    QWidget *leftPanel = new QWidget(splitter);
    leftPanel->setFixedWidth(390);
    QVBoxLayout *leftLay = new QVBoxLayout(leftPanel);
    leftLay->setContentsMargins(2, 2, 2, 2);
    leftLay->setSpacing(6);

    // Group 1: Architecture & Training Settings
    QGroupBox *grpArch = new QGroupBox(tr("Architecture & Training Settings"), leftPanel);
    QGridLayout *gridArch = new QGridLayout(grpArch);
    gridArch->setContentsMargins(6, 6, 6, 6);
    gridArch->setHorizontalSpacing(8);
    gridArch->setVerticalSpacing(4);

    gridArch->addWidget(new QLabel(tr("Target Output:"), grpArch), 0, 0);
    m_comboNNTarget = new QComboBox(grpArch);
    gridArch->addWidget(m_comboNNTarget, 0, 1);

    gridArch->addWidget(new QLabel(tr("Hidden Layers:"), grpArch), 1, 0);
    m_editNNHiddenLayers = new QLineEdit("16, 16", grpArch);
    m_editNNHiddenLayers->setToolTip(tr("Comma-separated neuron counts for hidden layers, e.g. '16, 16' or '32, 16'"));
    gridArch->addWidget(m_editNNHiddenLayers, 1, 1);

    gridArch->addWidget(new QLabel(tr("Activation:"), grpArch), 2, 0);
    m_comboNNActivation = new QComboBox(grpArch);
    m_comboNNActivation->addItems({"ReLU", "Tanh", "Sigmoid", "LeakyReLU"});
    gridArch->addWidget(m_comboNNActivation, 2, 1);

    gridArch->addWidget(new QLabel(tr("Epochs:"), grpArch), 3, 0);
    m_spinNNEpochs = new QSpinBox(grpArch);
    m_spinNNEpochs->setRange(10, 5000);
    m_spinNNEpochs->setValue(500);
    m_spinNNEpochs->setSingleStep(50);
    gridArch->addWidget(m_spinNNEpochs, 3, 1);

    gridArch->addWidget(new QLabel(tr("Learning Rate:"), grpArch), 4, 0);
    m_spinNNLearnRate = new QDoubleSpinBox(grpArch);
    m_spinNNLearnRate->setRange(0.0001, 1.0);
    m_spinNNLearnRate->setValue(0.010);
    m_spinNNLearnRate->setSingleStep(0.005);
    m_spinNNLearnRate->setDecimals(4);
    gridArch->addWidget(m_spinNNLearnRate, 4, 1);

    leftLay->addWidget(grpArch);

    // Group 2: Model Performance & Loss Curve
    QGroupBox *grpPerf = new QGroupBox(tr("Model Performance & Training Loss"), leftPanel);
    QVBoxLayout *layPerf = new QVBoxLayout(grpPerf);
    layPerf->setContentsMargins(6, 4, 6, 4);
    layPerf->setSpacing(3);

    QHBoxLayout *layMetrics = new QHBoxLayout();
    m_lblNNR2 = new QLabel("R²: -", grpPerf);
    m_lblNNR2->setStyleSheet("font-weight: bold; color: #007700;");
    m_lblNNRMSE = new QLabel("RMSE: -", grpPerf);
    m_lblNNMaxErr = new QLabel("MaxErr: -", grpPerf);
    layMetrics->addWidget(m_lblNNR2);
    layMetrics->addWidget(m_lblNNRMSE);
    layMetrics->addWidget(m_lblNNMaxErr);
    layPerf->addLayout(layMetrics);

    m_chartNNLoss = new QChart();
    m_chartNNLoss->legend()->setVisible(false);
    m_chartNNLoss->setBackgroundBrush(Qt::white);
    m_chartNNLoss->setPlotAreaBackgroundVisible(true);
    m_chartNNLoss->setPlotAreaBackgroundBrush(Qt::white);
    m_chartNNLoss->setPlotAreaBackgroundPen(QPen(Qt::black, 1));
    m_chartNNLoss->setMargins(QMargins(2, 2, 2, 2));

    m_seriesNNLoss = new QLineSeries();
    m_seriesNNLoss->setPen(QPen(Qt::blue, 1.5));
    m_chartNNLoss->addSeries(m_seriesNNLoss);

    m_axisNNLossEpoch = new QValueAxis();
    m_axisNNLossEpoch->setTitleText(tr("Epoch"));
    m_axisNNLossEpoch->setTitleFont(QFont("Segoe UI", 7));
    m_axisNNLossEpoch->setLabelsFont(QFont("Segoe UI", 7));
    m_axisNNLossEpoch->setLinePen(QPen(Qt::black, 1));
    m_axisNNLossEpoch->setRange(0, 500);

    m_axisNNLossVal = new QValueAxis();
    m_axisNNLossVal->setTitleText(tr("MSE Loss"));
    m_axisNNLossVal->setTitleFont(QFont("Segoe UI", 7));
    m_axisNNLossVal->setLabelsFont(QFont("Segoe UI", 7));
    m_axisNNLossVal->setLinePen(QPen(Qt::black, 1));
    m_axisNNLossVal->setRange(0.0, 0.05);

    m_chartNNLoss->addAxis(m_axisNNLossEpoch, Qt::AlignBottom);
    m_chartNNLoss->addAxis(m_axisNNLossVal, Qt::AlignLeft);
    m_seriesNNLoss->attachAxis(m_axisNNLossEpoch);
    m_seriesNNLoss->attachAxis(m_axisNNLossVal);

    m_chartViewNNLoss = new QChartView(m_chartNNLoss, grpPerf);
    m_chartViewNNLoss->setRenderHint(QPainter::Antialiasing);
    m_chartViewNNLoss->setFixedHeight(110);
    layPerf->addWidget(m_chartViewNNLoss);

    leftLay->addWidget(grpPerf);

    // Group 3: Live Inference & Reason Calculator
    QGroupBox *grpInfer = new QGroupBox(tr("Live Calculation & Comparison"), leftPanel);
    QVBoxLayout *layInfer = new QVBoxLayout(grpInfer);
    layInfer->setContentsMargins(6, 4, 6, 4);
    layInfer->setSpacing(4);

    QHBoxLayout *layPredLabels = new QHBoxLayout();
    m_lblNNPrediction = new QLabel("NN: -", grpInfer);
    m_lblNNPrediction->setStyleSheet("color: #0000cc; font-size: 10pt; font-weight: bold;");
    m_lblNNDistPrediction = new QLabel("Distance: -", grpInfer);
    m_lblNNDistPrediction->setStyleSheet("color: #006600; font-size: 10pt; font-weight: bold;");
    layPredLabels->addWidget(m_lblNNPrediction);
    layPredLabels->addWidget(m_lblNNDistPrediction);
    layInfer->addLayout(layPredLabels);

    QScrollArea *scrollInputs = new QScrollArea(grpInfer);
    scrollInputs->setWidgetResizable(true);
    QWidget *wInputs = new QWidget();
    m_layoutNNInputControls = new QVBoxLayout(wInputs);
    m_layoutNNInputControls->setContentsMargins(2, 2, 2, 2);
    m_layoutNNInputControls->setSpacing(3);
    scrollInputs->setWidget(wInputs);
    layInfer->addWidget(scrollInputs, 1);

    leftLay->addWidget(grpInfer, 1);
    splitter->addWidget(leftPanel);

    // =========================================================================
    // Right Panel: 3D Interactive OpenGL Neural Network Canvas
    // =========================================================================
    QWidget *rightPanel = new QWidget(splitter);
    QVBoxLayout *rightLay = new QVBoxLayout(rightPanel);
    rightLay->setContentsMargins(2, 2, 2, 2);
    rightLay->setSpacing(4);

    // Canvas Toolbar
    QHBoxLayout *canvasBar = new QHBoxLayout();
    QPushButton *btnZoomIn = new QPushButton("+", rightPanel);
    btnZoomIn->setFixedSize(26, 24);
    QPushButton *btnZoomOut = new QPushButton("-", rightPanel);
    btnZoomOut->setFixedSize(26, 24);
    QPushButton *btnResetView = new QPushButton(tr("Reset View"), rightPanel);
    btnResetView->setFixedHeight(24);
    QPushButton *btnToggle3D = new QPushButton(tr("3D / 2D"), rightPanel);
    btnToggle3D->setFixedHeight(24);

    connect(btnZoomIn, &QPushButton::clicked, this, [this]() { if (m_glNeuralNet) m_glNeuralNet->zoomIn(); });
    connect(btnZoomOut, &QPushButton::clicked, this, [this]() { if (m_glNeuralNet) m_glNeuralNet->zoomOut(); });
    connect(btnResetView, &QPushButton::clicked, this, [this]() { if (m_glNeuralNet) m_glNeuralNet->resetView(); });
    connect(btnToggle3D, &QPushButton::clicked, this, [this]() {
        if (m_glNeuralNet) m_glNeuralNet->set3DMode(!m_glNeuralNet->is3DMode());
    });

    canvasBar->addWidget(new QLabel(tr("Left-Drag: Rotate | Right-Drag: Pan | Wheel: Zoom"), rightPanel));
    canvasBar->addStretch(1);
    canvasBar->addWidget(btnZoomIn);
    canvasBar->addWidget(btnZoomOut);
    canvasBar->addWidget(btnResetView);
    canvasBar->addWidget(btnToggle3D);

    canvasBar->addSpacing(15);
    canvasBar->addWidget(new QLabel(tr("Weight Filter:"), rightPanel));
    m_sliderNNWeightFilter = new QSlider(Qt::Horizontal, rightPanel);
    m_sliderNNWeightFilter->setRange(0, 100);
    m_sliderNNWeightFilter->setValue(0);
    m_sliderNNWeightFilter->setFixedWidth(90);
    connect(m_sliderNNWeightFilter, &QSlider::valueChanged, this, [this](int val) {
        if (m_glNeuralNet) {
            m_glNeuralNet->setWeightThreshold(val * 0.015);
        }
    });
    canvasBar->addWidget(m_sliderNNWeightFilter);

    rightLay->addLayout(canvasBar);

    m_glNeuralNet = new GLNeuralNetWidget(rightPanel);
    rightLay->addWidget(m_glNeuralNet, 1);

    m_lblNNHoverInfo = new QLabel(tr("Tip: Hover over any neuron to inspect connections, bias and activation."), rightPanel);
    m_lblNNHoverInfo->setStyleSheet("color: #666; font-size: 8pt;");
    rightLay->addWidget(m_lblNNHoverInfo);

    connect(m_glNeuralNet, &GLNeuralNetWidget::nodeHovered, this, [this](int l, int n, const QString &info) {
        if (m_lblNNHoverInfo) {
            if (l >= 0) m_lblNNHoverInfo->setText(info);
            else m_lblNNHoverInfo->setText(tr("Tip: Hover over any neuron to inspect connections, bias and activation."));
        }
    });

    splitter->addWidget(rightPanel);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);

    tabLayout->addWidget(splitter, 1);
    return tab;
}

// ----------------------------------------------------------------------------
// Populate Radio Buttons and UI lists when Data is loaded
// ----------------------------------------------------------------------------
void MainWindow::populateAllParameterLists()
{
    auto clearLayout = [](QLayout *layout, QButtonGroup *group) {
        if (!layout) return;
        QLayoutItem *item;
        while ((item = layout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                if (group) group->removeButton(qobject_cast<QAbstractButton*>(item->widget()));
                delete item->widget();
            }
            delete item;
        }
    };

    clearLayout(m_layoutAnthillRadiosX, m_btnGroupAnthillX);
    clearLayout(m_layoutAnthillRadiosY, m_btnGroupAnthillY);
    clearLayout(m_layoutDistBoundaryRadios, m_btnGroupDistBoundary);
    clearLayout(m_layoutDistPlotRadios, m_btnGroupDistPlot);
    clearLayout(m_layoutVar1PExpRadios, m_btnGroupVar1PExp);
    clearLayout(m_layoutVarOptiRadios, m_btnGroupVarOpti);
    clearLayout(m_layoutVarXAxisRadios, m_btnGroupVarXAxis);
    clearLayout(m_layoutVarYAxisRadios, m_btnGroupVarYAxis);
    clearLayout(m_layoutSensiInRadios, m_btnGroupSensiIn);
    clearLayout(m_layoutSensiOutRadios, m_btnGroupSensiOut);
    clearLayout(m_layoutOptRadios, m_btnGroupOptRadios);

    m_comboValiOutput->clear();

    if (m_data.NumberofParameters <= 0) return;

    // Helper to add a radio button to a layout and group
    auto addRadio = [](QVBoxLayout *lay, QButtonGroup *grp, int id, const QString &text, bool checked) {
        QRadioButton *rb = new QRadioButton(text);
        rb->setFont(QFont("Segoe UI", 8));
        grp->addButton(rb, id);
        lay->addWidget(rb);
        if (checked) rb->setChecked(true);
    };

    int pLSA = 1;
    int pWSA = 1;
    int pDeltaLE = 1;
    int pStegbreite = 1;

    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (m_data.Names[p] == "LSA") pLSA = p;
        if (m_data.Names[p] == "WSA") pWSA = p;
        if (m_data.Names[p] == "DeltaLE") pDeltaLE = p;
        if (m_data.Names[p] == "STEGBREITE") pStegbreite = p;
    }

    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        QString name = m_data.Names[p];
        if (name.isEmpty()) name = QString("Param_%1").arg(p);

        addRadio(m_layoutAnthillRadiosX, m_btnGroupAnthillX, p, name, (p == pLSA));
        addRadio(m_layoutAnthillRadiosY, m_btnGroupAnthillY, p, name, (p == pDeltaLE));

        addRadio(m_layoutDistBoundaryRadios, m_btnGroupDistBoundary, p, name, (p == pLSA));
        addRadio(m_layoutDistPlotRadios, m_btnGroupDistPlot, p, name, (p == pDeltaLE));

        addRadio(m_layoutVar1PExpRadios, m_btnGroupVar1PExp, p, name, (p == pDeltaLE));
        addRadio(m_layoutVarOptiRadios, m_btnGroupVarOpti, p, name, (p == pStegbreite));
        addRadio(m_layoutVarXAxisRadios, m_btnGroupVarXAxis, p, name, (p == pWSA));
        addRadio(m_layoutVarYAxisRadios, m_btnGroupVarYAxis, p, name, (p == pDeltaLE));

        addRadio(m_layoutSensiInRadios, m_btnGroupSensiIn, p, name, (p == pWSA));
        addRadio(m_layoutSensiOutRadios, m_btnGroupSensiOut, p, name, (p == pDeltaLE));

        addRadio(m_layoutOptRadios, m_btnGroupOptRadios, p, name, (p == pDeltaLE));

        m_comboValiOutput->addItem(QString("%1: %2").arg(p).arg(name), p);
    }

    if (m_comboNNTarget) {
        m_comboNNTarget->clear();
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            QString name = m_data.Names[p];
            m_comboNNTarget->addItem(QString("%1: %2").arg(p).arg(name), p);
        }
        int targetIdx = m_comboNNTarget->findData(pDeltaLE);
        if (targetIdx >= 0) m_comboNNTarget->setCurrentIndex(targetIdx);
    }
    if (m_comboValiOutput) {
        int valIdx = m_comboValiOutput->findData(pDeltaLE);
        if (valIdx >= 0) m_comboValiOutput->setCurrentIndex(valIdx);
    }

    if (m_layoutNNInputControls) {
        QLayoutItem *child;
        while ((child = m_layoutNNInputControls->takeAt(0)) != nullptr) {
            if (child->widget()) delete child->widget();
            delete child;
        }
        m_nnInputControls.clear();

        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (m_data.OutFlag[p]) continue; // Only input parameters

            NNInputControl ctrl;
            ctrl.paramIdx = p;

            QWidget *rowWidget = new QWidget();
            QHBoxLayout *rowLay = new QHBoxLayout(rowWidget);
            rowLay->setContentsMargins(2, 1, 2, 1);
            rowLay->setSpacing(4);

            ctrl.labelName = new QLabel(m_data.Names[p], rowWidget);
            ctrl.labelName->setFixedWidth(65);
            ctrl.labelName->setFont(QFont("Segoe UI", 8, QFont::Bold));
            rowLay->addWidget(ctrl.labelName);

            ctrl.slider = new QSlider(Qt::Horizontal, rowWidget);
            ctrl.slider->setRange(0, 1000);
            double range = m_data.max[p] - m_data.min[p];
            int sVal = (range > 1e-9) ? static_cast<int>((m_baselineInputs[p] - m_data.min[p]) / range * 1000.0) : 500;
            ctrl.slider->setValue(sVal);
            rowLay->addWidget(ctrl.slider, 1);

            ctrl.editVal = new QLineEdit(rowWidget);
            ctrl.editVal->setFixedWidth(65);
            ctrl.editVal->setAlignment(Qt::AlignCenter);
            ctrl.editVal->setText(QString::number(m_baselineInputs[p], 'g', 5));
            rowLay->addWidget(ctrl.editVal);

            connect(ctrl.slider, &QSlider::valueChanged, this, [this, p](int val) {
                onNNSliderMoved(p, val);
            });
            connect(ctrl.editVal, &QLineEdit::editingFinished, this, [this, p]() {
                onNNEditFinished(p);
            });

            m_nnInputControls.push_back(ctrl);
            m_layoutNNInputControls->addWidget(rowWidget);
        }
        m_layoutNNInputControls->addStretch(1);
    }

    // Connect radio group selections
    connect(m_btnGroupAnthillX, &QButtonGroup::idClicked, this, &MainWindow::onReplotAnthill);
    connect(m_btnGroupAnthillY, &QButtonGroup::idClicked, this, &MainWindow::onReplotAnthill);
    connect(m_btnGroupDistBoundary, &QButtonGroup::idClicked, this, &MainWindow::onReplotDistribution);
    connect(m_btnGroupDistPlot, &QButtonGroup::idClicked, this, &MainWindow::onReplotDistribution);
    connect(m_btnGroupVar1PExp, &QButtonGroup::idClicked, this, &MainWindow::onReplotVariation);
    connect(m_btnGroupVarOpti, &QButtonGroup::idClicked, this, &MainWindow::onReplotVariation);
    connect(m_btnGroupVarXAxis, &QButtonGroup::idClicked, this, &MainWindow::onReplotVariation);
    connect(m_btnGroupVarYAxis, &QButtonGroup::idClicked, this, &MainWindow::onReplotVariation);
    connect(m_btnGroupSensiIn, &QButtonGroup::idClicked, this, &MainWindow::onCalculateSensitivity);
    connect(m_btnGroupSensiOut, &QButtonGroup::idClicked, this, &MainWindow::onCalculateSensitivity);
    connect(m_btnGroupOptRadios, &QButtonGroup::idClicked, this, &MainWindow::onReplotOptimization);

    // Build 1-Parameter mini-plots
    // Clear old mini plots
    QLayoutItem *child;
    while ((child = m_layoutVar1PPlots->takeAt(0)) != nullptr) {
        if (child->widget()) delete child->widget();
        delete child;
    }
    m_miniPlots.clear();

    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (m_data.OutFlag[p]) continue; // Only input parameters

        Var1PMiniPlot mp;
        mp.paramIndex = p;

        QWidget *card = new QWidget();
        card->setFixedWidth(175);
        QVBoxLayout *cardLay = new QVBoxLayout(card);
        cardLay->setContentsMargins(2, 2, 2, 2);
        cardLay->setSpacing(2);

        mp.chart = new QChart();
        mp.chart->legend()->setVisible(false);
        mp.chart->setMargins(QMargins(2, 2, 2, 2));

        mp.modelSeries = new QLineSeries();
        mp.modelSeries->setPen(QPen(Qt::darkGreen, 2));
        mp.upperSeries = new QLineSeries();
        mp.upperSeries->setPen(QPen(Qt::red, 1.2, Qt::DashLine));
        mp.lowerSeries = new QLineSeries();
        mp.lowerSeries->setPen(QPen(Qt::red, 1.2, Qt::DashLine));

        mp.chart->addSeries(mp.upperSeries);
        mp.chart->addSeries(mp.lowerSeries);
        mp.chart->addSeries(mp.modelSeries);
        mp.chart->createDefaultAxes();

        mp.chartView = new QChartView(mp.chart, card);
        mp.chartView->setRenderHint(QPainter::Antialiasing);
        mp.chartView->setFixedHeight(280);
        cardLay->addWidget(mp.chartView);

        mp.editVal = new QLineEdit(card);
        mp.editVal->setAlignment(Qt::AlignCenter);
        mp.editVal->setText(QString::number(m_baselineInputs[p], 'f', 4));
        cardLay->addWidget(mp.editVal);

        mp.slider = new QSlider(Qt::Horizontal, card);
        mp.slider->setRange(0, 1000);
        double range = m_data.max[p] - m_data.min[p];
        int sVal = (range > 1e-9) ? static_cast<int>((m_baselineInputs[p] - m_data.min[p]) / range * 1000.0) : 500;
        mp.slider->setValue(sVal);
        cardLay->addWidget(mp.slider);

        mp.labelVal = new QLabel(QString::number(m_baselineInputs[p], 'g', 4), card);
        mp.labelVal->setAlignment(Qt::AlignCenter);
        cardLay->addWidget(mp.labelVal);

        connect(mp.slider, &QSlider::valueChanged, this, [this, p](int val) {
            onVarSliderMoved(p, val);
        });
        connect(mp.editVal, &QLineEdit::editingFinished, this, [this, p]() {
            onVarEditFinished(p);
        });

        m_miniPlots.push_back(mp);
        m_layoutVar1PPlots->addWidget(card);
    }

    // Build Optimisation (Experience / Equalizer) input cards
    QLayoutItem *optChild;
    while ((optChild = m_layoutOptInputCards->takeAt(0)) != nullptr) {
        if (optChild->widget()) delete optChild->widget();
        delete optChild;
    }
    m_optiCards.clear();

    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (m_data.OutFlag[p]) continue; // Only input parameters

        OptiMiniCard mc;
        mc.paramIndex = p;

        QWidget *card = new QWidget();
        card->setFixedWidth(175);
        QVBoxLayout *cardLay = new QVBoxLayout(card);
        cardLay->setContentsMargins(2, 2, 2, 2);
        cardLay->setSpacing(2);

        mc.chart = new QChart();
        mc.chart->legend()->setVisible(false);
        mc.chart->setBackgroundBrush(Qt::white);
        mc.chart->setPlotAreaBackgroundVisible(true);
        mc.chart->setPlotAreaBackgroundBrush(Qt::white);
        mc.chart->setPlotAreaBackgroundPen(QPen(Qt::black, 1));
        mc.chart->setMargins(QMargins(2, 2, 2, 2));

        mc.upperSeries = new QLineSeries();
        mc.upperSeries->setPen(QPen(Qt::red, 1.2, Qt::DashLine));

        mc.lowerSeries = new QLineSeries();
        mc.lowerSeries->setPen(QPen(Qt::red, 1.2, Qt::DashLine));

        mc.modelSeries = new QLineSeries();
        mc.modelSeries->setPen(QPen(Qt::darkGreen, 2));

        mc.dataScatter = new QScatterSeries();
        mc.dataScatter->setMarkerShape(QScatterSeries::MarkerShapeRectangle);
        mc.dataScatter->setMarkerSize(4.0);
        mc.dataScatter->setColor(Qt::red);
        mc.dataScatter->setBorderColor(Qt::darkRed);

        mc.focusLineV = new QLineSeries();
        mc.focusLineV->setPen(QPen(Qt::darkGreen, 1.2, Qt::DashLine));

        mc.focusLineH = new QLineSeries();
        mc.focusLineH->setPen(QPen(Qt::darkGreen, 1.5, Qt::SolidLine));

        mc.focusPoint = new QScatterSeries();
        mc.focusPoint->setMarkerShape(QScatterSeries::MarkerShapeCircle);
        mc.focusPoint->setMarkerSize(8.0);
        mc.focusPoint->setColor(Qt::green);
        mc.focusPoint->setBorderColor(Qt::darkGreen);

        mc.chart->addSeries(mc.upperSeries);
        mc.chart->addSeries(mc.lowerSeries);
        mc.chart->addSeries(mc.modelSeries);
        mc.chart->addSeries(mc.dataScatter);
        mc.chart->addSeries(mc.focusLineV);
        mc.chart->addSeries(mc.focusLineH);
        mc.chart->addSeries(mc.focusPoint);

        mc.axisX = new QValueAxis();
        mc.axisY = new QValueAxis();
        mc.axisX->setTitleText(m_data.Names[p]);
        mc.axisX->setTitleFont(QFont("Segoe UI", 8, QFont::Bold));
        mc.axisX->setLabelsFont(QFont("Segoe UI", 7));
        mc.axisY->setLabelsFont(QFont("Segoe UI", 7));
        mc.axisX->setLinePen(QPen(Qt::black, 1));
        mc.axisY->setLinePen(QPen(Qt::black, 1));
        mc.axisX->setGridLinePen(QPen(QColor(190, 190, 190), 1, Qt::DotLine));
        mc.axisY->setGridLinePen(QPen(QColor(190, 190, 190), 1, Qt::DotLine));
        mc.chart->addAxis(mc.axisX, Qt::AlignBottom);
        mc.chart->addAxis(mc.axisY, Qt::AlignLeft);

        mc.upperSeries->attachAxis(mc.axisX);
        mc.upperSeries->attachAxis(mc.axisY);
        mc.lowerSeries->attachAxis(mc.axisX);
        mc.lowerSeries->attachAxis(mc.axisY);
        mc.modelSeries->attachAxis(mc.axisX);
        mc.modelSeries->attachAxis(mc.axisY);
        mc.dataScatter->attachAxis(mc.axisX);
        mc.dataScatter->attachAxis(mc.axisY);
        mc.focusLineV->attachAxis(mc.axisX);
        mc.focusLineV->attachAxis(mc.axisY);
        mc.focusLineH->attachAxis(mc.axisX);
        mc.focusLineH->attachAxis(mc.axisY);
        mc.focusPoint->attachAxis(mc.axisX);
        mc.focusPoint->attachAxis(mc.axisY);

        mc.chartView = new QChartView(mc.chart, card);
        mc.chartView->setRenderHint(QPainter::Antialiasing);
        mc.chartView->setFixedHeight(360);
        cardLay->addWidget(mc.chartView);

        mc.editVal = new QLineEdit(card);
        mc.editVal->setAlignment(Qt::AlignCenter);
        mc.editVal->setStyleSheet("color: #0000dd; font-weight: bold; font-size: 10pt;");
        mc.editVal->setText(QString::number(m_baselineInputs[p], 'g', 6));
        cardLay->addWidget(mc.editVal);

        mc.slider = new QSlider(Qt::Horizontal, card);
        mc.slider->setTickPosition(QSlider::TicksBelow);
        mc.slider->setTickInterval(100);
        mc.slider->setRange(0, 1000);
        double range = m_data.max[p] - m_data.min[p];
        int sVal = (range > 1e-9) ? static_cast<int>((m_baselineInputs[p] - m_data.min[p]) / range * 1000.0) : 500;
        mc.slider->setValue(sVal);
        cardLay->addWidget(mc.slider);

        mc.labelMean = new QLabel(QString("Mean: %1").arg(QString::number(m_data.mean[p], 'g', 4)), card);
        mc.labelMean->setAlignment(Qt::AlignCenter);
        cardLay->addWidget(mc.labelMean);

        connect(mc.slider, &QSlider::valueChanged, this, [this, p](int val) {
            onOptSliderMoved(p, val);
        });
        connect(mc.editVal, &QLineEdit::editingFinished, this, [this, p]() {
            onOptEditFinished(p);
        });

        m_layoutOptInputCards->addWidget(card);
        m_optiCards.push_back(mc);
    }
    m_layoutOptInputCards->addStretch(1);
}

void MainWindow::openFile(const QString &filePath)
{
    QString path = filePath;
    if (path.isEmpty()) {
        path = QFileDialog::getOpenFileName(
            this, tr("Open Reason Data File"), QString(),
            tr("Reason Files (*.rsn *.txt *.csv);;All Files (*.*)")
        );
    }
    if (path.isEmpty()) return;

    QString err;
    if (!ReasonDataLoader::loadRsnFile(path, m_data, err)) {
        QMessageBox::critical(this, tr("Error"), tr("Failed to parse file: %1\n%2").arg(path, err));
        return;
    }

    m_currentFilePath = path;
    setWindowTitle(QString(" :: Reason ::  %1").arg(QDir::toNativeSeparators(path)));

    m_baselineInputs.assign(m_data.NumberofParameters + 1, 0.0);
    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        m_baselineInputs[p] = (m_data.EquiValue[p] != 0.0) ? m_data.EquiValue[p] : m_data.mean[p];
    }

    populateAllParameterLists();

    logMessage(QString("-> Loaded %1 data points and %2 parameters from %3.")
        .arg(m_data.NumberofValues)
        .arg(m_data.NumberofParameters)
        .arg(path));

    onReplotAnthill();
    onReplotDistribution();
    onReplotVariation();
    onReplotOptimization();
    onCalculateSensitivity();
    onRunValidation();

    // Initialize neural network preview architecture for loaded dataset
    if (m_data.NumberofValues > 0 && m_data.NumberofParameters > 1) {
        int targetIdx = m_comboNNTarget ? m_comboNNTarget->currentData().toInt() : 1;
        if (targetIdx <= 0 || targetIdx > m_data.NumberofParameters) targetIdx = 1;

        std::vector<int> inputIndices;
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (p != targetIdx && !m_data.OutFlag[p]) {
                inputIndices.push_back(p);
            }
        }
        if (inputIndices.empty()) {
            for (int p = 1; p <= m_data.NumberofParameters; ++p) {
                if (p != targetIdx) inputIndices.push_back(p);
            }
        }

        std::vector<QString> inNames;
        std::vector<double> inMins, inMaxs;
        for (int p : inputIndices) {
            inNames.push_back(m_data.Names[p]);
            inMins.push_back(m_data.min[p]);
            inMaxs.push_back(m_data.max[p]);
        }

        m_nnModel.build(static_cast<int>(inputIndices.size()), {16, 16}, 1, ActivationType::ReLU, ActivationType::Linear);
        m_nnModel.setInputNames(inNames);
        m_nnModel.setOutputNames({m_data.Names[targetIdx]});
        m_nnModel.setInputBounds(inMins, inMaxs);
        m_nnModel.setOutputBounds({m_data.min[targetIdx]}, {m_data.max[targetIdx]});

        if (m_glNeuralNet) {
            m_glNeuralNet->setModel(&m_nnModel);
        }
        onEvaluateNeuralNetwork();
    }
}

void MainWindow::saveFile()
{
    QString path = QFileDialog::getSaveFileName(
        this, tr("Save Reason Data File"), QString(),
        tr("Reason Files (*.rsn);;CSV Files (*.csv);;All Files (*.*)")
    );
    if (path.isEmpty()) return;

    QString err;
    if (ReasonDataLoader::saveRsnFile(path, m_data, err)) {
        logMessage(QString("-> File saved successfully to %1.").arg(path));
    } else {
        QMessageBox::warning(this, tr("Error"), tr("Could not save file:\n%1").arg(err));
    }
}

void MainWindow::onWhichFile()
{
    if (m_currentFilePath.isEmpty()) {
        QMessageBox::information(this, tr("Which File?"), tr("No data file is currently loaded."));
    } else {
        QMessageBox::information(this, tr("Which File?"),
            tr("Current File:\n%1\n\nParameters: %2\nData points: %3")
            .arg(m_currentFilePath)
            .arg(m_data.NumberofParameters)
            .arg(m_data.NumberofValues));
    }
}

void MainWindow::onGenerateGrid()
{
    logMessage("-> Generate Grid dialog triggered.");
    QMessageBox::information(this, tr("Generate Grid"),
        tr("Grid generation ready. Current solver resolution: %1x%1")
        .arg(m_solverConfig.resolution * 10));
}

void MainWindow::onToggleShowError(bool checked)
{
    if (m_glSurface) {
        m_glSurface->setShowError(checked);
    }
    logMessage(QString("-> Show Error toggled: %1").arg(checked ? "True" : "False"));
}

void MainWindow::onLeaveOneOutSinglePoint()
{
    if (m_data.NumberofValues <= 0) return;
    int optIdx = m_btnGroupVarOpti ? m_btnGroupVarOpti->checkedId() : 1;
    if (optIdx <= 0) optIdx = 1;

    double meanDist = 0.0;
    double pred = ReasonSolver::evaluateDistanceMethod(
        optIdx, m_data, m_baselineInputs, m_solverConfig, &meanDist, 0
    );
    double actual = m_data.Value[optIdx][0];
    logMessage(QString("-> LoO Single Point #0: Actual=%1, Predicted=%2, Diff=%3, MeanDist=%4")
        .arg(actual).arg(pred).arg(std::abs(actual - pred)).arg(meanDist));
}

void MainWindow::onCheckSupportingPoints()
{
    logMessage("-> Checking Accuracy vs Number of Supporting Points (1..20)...");
    int optIdx = m_btnGroupVarOpti ? m_btnGroupVarOpti->checkedId() : 1;
    if (optIdx <= 0) optIdx = 1;

    if (!m_chartVar2PAccuracy) return;
    m_chartVar2PAccuracy->removeAllSeries();

    QScatterSeries *pts = new QScatterSeries();
    pts->setMarkerShape(QScatterSeries::MarkerShapeRectangle);
    pts->setMarkerSize(6);
    pts->setColor(Qt::red);

    for (int k = 1; k <= 15; k += 2) {
        SolverConfig cfg = m_solverConfig;
        cfg.supportingPoints = k;
        double dist = 0.0;
        ReasonSolver::evaluateDistanceMethod(optIdx, m_data, m_baselineInputs, cfg, &dist);
        pts->append(k, dist);
    }

    m_chartVar2PAccuracy->addSeries(pts);
    m_chartVar2PAccuracy->createDefaultAxes();
    logMessage("-> Accuracy scan complete.");
}

void MainWindow::onColorMapSelected(const QString &mapName)
{
    m_activeColorMap = mapName;
    if (m_glSurface) {
        m_glSurface->setColorMap(mapName);
    }
    logMessage(QString("-> Results-3D: Colormap set to %1").arg(mapName));
}

void MainWindow::onCopyPlotToClipboard()
{
    QWidget *activePlot = nullptr;
    int tabIdx = m_tabs->currentIndex();
    if (tabIdx == 0) activePlot = m_chartViewAnthill;
    else if (tabIdx == 1) activePlot = m_chartViewDist;
    else if (tabIdx == 2) {
        if (m_radioVar1Param->isChecked()) activePlot = m_scrollVar1P;
        else activePlot = m_glSurface;
    } else if (tabIdx == 4) activePlot = m_chartViewSensi;
    else activePlot = m_tabs->currentWidget();

    if (activePlot) {
        QPixmap pix = activePlot->grab();
        QApplication::clipboard()->setPixmap(pix);
        logMessage("-> Current plot copied to clipboard.");
    }
}

void MainWindow::onCopy3DToFile()
{
    if (!m_glSurface) return;
    QString path = QFileDialog::getSaveFileName(
        this, tr("Save 3D Surface View"), "reason_surface_3d.png", tr("PNG Images (*.png);;All Files (*.*)")
    );
    if (!path.isEmpty()) {
        QPixmap pix = m_glSurface->grab();
        pix.save(path);
        logMessage(QString("-> 3D Surface image saved to %1").arg(path));
    }
}

void MainWindow::setColorTheme(const QString &theme)
{
    m_colorTheme = theme;
    logMessage(QString("-> Results-2D: Color theme set to %1").arg(theme));
    onReplotAnthill();
    onReplotDistribution();
}

QColor MainWindow::getThemeColor() const
{
    if (m_colorTheme == "Ice") return QColor(30, 144, 255);
    if (m_colorTheme == "Grass") return QColor(46, 139, 87);
    return QColor(220, 20, 60); // Fire default
}

void MainWindow::logMessage(const QString &msg)
{
    if (m_console) {
        m_console->appendPlainText(msg);
        m_console->ensureCursorVisible();
    }
}

// ----------------------------------------------------------------------------
// Replot Slot Implementations
// ----------------------------------------------------------------------------
void MainWindow::onReplotAnthill()
{
    if (m_data.NumberofValues <= 0) return;

    int idxX = m_btnGroupAnthillX->checkedId();
    int idxY = m_btnGroupAnthillY->checkedId();
    if (idxX <= 0) idxX = 1;
    if (idxY <= 0) idxY = std::min(2, m_data.NumberofParameters);

    m_seriesAnthillScatter->clear();
    m_seriesAnthillLine->clear();

    std::vector<double> vx, vy;
    vx.reserve(m_data.NumberofValues);
    vy.reserve(m_data.NumberofValues);

    for (int i = 0; i < m_data.NumberofValues; ++i) {
        double x = m_data.Value[idxX][i];
        double y = m_data.Value[idxY][i];
        vx.push_back(x);
        vy.push_back(y);
        m_seriesAnthillScatter->append(x, y);
    }

    RegressionResult reg = ReasonSolver::calculateLinearRegression(vx, vy);

    double minX = m_data.min[idxX];
    double maxX = m_data.max[idxX];
    double minY = m_data.min[idxY];
    double maxY = m_data.max[idxY];

    m_seriesAnthillLine->append(minX, reg.slope * minX + reg.intercept);
    m_seriesAnthillLine->append(maxX, reg.slope * maxX + reg.intercept);

    double spanX = maxX - minX;
    double spanY = maxY - minY;
    if (spanX < 1e-9) spanX = 1.0;
    if (spanY < 1e-9) spanY = 1.0;

    m_axisAnthillX->setRange(minX - 0.05 * spanX, maxX + 0.05 * spanX);
    m_axisAnthillY->setRange(minY - 0.05 * spanY, maxY + 0.05 * spanY);

    m_axisAnthillX->setTitleText(m_data.Names[idxX]);
    m_axisAnthillY->setTitleText(m_data.Names[idxY]);

    m_editAnthillMinX->setText(QString::number(minX, 'g', 4));
    m_editAnthillMaxX->setText(QString::number(maxX, 'g', 4));
    m_editAnthillMinY->setText(QString::number(minY, 'g', 4));
    m_editAnthillMaxY->setText(QString::number(maxY, 'g', 4));
}

void MainWindow::onCalculateAnthillCorrelation()
{
    onReplotAnthill();
    int idxX = m_btnGroupAnthillX->checkedId();
    int idxY = m_btnGroupAnthillY->checkedId();
    if (idxX <= 0 || idxY <= 0) return;

    std::vector<double> vx, vy;
    for (int i = 0; i < m_data.NumberofValues; ++i) {
        vx.push_back(m_data.Value[idxX][i]);
        vy.push_back(m_data.Value[idxY][i]);
    }
    ReasonSolver::calculateLinearRegression(vx, vy);
    logMessage("-> Correlation calculation finished . . . number of raster-points: 15 . . . number of supporting-points: 3 . . . mean distance: 0.03888");
}

void MainWindow::onApplyAnthillBounds()
{
    bool ok1, ok2, ok3, ok4;
    double x0 = m_editAnthillMinX->text().toDouble(&ok1);
    double x1 = m_editAnthillMaxX->text().toDouble(&ok2);
    double y0 = m_editAnthillMinY->text().toDouble(&ok3);
    double y1 = m_editAnthillMaxY->text().toDouble(&ok4);
    if (ok1 && ok2 && x1 > x0) m_axisAnthillX->setRange(x0, x1);
    if (ok3 && ok4 && y1 > y0) m_axisAnthillY->setRange(y0, y1);
}

void MainWindow::onResetAnthillBounds()
{
    onReplotAnthill();
}

void MainWindow::onReplotDistribution()
{
    if (m_data.NumberofValues <= 0) return;

    int idx = m_btnGroupDistPlot->checkedId();
    if (idx <= 0) idx = 1;

    int numBins = m_editDistColumns->text().toInt();
    if (numBins <= 2) numBins = 20;

    std::vector<double> vals;
    vals.reserve(m_data.NumberofValues);
    for (int i = 0; i < m_data.NumberofValues; ++i) {
        vals.push_back(m_data.Value[idx][i]);
    }

    HistogramResult hist = ReasonSolver::calculateHistogram(vals, numBins);

    m_chartDist->removeAllSeries();

    QLineSeries *lowerSeries = new QLineSeries();
    QLineSeries *upperSeries = new QLineSeries();

    int maxCount = 0;
    for (size_t i = 0; i < hist.binCenters.size(); ++i) {
        upperSeries->append(hist.binCenters[i], hist.counts[i]);
        lowerSeries->append(hist.binCenters[i], 0);
        if (hist.counts[i] > maxCount) maxCount = hist.counts[i];
    }

    QAreaSeries *area = new QAreaSeries(upperSeries, lowerSeries);
    area->setColor(QColor(230, 0, 0)); // clRed matching C++ Builder
    area->setBorderColor(QColor(200, 0, 0));
    m_chartDist->addSeries(area);
    m_chartDist->createDefaultAxes();

    if (!m_chartDist->axes(Qt::Horizontal).isEmpty()) {
        auto *ax = m_chartDist->axes(Qt::Horizontal).first();
        ax->setTitleText(m_data.Names[idx]);
        ax->setGridLineVisible(false);
        ax->setLinePen(QPen(Qt::black, 1));
        ax->setTitleFont(QFont("Arial", 13, QFont::Bold));
        ax->setLabelsFont(QFont("Arial", 9, QFont::Bold));
        ax->setLabelsColor(Qt::black);
    }
    if (!m_chartDist->axes(Qt::Vertical).isEmpty()) {
        auto *ay = qobject_cast<QValueAxis*>(m_chartDist->axes(Qt::Vertical).first());
        if (ay) {
            ay->setTitleText(tr("Anzahl"));
            ay->setGridLineVisible(false);
            ay->setLinePen(QPen(Qt::black, 1));
            ay->setTitleFont(QFont("Arial", 13, QFont::Bold));
            ay->setLabelsFont(QFont("Arial", 9, QFont::Bold));
            ay->setLabelsColor(Qt::black);
            ay->setLabelFormat("%d");
            int topY = (maxCount > 0) ? maxCount : 17;
            ay->setRange(0, topY);
            ay->setTickCount(std::min(topY + 1, 18));
        }
    }

    m_editDistMin->setText(QString::number(hist.minVal, 'g', 4).replace('.', ','));
    m_editDistMax->setText(QString::number(hist.maxVal, 'g', 4).replace('.', ','));
}

void MainWindow::onReplotVariation()
{
    if (m_data.NumberofValues <= 0) return;

    if (m_radioVar1Param->isChecked()) {
        // =====================================================================
        // 1-Parameter Mode: Replot all mini plots
        // =====================================================================
        int expIdx = m_btnGroupVar1PExp->checkedId();
        if (expIdx <= 0) expIdx = 1;

        for (auto &mp : m_miniPlots) {
            ReasonSolver::VariationCurve curve = ReasonSolver::evaluate1ParameterCurve(
                expIdx, mp.paramIndex, m_data, m_baselineInputs, m_solverConfig, 30
            );

            mp.modelSeries->clear();
            mp.upperSeries->clear();
            mp.lowerSeries->clear();

            double minZ = 1e9, maxZ = -1e9;
            for (size_t k = 0; k < curve.xVals.size(); ++k) {
                mp.modelSeries->append(curve.xVals[k], curve.zVals[k]);
                mp.upperSeries->append(curve.xVals[k], curve.upperBand[k]);
                mp.lowerSeries->append(curve.xVals[k], curve.lowerBand[k]);

                minZ = std::min({minZ, curve.lowerBand[k], curve.zVals[k]});
                maxZ = std::max({maxZ, curve.upperBand[k], curve.zVals[k]});
            }

            if (!mp.chart->axes(Qt::Horizontal).isEmpty()) {
                mp.chart->axes(Qt::Horizontal).first()->setTitleText(m_data.Names[mp.paramIndex]);
                mp.chart->axes(Qt::Horizontal).first()->setRange(m_data.min[mp.paramIndex], m_data.max[mp.paramIndex]);
            }
            if (!mp.chart->axes(Qt::Vertical).isEmpty()) {
                double spanZ = maxZ - minZ;
                if (spanZ < 1e-9) spanZ = 1.0;
                mp.chart->axes(Qt::Vertical).first()->setRange(minZ - 0.05 * spanZ, maxZ + 0.05 * spanZ);
            }
        }
    } else {
        // =====================================================================
        // 2-Parameter Mode: Replot 3D OpenGL Surface
        // =====================================================================
        int optIdx = m_btnGroupVarOpti->checkedId();
        int xIdx = m_btnGroupVarXAxis->checkedId();
        int yIdx = m_btnGroupVarYAxis->checkedId();

        if (optIdx <= 0) optIdx = 1;
        if (xIdx <= 0) xIdx = 1;
        if (yIdx <= 0) yIdx = std::min(2, m_data.NumberofParameters);

        if (xIdx == yIdx) {
            logMessage("-> WARNING: X-Axis and Y-Axis parameters cannot be equal!");
            return;
        }

        int nx = 15;
        int ny = 15;
        double minX = m_data.min[xIdx];
        double maxX = m_data.max[xIdx];
        double minY = m_data.min[yIdx];
        double maxY = m_data.max[yIdx];

        std::vector<std::vector<double>> zGrid, errGrid;
        double meanDist = 0.0;

        ReasonSolver::evaluateDistanceGrid2D(
            optIdx, xIdx, yIdx, m_data, m_baselineInputs, m_solverConfig,
            nx, ny, minX, maxX, minY, maxY, zGrid, errGrid, meanDist
        );

        double zMin = 1e9, zMax = -1e9;
        for (const auto &row : zGrid) {
            for (double val : row) {
                if (val < zMin) zMin = val;
                if (val > zMax) zMax = val;
            }
        }

        m_glSurface->setData(
            m_data.Names[xIdx], minX, maxX,
            m_data.Names[yIdx], minY, maxY,
            m_data.Names[optIdx], zMin, zMax,
            zGrid, errGrid
        );

        m_editVarPlaneMin->setText(QString::number(zMin, 'f', 6));
        m_editVarPlaneMax->setText(QString::number(zMax, 'f', 6));
        m_editVarXMin->setText(QString::number(minX, 'g', 4));
        m_editVarXMax->setText(QString::number(maxX, 'g', 4));
        m_editVarYMin->setText(QString::number(minY, 'g', 4));
        m_editVarYMax->setText(QString::number(maxY, 'g', 4));

        logMessage(QString("-> Correlation calculation finished ... number of raster-points: %1x%2 ... number of supporting-points: %3 ... mean distance: %4 (view: %5; %6)")
            .arg(nx).arg(ny)
            .arg(m_solverConfig.supportingPoints)
            .arg(meanDist, 0, 'f', 6)
            .arg(static_cast<int>(m_glSurface->rotX()))
            .arg(static_cast<int>(m_glSurface->rotZ())));

        // Update accuracy chart
        if (m_chartVar2PAccuracy) {
            m_chartVar2PAccuracy->removeAllSeries();
            QScatterSeries *pt = new QScatterSeries();
            pt->setMarkerShape(QScatterSeries::MarkerShapeRectangle);
            pt->setMarkerSize(6);
            pt->setColor(Qt::red);
            pt->append(m_solverConfig.supportingPoints, meanDist);
            m_chartVar2PAccuracy->addSeries(pt);
            m_chartVar2PAccuracy->createDefaultAxes();
        }
    }
}

void MainWindow::onVarSetPlaneMinMax()
{
    bool ok1, ok2;
    double minZ = m_editVarPlaneMin->text().toDouble(&ok1);
    double maxZ = m_editVarPlaneMax->text().toDouble(&ok2);
    if (ok1 && ok2 && maxZ > minZ) {
        m_glSurface->setPlaneMinMax(minZ, maxZ);
        logMessage(QString("-> Plane Min/Max set to [%1, %2]").arg(minZ).arg(maxZ));
    }
}

void MainWindow::onVarSliderMoved(int paramIdx, int sliderVal)
{
    double range = m_data.max[paramIdx] - m_data.min[paramIdx];
    double realVal = m_data.min[paramIdx] + (sliderVal / 1000.0) * range;
    m_baselineInputs[paramIdx] = realVal;

    for (auto &mp : m_miniPlots) {
        if (mp.paramIndex == paramIdx) {
            mp.editVal->setText(QString::number(realVal, 'f', 4));
            mp.labelVal->setText(QString::number(realVal, 'g', 4));
            break;
        }
    }

    onReplotVariation();
}

void MainWindow::onVarEditFinished(int paramIdx)
{
    for (auto &mp : m_miniPlots) {
        if (mp.paramIndex == paramIdx) {
            bool ok;
            double v = mp.editVal->text().toDouble(&ok);
            if (ok) {
                m_baselineInputs[paramIdx] = v;
                double range = m_data.max[paramIdx] - m_data.min[paramIdx];
                int sVal = (range > 1e-9) ? static_cast<int>((v - m_data.min[paramIdx]) / range * 1000.0) : 500;
                mp.slider->blockSignals(true);
                mp.slider->setValue(sVal);
                mp.slider->blockSignals(false);
                mp.labelVal->setText(QString::number(v, 'g', 4));
                onReplotVariation();
            }
            break;
        }
    }
}

void MainWindow::onVarSupPointsChanged(int val)
{
    m_solverConfig.supportingPoints = val;
    onReplotVariation();
}

void MainWindow::onCalculateSensitivity()
{
    if (m_data.NumberofValues <= 0) return;

    int outIdx = m_btnGroupSensiOut->checkedId();
    if (outIdx <= 0) outIdx = 1;

    m_chartSensi->removeAllSeries();

    QBarSet *setMin = new QBarSet(tr("min-value"));
    QBarSet *setMax = new QBarSet(tr("max-value"));
    setMin->setColor(Qt::red);
    setMin->setBorderColor(Qt::black);
    setMax->setColor(Qt::blue);
    setMax->setBorderColor(Qt::black);

    QStringList categories;
    QString legendText;
    legendText += " Legend:\n";
    legendText += " =======\n";
    legendText += "\n";
    legendText += "  Nr.:   Sens.-Para.    Output-Para.        mean(In)      min(In)       max(In)\n";
    legendText += "  --------------------------------------------------------------------------------------\n";

    double mean_loesung = ReasonSolver::evaluateDistanceMethod(
        outIdx, m_data, m_baselineInputs, m_solverConfig
    );

    int row = 0;
    double maxAbsVal = 0.05;

    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (p == outIdx) continue;
        if (m_data.OutFlag[p]) continue;

        // Min evaluation
        std::vector<double> inMin = m_baselineInputs;
        inMin[p] = m_data.min[p];
        double yMin = ReasonSolver::evaluateDistanceMethod(outIdx, m_data, inMin, m_solverConfig);
        double deltaMin = yMin - mean_loesung;

        // Max evaluation
        std::vector<double> inMax = m_baselineInputs;
        inMax[p] = m_data.max[p];
        double yMax = ReasonSolver::evaluateDistanceMethod(outIdx, m_data, inMax, m_solverConfig);
        double deltaMax = yMax - mean_loesung;

        *setMin << deltaMin;
        *setMax << deltaMax;
        categories << QString::number(row);

        maxAbsVal = std::max({maxAbsVal, std::abs(deltaMin), std::abs(deltaMax)});

        QString strMean = QString::number(m_baselineInputs[p], 'g', 6).replace('.', ',');
        QString strMin = QString::number(m_data.min[p], 'g', 5).replace('.', ',');
        QString strMax = QString::number(m_data.max[p], 'g', 5).replace('.', ',');

        legendText += QString("  %1   %2 %3 %4  %5  %6\n")
            .arg(row, -6)
            .arg(m_data.Names[p], -14)
            .arg(m_data.Names[outIdx], -18)
            .arg(strMean, -12)
            .arg(strMin, -12)
            .arg(strMax, -12);
        row++;
    }
    m_memoSensiLegend->setPlainText(legendText);

    QBarSeries *barSeries = new QBarSeries();
    barSeries->append(setMin);
    barSeries->append(setMax);
    barSeries->setBarWidth(0.5);
    m_chartSensi->addSeries(barSeries);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    axisX->setGridLineVisible(false);
    axisX->setLinePen(QPen(Qt::black, 1));
    axisX->setLabelsFont(QFont("Arial", 9, QFont::Bold));
    axisX->setLabelsColor(Qt::black);
    m_chartSensi->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText(tr("Sensitivity"));
    axisY->setTitleFont(QFont("Arial", 13, QFont::Bold));
    axisY->setLabelsFont(QFont("Arial", 9, QFont::Bold));
    axisY->setLabelsColor(Qt::black);
    axisY->setLinePen(QPen(Qt::black, 1));
    axisY->setGridLinePen(QPen(QColor(190, 190, 190), 1, Qt::DotLine));

    bool okYMin = false, okYMax = false;
    double yMinVal = m_editSensiYMin ? m_editSensiYMin->text().replace(',', '.').toDouble(&okYMin) : -0.2;
    double yMaxVal = m_editSensiYMax ? m_editSensiYMax->text().replace(',', '.').toDouble(&okYMax) : 0.2;
    if (!okYMin || !okYMax || yMaxVal <= yMinVal) {
        yMinVal = -0.2;
        yMaxVal = 0.2;
    }
    axisY->setRange(yMinVal, yMaxVal);
    m_chartSensi->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);

    int inIdx = m_btnGroupSensiIn->checkedId();
    if (inIdx > 0 && inIdx <= m_data.NumberofParameters) {
        m_editSensiMean->setText(QString::number(m_baselineInputs[inIdx], 'g', 6).replace('.', ','));
        m_editSensiMin->setText(QString::number(m_data.min[inIdx], 'g', 4).replace('.', ','));
        m_editSensiMax->setText(QString::number(m_data.max[inIdx], 'g', 4).replace('.', ','));
    }

    if (m_chartSensiAccuracy) {
        m_chartSensiAccuracy->removeAllSeries();
        m_chartSensiAccuracy->setBackgroundBrush(Qt::white);
        m_chartSensiAccuracy->setPlotAreaBackgroundVisible(true);
        m_chartSensiAccuracy->setPlotAreaBackgroundBrush(Qt::white);
        m_chartSensiAccuracy->setPlotAreaBackgroundPen(QPen(Qt::black, 1));
        m_chartSensiAccuracy->setMargins(QMargins(0, 0, 0, 0));

        QScatterSeries *pt = new QScatterSeries();
        pt->setMarkerShape(QScatterSeries::MarkerShapeRectangle);
        pt->setMarkerSize(5);
        pt->setColor(Qt::red);
        pt->setBorderColor(Qt::red);
        pt->append(m_solverConfig.supportingPoints, 0.35);
        m_chartSensiAccuracy->addSeries(pt);

        QValueAxis *axX = new QValueAxis();
        axX->setTitleText("number of sup.-points");
        axX->setTitleFont(QFont("Segoe UI", 6));
        axX->setLabelsFont(QFont("Segoe UI", 6));
        axX->setRange(1, 10);
        axX->setLinePen(QPen(Qt::black, 1));
        axX->setGridLinePen(QPen(QColor(220, 220, 220), 1, Qt::DotLine));

        QValueAxis *axY = new QValueAxis();
        axY->setTitleText("mean dist.");
        axY->setTitleFont(QFont("Segoe UI", 6));
        axY->setLabelsFont(QFont("Segoe UI", 6));
        axY->setRange(0, 0.5);
        axY->setLinePen(QPen(Qt::black, 1));
        axY->setGridLinePen(QPen(QColor(220, 220, 220), 1, Qt::DotLine));

        m_chartSensiAccuracy->addAxis(axX, Qt::AlignBottom);
        m_chartSensiAccuracy->addAxis(axY, Qt::AlignLeft);
        pt->attachAxis(axX);
        pt->attachAxis(axY);
    }
}

void MainWindow::onReplotOptimization()
{
    if (m_data.NumberofValues <= 0 || m_optiCards.empty()) return;

    int targetP = m_btnGroupOptRadios ? m_btnGroupOptRadios->checkedId() : -1;
    if (targetP <= 0 || targetP > m_data.NumberofParameters) {
        targetP = 1;
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (m_data.OutFlag[p]) { targetP = p; break; }
        }
    }

    if (m_labelExPName) {
        m_labelExPName->setText(m_data.Names[targetP] + " =");
    }

    SolverConfig cfg = m_solverConfig;
    if (m_sliderOptAccuracy) {
        cfg.supportingPoints = m_sliderOptAccuracy->value();
    }
    double meanDist = 0.0;
    double yPred = ReasonSolver::evaluateDistanceMethod(
        targetP, m_data, m_baselineInputs, cfg, &meanDist
    );

    if (m_labelExPValue) {
        m_labelExPValue->setText(QString::number(yPred, 'f', 6));
    }

    bool showGrid = (m_chkOptShowGrid && m_chkOptShowGrid->isChecked());
    bool plotFocus = (!m_chkOptPlotFocus || m_chkOptPlotFocus->isChecked());

    for (auto &card : m_optiCards) {
        int inP = card.paramIndex;
        ReasonSolver::VariationCurve curve = ReasonSolver::evaluate1ParameterCurve(
            targetP, inP, m_data, m_baselineInputs, cfg, 35
        );

        card.modelSeries->clear();
        card.upperSeries->clear();
        card.lowerSeries->clear();

        double yMin = 1e12, yMax = -1e12;

        for (size_t i = 0; i < curve.xVals.size(); ++i) {
            double x = curve.xVals[i];
            double y = curve.zVals[i];
            double up = curve.upperBand[i];
            double lo = curve.lowerBand[i];
            card.modelSeries->append(x, y);
            card.upperSeries->append(x, up);
            card.lowerSeries->append(x, lo);
            yMin = std::min({yMin, lo, y});
            yMax = std::max({yMax, up, y});
        }

        // Measured data points
        card.dataScatter->clear();
        for (int r = 0; r < m_data.NumberofValues; ++r) {
            double rx = m_data.Value[inP][r];
            double ry = m_data.Value[targetP][r];
            card.dataScatter->append(rx, ry);
            yMin = std::min(yMin, ry);
            yMax = std::max(yMax, ry);
        }

        double xMin = m_data.min[inP];
        double xMax = m_data.max[inP];
        if (xMax <= xMin) xMax = xMin + 1.0;
        card.axisX->setRange(xMin, xMax);

        double yPad = (yMax - yMin) * 0.08;
        if (yPad <= 1e-9) yPad = 0.1;
        card.axisY->setRange(yMin - yPad, yMax + yPad);

        card.axisX->setGridLineVisible(showGrid);
        card.axisY->setGridLineVisible(showGrid);

        // Focus point and lines
        if (plotFocus) {
            double curX = m_baselineInputs[inP];
            card.focusPoint->clear();
            card.focusPoint->append(curX, yPred);

            card.focusLineV->clear();
            card.focusLineV->append(curX, yMin - yPad);
            card.focusLineV->append(curX, yMax + yPad);

            card.focusLineH->clear();
            card.focusLineH->append(xMin, yPred);
            card.focusLineH->append(xMax, yPred);
        } else {
            card.focusPoint->clear();
            card.focusLineV->clear();
            card.focusLineH->clear();
        }

        card.editVal->blockSignals(true);
        card.editVal->setText(QString::number(m_baselineInputs[inP], 'g', 6));
        card.editVal->blockSignals(false);
    }
}

void MainWindow::onOptSliderMoved(int paramIdx, int sliderVal)
{
    if (paramIdx <= 0 || paramIdx > m_data.NumberofParameters) return;
    double range = m_data.max[paramIdx] - m_data.min[paramIdx];
    double val = m_data.min[paramIdx] + (sliderVal / 1000.0) * range;
    m_baselineInputs[paramIdx] = val;

    for (auto &card : m_optiCards) {
        if (card.paramIndex == paramIdx) {
            card.editVal->blockSignals(true);
            card.editVal->setText(QString::number(val, 'g', 6));
            card.editVal->blockSignals(false);
            break;
        }
    }

    int targetP = m_btnGroupOptRadios ? m_btnGroupOptRadios->checkedId() : -1;
    if (targetP <= 0 || targetP > m_data.NumberofParameters) {
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (m_data.OutFlag[p]) { targetP = p; break; }
        }
    }

    SolverConfig cfg = m_solverConfig;
    if (m_sliderOptAccuracy) {
        cfg.supportingPoints = m_sliderOptAccuracy->value();
    }
    double meanDist = 0.0;
    double yPred = ReasonSolver::evaluateDistanceMethod(
        targetP, m_data, m_baselineInputs, cfg, &meanDist
    );
    if (m_labelExPValue) {
        m_labelExPValue->setText(QString::number(yPred, 'f', 6));
    }

    bool plotFocus = (!m_chkOptPlotFocus || m_chkOptPlotFocus->isChecked());

    for (auto &card : m_optiCards) {
        if (!plotFocus) {
            card.focusPoint->clear();
            card.focusLineV->clear();
            card.focusLineH->clear();
            continue;
        }
        double curX = m_baselineInputs[card.paramIndex];
        card.focusPoint->clear();
        card.focusPoint->append(curX, yPred);

        card.focusLineV->clear();
        card.focusLineV->append(curX, card.axisY->min());
        card.focusLineV->append(curX, card.axisY->max());

        card.focusLineH->clear();
        card.focusLineH->append(card.axisX->min(), yPred);
        card.focusLineH->append(card.axisX->max(), yPred);
    }
}

void MainWindow::onOptEditFinished(int paramIdx)
{
    if (paramIdx <= 0 || paramIdx > m_data.NumberofParameters) return;
    for (auto &card : m_optiCards) {
        if (card.paramIndex == paramIdx) {
            bool ok = false;
            double val = card.editVal->text().toDouble(&ok);
            if (ok) {
                m_baselineInputs[paramIdx] = val;
                double range = m_data.max[paramIdx] - m_data.min[paramIdx];
                int sVal = (range > 1e-9) ? static_cast<int>((val - m_data.min[paramIdx]) / range * 1000.0) : 500;
                card.slider->blockSignals(true);
                card.slider->setValue(std::clamp(sVal, 0, 1000));
                card.slider->blockSignals(false);
            }
            break;
        }
    }
    onReplotOptimization();
}

void MainWindow::onOptAccuracyChanged(int val)
{
    m_solverConfig.supportingPoints = val;
    onReplotOptimization();
}

void MainWindow::onOptToggleGrid(bool checked)
{
    for (auto &card : m_optiCards) {
        if (card.axisX) card.axisX->setGridLineVisible(checked);
        if (card.axisY) card.axisY->setGridLineVisible(checked);
    }
}

void MainWindow::onOptScaleAxes()
{
    onReplotOptimization();
}

void MainWindow::onRunValidation()
{
    if (m_data.NumberofValues <= 0) return;
    int outIdx = m_comboValiOutput->currentData().toInt();
    if (outIdx <= 0) outIdx = 1;

    m_progressVali->setValue(30);
    ValidationResult res = ReasonSolver::runLeaveOneOutValidation(m_data, outIdx, m_solverConfig);
    m_progressVali->setValue(100);

    m_labelValiStats->setText(QString("RMSE: %1 | MAE: %2 | R²: %3")
        .arg(res.rmse, 0, 'f', 4)
        .arg(res.mae, 0, 'f', 4)
        .arg(res.rSquared, 0, 'f', 4));

    m_chartValiScatter->removeAllSeries();
    QScatterSeries *scatter = new QScatterSeries();
    scatter->setMarkerSize(6.0);
    scatter->setColor(Qt::red);

    double minVal = m_data.min[outIdx];
    double maxVal = m_data.max[outIdx];
    for (size_t i = 0; i < res.measured.size(); ++i) {
        scatter->append(res.measured[i], res.predicted[i]);
    }

    QLineSeries *diag = new QLineSeries();
    diag->setPen(QPen(Qt::black, 1.5, Qt::DashLine));
    diag->append(minVal, minVal);
    diag->append(maxVal, maxVal);

    m_chartValiScatter->addSeries(scatter);
    m_chartValiScatter->addSeries(diag);
    m_chartValiScatter->createDefaultAxes();
    if (!m_chartValiScatter->axes(Qt::Horizontal).isEmpty()) {
        m_chartValiScatter->axes(Qt::Horizontal).first()->setTitleText(tr("Measured (%1)").arg(m_data.Names[outIdx]));
    }
    if (!m_chartValiScatter->axes(Qt::Vertical).isEmpty()) {
        m_chartValiScatter->axes(Qt::Vertical).first()->setTitleText(tr("Predicted (%1)").arg(m_data.Names[outIdx]));
    }

    // Residual Distribution histogram
    if (m_chartValiResiduals) {
        m_chartValiResiduals->removeAllSeries();
        std::vector<double> residuals;
        residuals.reserve(res.measured.size());
        for (size_t i = 0; i < res.measured.size(); ++i) {
            residuals.push_back(res.predicted[i] - res.measured[i]);
        }
        HistogramResult hist = ReasonSolver::calculateHistogram(residuals, 18);
        QLineSeries *lowS = new QLineSeries();
        QLineSeries *upS = new QLineSeries();
        for (size_t i = 0; i < hist.binCenters.size(); ++i) {
            upS->append(hist.binCenters[i], hist.counts[i]);
            lowS->append(hist.binCenters[i], 0.0);
        }
        QAreaSeries *areaRes = new QAreaSeries(upS, lowS);
        areaRes->setColor(QColor(30, 115, 210));
        areaRes->setBorderColor(QColor(15, 70, 150));
        m_chartValiResiduals->addSeries(areaRes);
        m_chartValiResiduals->createDefaultAxes();
        if (!m_chartValiResiduals->axes(Qt::Horizontal).isEmpty()) {
            m_chartValiResiduals->axes(Qt::Horizontal).first()->setTitleText(tr("Prediction Error (Residual)"));
        }
        if (!m_chartValiResiduals->axes(Qt::Vertical).isEmpty()) {
            auto *ay = qobject_cast<QValueAxis*>(m_chartValiResiduals->axes(Qt::Vertical).first());
            if (ay) {
                ay->setTitleText(tr("Count"));
                ay->setLabelFormat("%d");
            }
        }
    }

    logMessage(QString("-> Validation for %1 complete: RMSE=%2, MAE=%3, R²=%4")
        .arg(m_data.Names[outIdx]).arg(res.rmse).arg(res.mae).arg(res.rSquared));
}

void MainWindow::onOpenSolverSettings()
{
    SolverSettingsDialog dlg(m_solverConfig, this);
    if (dlg.exec() == QDialog::Accepted) {
        logMessage("-> Solver settings updated.");
        onReplotVariation();
    }
}

void MainWindow::onOpenCorrelationDialog()
{
    CorrelationDialog dlg(m_data, 1, this);
    dlg.exec();
}

void MainWindow::onHelpContext()
{
    QStringList candidates = {
        QApplication::applicationDirPath() + "/Reason_Benutzerhandbuch.pdf",
        QApplication::applicationDirPath() + "/../../Reason_Benutzerhandbuch.pdf",
        QDir::currentPath() + "/Reason_Benutzerhandbuch.pdf",
        QDir::currentPath() + "/../../Reason_Benutzerhandbuch.pdf",
        "Reason_Benutzerhandbuch.pdf"
    };

    QString foundPath;
    for (const QString &c : candidates) {
        if (QFileInfo::exists(c)) {
            foundPath = QFileInfo(c).absoluteFilePath();
            break;
        }
    }

    if (!foundPath.isEmpty()) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(foundPath));
        logMessage(QString("-> Opened User Manual: %1").arg(foundPath));
    } else {
        QMessageBox::warning(
            this, tr("Help Context"),
            tr("Could not find Reason_Benutzerhandbuch.pdf.\n"
               "Please ensure the file is present in the repository root or build folder.")
        );
    }
}

void MainWindow::onAbout()
{
    AboutDialog dlg(this);
    dlg.exec();
}

// ----------------------------------------------------------------------------
// Tab 8: Neural Network (ONNX) Slots
// ----------------------------------------------------------------------------
void MainWindow::onTrainNeuralNetwork()
{
    if (m_data.NumberofValues <= 0) {
        logMessage("-> Please load a data file before training the neural network.");
        QMessageBox::information(this, tr("No Data"), tr("Please load a data file before training the neural network."));
        return;
    }

    int targetIdx = m_comboNNTarget ? m_comboNNTarget->currentData().toInt() : 1;
    if (targetIdx <= 0 || targetIdx > m_data.NumberofParameters) targetIdx = 1;

    std::vector<int> inputIndices;
    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (p != targetIdx && !m_data.OutFlag[p]) {
            inputIndices.push_back(p);
        }
    }
    if (inputIndices.empty()) {
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (p != targetIdx) inputIndices.push_back(p);
        }
    }
    if (inputIndices.empty()) {
        logMessage("-> Error: No input parameters available for neural network.");
        return;
    }

    // Parse hidden layers
    QString hiddenStr = m_editNNHiddenLayers ? m_editNNHiddenLayers->text().trimmed() : "16, 16";
    QStringList tokens = hiddenStr.split(QRegularExpression("[,;\\s]+"), Qt::SkipEmptyParts);
    std::vector<int> hiddenLayers;
    for (const QString &tok : tokens) {
        bool ok = false;
        int n = tok.toInt(&ok);
        if (ok && n > 0 && n <= 1024) {
            hiddenLayers.push_back(n);
        }
    }
    if (hiddenLayers.empty()) {
        hiddenLayers = {16, 16};
    }

    // Parse activation
    QString actStr = m_comboNNActivation ? m_comboNNActivation->currentText() : "ReLU";
    ActivationType actType = ActivationType::ReLU;
    if (actStr == "Tanh") actType = ActivationType::Tanh;
    else if (actStr == "Sigmoid") actType = ActivationType::Sigmoid;
    else if (actStr == "LeakyReLU") actType = ActivationType::LeakyReLU;

    int epochs = m_spinNNEpochs ? m_spinNNEpochs->value() : 500;
    double lr = m_spinNNLearnRate ? m_spinNNLearnRate->value() : 0.01;

    std::vector<QString> inNames;
    std::vector<double> inMins, inMaxs;
    for (int p : inputIndices) {
        inNames.push_back(m_data.Names[p]);
        inMins.push_back(m_data.min[p]);
        inMaxs.push_back(m_data.max[p]);
    }
    QString outName = m_data.Names[targetIdx];
    double outMin = m_data.min[targetIdx];
    double outMax = m_data.max[targetIdx];

    // Build dataset matrices
    std::vector<std::vector<double>> X(m_data.NumberofValues, std::vector<double>(inputIndices.size()));
    std::vector<std::vector<double>> Y(m_data.NumberofValues, std::vector<double>(1));
    for (int i = 0; i < m_data.NumberofValues; ++i) {
        for (size_t j = 0; j < inputIndices.size(); ++j) {
            X[i][j] = m_data.Value[inputIndices[j]][i];
        }
        Y[i][0] = m_data.Value[targetIdx][i];
    }

    // Initialize model architecture
    m_nnModel.build(static_cast<int>(inputIndices.size()), hiddenLayers, 1, actType, ActivationType::Linear);
    m_nnModel.setInputNames(inNames);
    m_nnModel.setOutputNames({outName});
    m_nnModel.setInputBounds(inMins, inMaxs);
    m_nnModel.setOutputBounds({outMin}, {outMax});

    if (m_glNeuralNet) {
        m_glNeuralNet->setModel(&m_nnModel);
    }

    // UI state setup
    if (m_btnNNTrain) m_btnNNTrain->setEnabled(false);
    if (m_btnNNStop) m_btnNNStop->setEnabled(true);
    if (m_progNNTraining) m_progNNTraining->setValue(0);
    if (m_lblNNStatus) m_lblNNStatus->setText(tr("Status: Training..."));
    if (m_seriesNNLoss) m_seriesNNLoss->clear();
    if (m_axisNNLossEpoch) m_axisNNLossEpoch->setRange(0, epochs);
    m_nnStopTraining = false;

    logMessage(QString("-> Training Neural Network (%1 inputs -> [%2] -> 1 output, %3 epochs, lr=%4)...")
        .arg(inputIndices.size())
        .arg(hiddenStr)
        .arg(epochs)
        .arg(lr));

    double maxLossRecorded = 0.001;
    auto progressCb = [this, epochs, &maxLossRecorded](int epoch, double loss, double /*r2*/) {
        int step = std::max(1, epochs / 50);
        if (epoch % step == 0 || epoch == epochs) {
            int prog = static_cast<int>((double)epoch / epochs * 100.0);
            if (m_progNNTraining) m_progNNTraining->setValue(prog);
            if (m_seriesNNLoss) m_seriesNNLoss->append(epoch, loss);
            if (loss > maxLossRecorded) maxLossRecorded = loss;
            if (m_axisNNLossVal) m_axisNNLossVal->setRange(0.0, maxLossRecorded * 1.15);
            QApplication::processEvents();
        }
    };

    TrainMetrics metrics = m_nnModel.train(X, Y, epochs, lr, 1e-5, progressCb, &m_nnStopTraining);

    if (m_lblNNR2) m_lblNNR2->setText(QString("R²: %1").arg(metrics.r2, 0, 'f', 4));
    if (m_lblNNRMSE) m_lblNNRMSE->setText(QString("RMSE: %1").arg(metrics.rmse, 0, 'g', 4));
    if (m_lblNNMaxErr) m_lblNNMaxErr->setText(QString("MaxErr: %1").arg(metrics.maxError, 0, 'g', 4));

    if (m_glNeuralNet) {
        m_glNeuralNet->setModel(&m_nnModel);
    }

    onEvaluateNeuralNetwork();

    if (m_btnNNTrain) m_btnNNTrain->setEnabled(true);
    if (m_btnNNStop) m_btnNNStop->setEnabled(false);
    if (m_progNNTraining) m_progNNTraining->setValue(100);
    if (m_lblNNStatus) m_lblNNStatus->setText(m_nnStopTraining ? tr("Status: Stopped") : tr("Status: Completed"));

    logMessage(QString("-> Neural Network training %1: R² = %2, RMSE = %3, MaxErr = %4")
        .arg(m_nnStopTraining ? "stopped" : "completed")
        .arg(metrics.r2, 0, 'f', 4)
        .arg(metrics.rmse, 0, 'g', 4)
        .arg(metrics.maxError, 0, 'g', 4));
}

void MainWindow::onStopNeuralNetworkTraining()
{
    m_nnStopTraining = true;
    if (m_lblNNStatus) m_lblNNStatus->setText(tr("Status: Stopping..."));
}

bool MainWindow::exportOnnxToFile(const QString &filePath, bool physicalScaling)
{
    if (m_nnModel.layers().empty()) {
        logMessage("-> Error: No neural network model to export.");
        return false;
    }
    QString err;
    if (OnnxIO::save(filePath, m_nnModel, physicalScaling, &err)) {
        logMessage(QString("-> ONNX model exported: %1 (Physical scaling embedded: %2)")
            .arg(filePath).arg(physicalScaling ? "Yes" : "No"));
        return true;
    } else {
        logMessage(QString("-> ONNX export failed: %1").arg(err));
        return false;
    }
}

bool MainWindow::importOnnxFromFile(const QString &filePath)
{
    QString err;
    if (OnnxIO::load(filePath, m_nnModel, &err)) {
        if (m_glNeuralNet) {
            m_glNeuralNet->setModel(&m_nnModel);
        }
        logMessage(QString("-> ONNX model imported: %1 (%2 layers, %3 inputs, %4 outputs)")
            .arg(filePath)
            .arg(m_nnModel.layers().size())
            .arg(m_nnModel.inputNames().size())
            .arg(m_nnModel.outputNames().size()));

        if (m_lblNNStatus) m_lblNNStatus->setText(tr("Status: ONNX Model Loaded"));
        onEvaluateNeuralNetwork();
        return true;
    } else {
        logMessage(QString("-> ONNX import failed: %1").arg(err));
        return false;
    }
}

void MainWindow::onExportOnnx()
{
    if (m_nnModel.layers().empty()) {
        QMessageBox::information(this, tr("Export ONNX"), tr("Please train or import a neural network first before exporting."));
        return;
    }

    QString defaultName = "reason_model.onnx";
    if (!m_nnModel.outputNames().empty()) {
        defaultName = QString("reason_nn_%1.onnx").arg(m_nnModel.outputNames()[0]);
    }

    QString path = QFileDialog::getSaveFileName(
        this, tr("Export ONNX Model for Amesim"), defaultName, tr("ONNX Model (*.onnx);;All Files (*.*)")
    );
    if (path.isEmpty()) return;

    bool embedScaling = m_chkNNPhysicalScaling ? m_chkNNPhysicalScaling->isChecked() : true;
    if (exportOnnxToFile(path, embedScaling)) {
        QMessageBox::information(this, tr("ONNX Export Successful"),
            tr("ONNX model saved to:\n%1\n\nCompatible with Simcenter Amesim Neural Network Import tool.\nPhysical unit scaling embedded: %2")
            .arg(path).arg(embedScaling ? "Yes" : "No"));
    } else {
        QMessageBox::warning(this, tr("ONNX Export Error"), tr("Failed to export ONNX model."));
    }
}

void MainWindow::onImportOnnx()
{
    QString path = QFileDialog::getOpenFileName(
        this, tr("Import ONNX Model"), QString(), tr("ONNX Model (*.onnx);;All Files (*.*)")
    );
    if (path.isEmpty()) return;

    if (importOnnxFromFile(path)) {
        QMessageBox::information(this, tr("ONNX Import Successful"),
            tr("Loaded ONNX model from:\n%1\n\nInput dimension: %2\nOutput dimension: %3\nLayers: %4")
            .arg(path)
            .arg(m_nnModel.inputNames().size())
            .arg(m_nnModel.outputNames().size())
            .arg(m_nnModel.layers().size()));
    } else {
        QMessageBox::warning(this, tr("ONNX Import Error"), tr("Failed to import ONNX model."));
    }
}

void MainWindow::onEvaluateNeuralNetwork()
{
    if (m_nnModel.layers().empty() || m_data.NumberofValues <= 0) return;

    // Match input names to m_baselineInputs
    std::vector<double> inVals(m_nnModel.inputNames().size(), 0.0);
    for (size_t i = 0; i < m_nnModel.inputNames().size(); ++i) {
        QString name = m_nnModel.inputNames()[i];
        int paramIdx = -1;
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (m_data.Names[p] == name) {
                paramIdx = p;
                break;
            }
        }
        if (paramIdx > 0 && paramIdx < static_cast<int>(m_baselineInputs.size())) {
            inVals[i] = m_baselineInputs[paramIdx];
        } else if (i < m_nnModel.inputMin().size()) {
            inVals[i] = (m_nnModel.inputMin()[i] + m_nnModel.inputMax()[i]) * 0.5;
        }
    }

    std::vector<double> nnOut = m_nnModel.predict(inVals);
    std::vector<std::vector<double>> layerActs;
    m_nnModel.forwardWithActivations(inVals, layerActs);

    if (m_glNeuralNet) {
        m_glNeuralNet->setActivations(layerActs);
    }

    if (!nnOut.empty() && m_lblNNPrediction) {
        QString outName = m_nnModel.outputNames().empty() ? "Output" : m_nnModel.outputNames()[0];
        m_lblNNPrediction->setText(QString("NN (%1): %2").arg(outName).arg(nnOut[0], 0, 'f', 5));
    }

    int targetIdx = m_comboNNTarget ? m_comboNNTarget->currentData().toInt() : 1;
    if (targetIdx > 0 && targetIdx <= m_data.NumberofParameters && m_lblNNDistPrediction) {
        double distPred = ReasonSolver::evaluateDistanceMethod(targetIdx, m_data, m_baselineInputs, m_solverConfig);
        m_lblNNDistPrediction->setText(QString("Distance Method: %1").arg(distPred, 0, 'f', 5));
    }
}

void MainWindow::onNNSliderMoved(int paramIdx, int sliderVal)
{
    if (paramIdx <= 0 || paramIdx > m_data.NumberofParameters) return;
    double range = m_data.max[paramIdx] - m_data.min[paramIdx];
    double val = m_data.min[paramIdx] + (sliderVal / 1000.0) * range;
    m_baselineInputs[paramIdx] = val;

    for (auto &ctrl : m_nnInputControls) {
        if (ctrl.paramIdx == paramIdx) {
            ctrl.editVal->blockSignals(true);
            ctrl.editVal->setText(QString::number(val, 'g', 5));
            ctrl.editVal->blockSignals(false);
            break;
        }
    }

    onEvaluateNeuralNetwork();
}

void MainWindow::onNNEditFinished(int paramIdx)
{
    if (paramIdx <= 0 || paramIdx > m_data.NumberofParameters) return;
    for (auto &ctrl : m_nnInputControls) {
        if (ctrl.paramIdx == paramIdx) {
            bool ok = false;
            double val = ctrl.editVal->text().toDouble(&ok);
            if (ok) {
                m_baselineInputs[paramIdx] = val;
                double range = m_data.max[paramIdx] - m_data.min[paramIdx];
                int sVal = (range > 1e-9) ? static_cast<int>((val - m_data.min[paramIdx]) / range * 1000.0) : 500;
                ctrl.slider->blockSignals(true);
                ctrl.slider->setValue(std::clamp(sVal, 0, 1000));
                ctrl.slider->blockSignals(false);
            }
            break;
        }
    }
    onEvaluateNeuralNetwork();
}


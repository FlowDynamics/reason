#include "MainWindow.h"
#include "dialogs/AboutDialog.h"
#include "dialogs/SolverSettingsDialog.h"
#include "dialogs/CorrelationDialog.h"
#include "dialogs/EqualizerDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QSplitter>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QGroupBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QApplication>
#include <QClipboard>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle(":: Reason :: (Qt 6 Edition)");
    resize(1200, 850);

    setupUi();
    setupMenus();

    logMessage(" -> Hello user! Please, load the data-file (Files -> Load Data).");
}

void MainWindow::logMessage(const QString &msg) {
    if (m_console) {
        m_console->appendPlainText(msg);
    }
}

QColor MainWindow::getThemeColor() const {
    if (m_colorTheme == "Ice") return QColor(30, 144, 255);
    if (m_colorTheme == "Grass") return QColor(46, 204, 113);
    return QColor(231, 76, 60); // Fire (default)
}

void MainWindow::setColorTheme(const QString &theme) {
    m_colorTheme = theme;
    logMessage(QString(" -> Color theme changed to %1").arg(theme));
    onReplotAnthill();
}

void MainWindow::setupUi() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(4, 4, 4, 4);

    QSplitter *splitter = new QSplitter(Qt::Vertical, centralWidget);

    // Top: Tab widget
    m_tabs = new QTabWidget(splitter);
    m_tabs->addTab(createAnthillTab(), "Anthill Plot");
    m_tabs->addTab(createDistributionTab(), "Distribution");
    m_tabs->addTab(createVariationTab(), "Parameter Variation");
    m_tabs->addTab(createSensitivityTab(), "Sensitivity");
    m_tabs->addTab(createOptimizationTab(), "Optimization");
    m_tabs->addTab(createValidationTab(), "Validation");
    m_tabs->addTab(createRateShapingTab(), "Rate Shaping");

    // Bottom: Terminal console
    m_console = new QPlainTextEdit(splitter);
    m_console->setReadOnly(true);
    m_console->setStyleSheet(
        "QPlainTextEdit { "
        "background-color: #121212; "
        "color: #00FF66; "
        "font-family: 'Consolas', 'Courier New', monospace; "
        "font-size: 10pt; "
        "border: 1px solid #333333; "
        "padding: 4px; "
        "}"
    );
    m_console->setMaximumHeight(160);

    splitter->setStretchFactor(0, 5);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(splitter);
}

void MainWindow::setupMenus() {
    QMenuBar *menu = menuBar();

    // 1. Files
    QMenu *fileMenu = menu->addMenu("&Files");
    QAction *openAct = fileMenu->addAction("&Load Data (.rsn)...", this, [this]() { openFile(); });
    openAct->setShortcut(QKeySequence::Open);

    QAction *saveAct = fileMenu->addAction("&Save Results...", this, &MainWindow::saveFile);
    saveAct->setShortcut(QKeySequence::Save);

    fileMenu->addSeparator();
    QAction *exitAct = fileMenu->addAction("E&xit", this, &QWidget::close);
    exitAct->setShortcut(QKeySequence::Quit);

    // 2. Statistics
    QMenu *statMenu = menu->addMenu("&Statistics");
    statMenu->addAction("&Correlation Analysis...", this, &MainWindow::onOpenCorrelationDialog);
    statMenu->addAction("&Distribution Density...", this, [this]() { m_tabs->setCurrentIndex(1); });

    // 3. Solver
    QMenu *solverMenu = menu->addMenu("&Solver");
    solverMenu->addAction("&Solver Settings...", this, &MainWindow::onOpenSolverSettings);
    solverMenu->addAction("&Input Equalizer...", this, &MainWindow::onOpenEqualizer);
    solverMenu->addAction("&Leave-One-Out Validation...", this, [this]() { m_tabs->setCurrentIndex(5); });

    // 4. Color Themes
    QMenu *colorMenu = menu->addMenu("&Colors");
    colorMenu->addAction("&Fire (Red)", this, [this]() { setColorTheme("Fire"); });
    colorMenu->addAction("&Ice (Blue)", this, [this]() { setColorTheme("Ice"); });
    colorMenu->addAction("&Grass (Green)", this, [this]() { setColorTheme("Grass"); });

    // 5. Help
    QMenu *helpMenu = menu->addMenu("&Help");
    helpMenu->addAction("&About Reason...", this, &MainWindow::onAbout);
}

// =========================================================================
// Tab 1: Anthill Plot
// =========================================================================
QWidget *MainWindow::createAnthillTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *hLayout = new QHBoxLayout(tab);

    // Left controls panel
    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(310);
    QVBoxLayout *vCtrl = new QVBoxLayout(leftPanel);
    vCtrl->setContentsMargins(0, 0, 0, 0);

    // Parameter selection
    QGroupBox *paramGroup = new QGroupBox("Parameters", leftPanel);
    QFormLayout *formParam = new QFormLayout(paramGroup);
    m_comboAnthillX = new QComboBox(paramGroup);
    m_comboAnthillY = new QComboBox(paramGroup);

    connect(m_comboAnthillX, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onReplotAnthill);
    connect(m_comboAnthillY, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onReplotAnthill);

    formParam->addRow("X-Axis:", m_comboAnthillX);
    formParam->addRow("Y-Axis:", m_comboAnthillY);
    vCtrl->addWidget(paramGroup);

    // Axis bounds
    QGroupBox *boundsGroup = new QGroupBox("Axis Limits", leftPanel);
    QFormLayout *formBounds = new QFormLayout(boundsGroup);

    m_spinAnthillMinX = new QDoubleSpinBox(boundsGroup);
    m_spinAnthillMaxX = new QDoubleSpinBox(boundsGroup);
    m_spinAnthillMinY = new QDoubleSpinBox(boundsGroup);
    m_spinAnthillMaxY = new QDoubleSpinBox(boundsGroup);

    m_spinAnthillMinX->setRange(-1e9, 1e9);
    m_spinAnthillMaxX->setRange(-1e9, 1e9);
    m_spinAnthillMinY->setRange(-1e9, 1e9);
    m_spinAnthillMaxY->setRange(-1e9, 1e9);

    m_checkAnthillAuto = new QCheckBox("Automatic Scaling", boundsGroup);
    m_checkAnthillAuto->setChecked(true);

    formBounds->addRow(m_checkAnthillAuto);
    formBounds->addRow("Min X:", m_spinAnthillMinX);
    formBounds->addRow("Max X:", m_spinAnthillMaxX);
    formBounds->addRow("Min Y:", m_spinAnthillMinY);
    formBounds->addRow("Max Y:", m_spinAnthillMaxY);

    QHBoxLayout *boundsBtnLayout = new QHBoxLayout();
    QPushButton *btnApplyBounds = new QPushButton("Apply Limits", boundsGroup);
    QPushButton *btnResetBounds = new QPushButton("Auto Fit", boundsGroup);
    connect(btnApplyBounds, &QPushButton::clicked, this, &MainWindow::onApplyAnthillBounds);
    connect(btnResetBounds, &QPushButton::clicked, this, &MainWindow::onResetAnthillBounds);
    boundsBtnLayout->addWidget(btnApplyBounds);
    boundsBtnLayout->addWidget(btnResetBounds);
    formBounds->addRow(boundsBtnLayout);

    vCtrl->addWidget(boundsGroup);

    // Actions
    QGroupBox *actionGroup = new QGroupBox("Actions", leftPanel);
    QVBoxLayout *vAct = new QVBoxLayout(actionGroup);

    QPushButton *btnReplot = new QPushButton("Replot Anthill", actionGroup);
    QPushButton *btnCorr = new QPushButton("Correlation Analysis", actionGroup);
    QPushButton *btnCopy = new QPushButton("Copy to Clipboard", actionGroup);

    connect(btnReplot, &QPushButton::clicked, this, &MainWindow::onReplotAnthill);
    connect(btnCorr, &QPushButton::clicked, this, &MainWindow::onCalculateAnthillCorrelation);
    connect(btnCopy, &QPushButton::clicked, [this]() {
        QPixmap pix = m_chartViewAnthill->grab();
        QApplication::clipboard()->setPixmap(pix);
        logMessage(" -> Anthill chart copied to clipboard.");
    });

    vAct->addWidget(btnReplot);
    vAct->addWidget(btnCorr);
    vAct->addWidget(btnCopy);
    vCtrl->addWidget(actionGroup);

    // Statistics box
    m_labelAnthillStats = new QLabel("<b>Data Points:</b> 0<br><b>Correlation:</b> -<br><b>Regression:</b> -", leftPanel);
    m_labelAnthillStats->setStyleSheet("background-color: #f7f7f7; border: 1px solid #ddd; padding: 6px; border-radius: 4px;");
    vCtrl->addWidget(m_labelAnthillStats);

    vCtrl->addStretch();
    hLayout->addWidget(leftPanel);

    // Chart View
    m_chartAnthill = new QChart();
    m_chartAnthill->setTitle("Anthill Scatter Plot");
    m_chartAnthill->legend()->setVisible(true);

    m_seriesAnthillScatter = new QScatterSeries();
    m_seriesAnthillScatter->setName("Data Points");
    m_seriesAnthillScatter->setMarkerShape(QScatterSeries::MarkerShapeCircle);
    m_seriesAnthillScatter->setMarkerSize(7.0);

    m_seriesAnthillLine = new QLineSeries();
    m_seriesAnthillLine->setName("Linear Fit");
    QPen linePen(Qt::darkGray);
    linePen.setWidth(2);
    linePen.setStyle(Qt::DashLine);
    m_seriesAnthillLine->setPen(linePen);

    m_axisAnthillX = new QValueAxis();
    m_axisAnthillY = new QValueAxis();

    m_chartAnthill->addSeries(m_seriesAnthillScatter);
    m_chartAnthill->addSeries(m_seriesAnthillLine);

    m_chartAnthill->addAxis(m_axisAnthillX, Qt::AlignBottom);
    m_chartAnthill->addAxis(m_axisAnthillY, Qt::AlignLeft);

    m_seriesAnthillScatter->attachAxis(m_axisAnthillX);
    m_seriesAnthillScatter->attachAxis(m_axisAnthillY);
    m_seriesAnthillLine->attachAxis(m_axisAnthillX);
    m_seriesAnthillLine->attachAxis(m_axisAnthillY);

    m_chartViewAnthill = new QChartView(m_chartAnthill, tab);
    m_chartViewAnthill->setRenderHint(QPainter::Antialiasing);

    hLayout->addWidget(m_chartViewAnthill, 1);
    return tab;
}

// =========================================================================
// Tab 2: Distribution
// =========================================================================
QWidget *MainWindow::createDistributionTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *hLayout = new QHBoxLayout(tab);

    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(300);
    QVBoxLayout *vCtrl = new QVBoxLayout(leftPanel);

    QGroupBox *paramGroup = new QGroupBox("Distribution Settings", leftPanel);
    QFormLayout *formParam = new QFormLayout(paramGroup);

    m_comboDistParam = new QComboBox(paramGroup);
    m_spinDistBins = new QSpinBox(paramGroup);
    m_spinDistBins->setRange(5, 100);
    m_spinDistBins->setValue(20);

    m_spinDistThreshold = new QDoubleSpinBox(paramGroup);
    m_spinDistThreshold->setRange(-1e9, 1e9);

    connect(m_comboDistParam, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onReplotDistribution);
    connect(m_spinDistBins, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::onReplotDistribution);

    formParam->addRow("Parameter:", m_comboDistParam);
    formParam->addRow("Bins (Schubladen):", m_spinDistBins);
    formParam->addRow("Threshold (Grenze):", m_spinDistThreshold);

    QPushButton *btnReplot = new QPushButton("Calculate Histogram", paramGroup);
    connect(btnReplot, &QPushButton::clicked, this, &MainWindow::onReplotDistribution);
    formParam->addRow(btnReplot);

    vCtrl->addWidget(paramGroup);

    m_labelDistStats = new QLabel("<b>Mean:</b> -<br><b>StdDev:</b> -<br><b>Min:</b> -<br><b>Max:</b> -", leftPanel);
    m_labelDistStats->setStyleSheet("background-color: #f7f7f7; border: 1px solid #ddd; padding: 6px; border-radius: 4px;");
    vCtrl->addWidget(m_labelDistStats);

    vCtrl->addStretch();
    hLayout->addWidget(leftPanel);

    m_chartDist = new QChart();
    m_chartDist->setTitle("Frequency Distribution");
    m_chartViewDist = new QChartView(m_chartDist, tab);
    m_chartViewDist->setRenderHint(QPainter::Antialiasing);

    hLayout->addWidget(m_chartViewDist, 1);
    return tab;
}

// =========================================================================
// Tab 3: Parameter Variation
// =========================================================================
QWidget *MainWindow::createVariationTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *hLayout = new QHBoxLayout(tab);

    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(340);
    QVBoxLayout *vCtrl = new QVBoxLayout(leftPanel);

    QGroupBox *selGroup = new QGroupBox("Variation Setup", leftPanel);
    QFormLayout *formSel = new QFormLayout(selGroup);

    m_comboVarOutput = new QComboBox(selGroup);
    m_comboVarInput = new QComboBox(selGroup);

    connect(m_comboVarOutput, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onReplotVariation);
    connect(m_comboVarInput, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onReplotVariation);

    formSel->addRow("Output Param:", m_comboVarOutput);
    formSel->addRow("Vary Param:", m_comboVarInput);

    QPushButton *btnEqualizer = new QPushButton("Open Equalizer...", selGroup);
    connect(btnEqualizer, &QPushButton::clicked, this, &MainWindow::onOpenEqualizer);
    formSel->addRow(btnEqualizer);

    QPushButton *btnReplotVar = new QPushButton("Replot Curve", selGroup);
    connect(btnReplotVar, &QPushButton::clicked, this, &MainWindow::onReplotVariation);
    formSel->addRow(btnReplotVar);

    vCtrl->addWidget(selGroup);

    m_containerVarSliders = new QWidget(leftPanel);
    vCtrl->addWidget(m_containerVarSliders, 1);

    hLayout->addWidget(leftPanel);

    m_chartVar = new QChart();
    m_chartVar->setTitle("Parameter Variation & Surrogate Response Curve");
    m_chartViewVar = new QChartView(m_chartVar, tab);
    m_chartViewVar->setRenderHint(QPainter::Antialiasing);

    hLayout->addWidget(m_chartViewVar, 1);
    return tab;
}

// =========================================================================
// Tab 4: Sensitivity
// =========================================================================
QWidget *MainWindow::createSensitivityTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *hLayout = new QHBoxLayout(tab);

    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(320);
    QVBoxLayout *vCtrl = new QVBoxLayout(leftPanel);

    QGroupBox *group = new QGroupBox("Sensitivity Setup", leftPanel);
    QFormLayout *form = new QFormLayout(group);

    m_comboSensiOutput = new QComboBox(group);
    QPushButton *btnCalc = new QPushButton("Compute Sensitivities", group);
    connect(btnCalc, &QPushButton::clicked, this, &MainWindow::onCalculateSensitivity);

    form->addRow("Output Target:", m_comboSensiOutput);
    form->addRow(btnCalc);
    vCtrl->addWidget(group);

    m_tableSensi = new QTableWidget(leftPanel);
    m_tableSensi->setColumnCount(3);
    m_tableSensi->setHorizontalHeaderLabels({"Parameter", "Sensitivity", "Rel. %"});
    m_tableSensi->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tableSensi->setEditTriggers(QAbstractItemView::NoEditTriggers);
    vCtrl->addWidget(m_tableSensi, 1);

    hLayout->addWidget(leftPanel);

    m_chartSensi = new QChart();
    m_chartSensi->setTitle("Normalized Parameter Sensitivities");
    m_chartViewSensi = new QChartView(m_chartSensi, tab);
    m_chartViewSensi->setRenderHint(QPainter::Antialiasing);

    hLayout->addWidget(m_chartViewSensi, 1);
    return tab;
}

// =========================================================================
// Tab 5: Optimization
// =========================================================================
QWidget *MainWindow::createOptimizationTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *hLayout = new QHBoxLayout(tab);

    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(320);
    QVBoxLayout *vCtrl = new QVBoxLayout(leftPanel);

    QGroupBox *group = new QGroupBox("Optimization Target", leftPanel);
    QFormLayout *form = new QFormLayout(group);

    m_comboOptOutput = new QComboBox(group);
    m_comboOptGoal = new QComboBox(group);
    m_comboOptGoal->addItems({"Minimize Output", "Maximize Output", "Match Target Value"});

    m_spinOptTarget = new QDoubleSpinBox(group);
    m_spinOptTarget->setRange(-1e9, 1e9);

    QPushButton *btnRun = new QPushButton("Find Optimal Parameters", group);
    btnRun->setStyleSheet("font-weight: bold; padding: 6px;");
    connect(btnRun, &QPushButton::clicked, this, &MainWindow::onRunOptimization);

    form->addRow("Output Parameter:", m_comboOptOutput);
    form->addRow("Objective:", m_comboOptGoal);
    form->addRow("Target Value:", m_spinOptTarget);
    form->addRow(btnRun);

    vCtrl->addWidget(group);

    m_labelOptResult = new QLabel("<b>Status:</b> Ready", leftPanel);
    m_labelOptResult->setStyleSheet("background-color: #f7f7f7; border: 1px solid #ddd; padding: 6px; border-radius: 4px;");
    vCtrl->addWidget(m_labelOptResult);

    vCtrl->addStretch();
    hLayout->addWidget(leftPanel);

    // Results table
    m_tableOptResult = new QTableWidget(tab);
    m_tableOptResult->setColumnCount(4);
    m_tableOptResult->setHorizontalHeaderLabels({"Parameter", "Optimal Value", "Lower Bound", "Upper Bound"});
    m_tableOptResult->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tableOptResult->setEditTriggers(QAbstractItemView::NoEditTriggers);

    hLayout->addWidget(m_tableOptResult, 1);
    return tab;
}

// =========================================================================
// Tab 6: Validation (Leave-One-Out)
// =========================================================================
QWidget *MainWindow::createValidationTab() {
    QWidget *tab = new QWidget();
    QHBoxLayout *hLayout = new QHBoxLayout(tab);

    QWidget *leftPanel = new QWidget(tab);
    leftPanel->setFixedWidth(310);
    QVBoxLayout *vCtrl = new QVBoxLayout(leftPanel);

    QGroupBox *group = new QGroupBox("Cross-Validation (LoO)", leftPanel);
    QFormLayout *form = new QFormLayout(group);

    m_comboValiOutput = new QComboBox(group);
    QPushButton *btnRun = new QPushButton("Run Leave-One-Out", group);
    connect(btnRun, &QPushButton::clicked, this, &MainWindow::onRunValidation);

    m_progressVali = new QProgressBar(group);
    m_progressVali->setRange(0, 100);
    m_progressVali->setValue(0);

    form->addRow("Target Output:", m_comboValiOutput);
    form->addRow(btnRun);
    form->addRow(m_progressVali);

    vCtrl->addWidget(group);

    m_labelValiStats = new QLabel(
        "<b>Model Quality Metrics:</b><br>"
        "RMSE: -<br>"
        "MAE: -<br>"
        "R²: -", leftPanel);
    m_labelValiStats->setStyleSheet("background-color: #f7f7f7; border: 1px solid #ddd; padding: 8px; border-radius: 4px;");
    vCtrl->addWidget(m_labelValiStats);

    vCtrl->addStretch();
    hLayout->addWidget(leftPanel);

    // Charts: Split between Measured vs Predicted and Residuals
    QSplitter *chartSplitter = new QSplitter(Qt::Vertical, tab);

    m_chartValiScatter = new QChart();
    m_chartValiScatter->setTitle("Measured vs. Predicted (Model Quality)");
    m_chartViewValiScatter = new QChartView(m_chartValiScatter, chartSplitter);
    m_chartViewValiScatter->setRenderHint(QPainter::Antialiasing);

    m_chartValiResiduals = new QChart();
    m_chartValiResiduals->setTitle("Leave-One-Out Residual Errors");
    m_chartViewValiResiduals = new QChartView(m_chartValiResiduals, chartSplitter);
    m_chartViewValiResiduals->setRenderHint(QPainter::Antialiasing);

    chartSplitter->addWidget(m_chartViewValiScatter);
    chartSplitter->addWidget(m_chartViewValiResiduals);

    hLayout->addWidget(chartSplitter, 1);
    return tab;
}

// =========================================================================
// Tab 7: Rate Shaping
// =========================================================================
QWidget *MainWindow::createRateShapingTab() {
    QWidget *tab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tab);

    m_chartRate = new QChart();
    m_chartRate->setTitle("Injection Rate Shaping Curves");
    m_chartViewRate = new QChartView(m_chartRate, tab);
    m_chartViewRate->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(m_chartViewRate);
    return tab;
}

// =========================================================================
// File Operations & Data Handling
// =========================================================================
void MainWindow::openFile(const QString &filePath) {
    QString path = filePath;
    if (path.isEmpty()) {
        path = QFileDialog::getOpenFileName(
            this,
            "Load Parameter Data",
            "",
            "Reason Data Files (*.rsn *.txt *.prn);;All Files (*.*)"
        );
    }

    if (path.isEmpty()) return;

    QString errorMsg;
    TDimPara loadedData;
    if (!ReasonDataLoader::loadRsnFile(path, loadedData, errorMsg)) {
        QMessageBox::critical(this, "File Error", QString("Failed to load file:\n%1").arg(errorMsg));
        logMessage(QString(" [Error] %1").arg(errorMsg));
        return;
    }

    m_data = loadedData;
    m_currentFilePath = path;
    setWindowTitle(QString(":: Reason :: [%1]").arg(path));

    logMessage(QString(" -> Loaded %1 data points and %2 parameters from %3.")
        .arg(m_data.NumberofValues)
        .arg(m_data.NumberofParameters)
        .arg(path));

    updateParameterCombos();
    onReplotAnthill();
    onReplotDistribution();
    onReplotVariation();
}

void MainWindow::saveFile() {
    if (m_data.NumberofValues <= 0) {
        QMessageBox::warning(this, "Warning", "No dataset currently loaded to save.");
        return;
    }

    QString path = QFileDialog::getSaveFileName(
        this,
        "Save Parameter Data",
        m_currentFilePath,
        "Reason Data Files (*.rsn);;All Files (*.*)"
    );

    if (path.isEmpty()) return;

    QString errorMsg;
    if (ReasonDataLoader::saveRsnFile(path, m_data, errorMsg)) {
        logMessage(QString(" -> Data successfully saved to %1.").arg(path));
    } else {
        QMessageBox::critical(this, "Save Error", errorMsg);
    }
}

void MainWindow::updateParameterCombos() {
    QList<QComboBox*> allCombos = {
        m_comboAnthillX, m_comboAnthillY,
        m_comboDistParam,
        m_comboVarOutput, m_comboVarInput,
        m_comboSensiOutput,
        m_comboOptOutput,
        m_comboValiOutput
    };

    for (QComboBox *cb : allCombos) {
        cb->blockSignals(true);
        cb->clear();
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            QString role = m_data.OutFlag[p] ? "[Out]" : "[In]";
            cb->addItem(QString("%1: %2 %3").arg(p).arg(m_data.Names[p]).arg(role), p);
        }
        cb->blockSignals(false);
    }

    // Set intelligent defaults:
    // Anthill X = 1, Anthill Y = last parameter (often output)
    if (m_data.NumberofParameters >= 1) {
        m_comboAnthillX->setCurrentIndex(0);
        int outIdx = m_data.NumberofParameters - 1;
        // find first output
        for (int p = 1; p <= m_data.NumberofParameters; ++p) {
            if (m_data.OutFlag[p]) {
                outIdx = p - 1;
                break;
            }
        }
        m_comboAnthillY->setCurrentIndex(outIdx);
        m_comboDistParam->setCurrentIndex(outIdx);
        m_comboVarOutput->setCurrentIndex(outIdx);
        m_comboVarInput->setCurrentIndex(0);
        m_comboSensiOutput->setCurrentIndex(outIdx);
        m_comboOptOutput->setCurrentIndex(outIdx);
        m_comboValiOutput->setCurrentIndex(outIdx);
    }
}

// =========================================================================
// Tab Slots Implementation
// =========================================================================
void MainWindow::onReplotAnthill() {
    if (m_data.NumberofValues <= 0) return;

    int xIdx = m_comboAnthillX->currentData().toInt();
    int yIdx = m_comboAnthillY->currentData().toInt();
    if (xIdx <= 0 || yIdx <= 0) return;

    m_seriesAnthillScatter->clear();
    m_seriesAnthillLine->clear();

    m_seriesAnthillScatter->setColor(getThemeColor());
    m_seriesAnthillScatter->setBorderColor(getThemeColor().darker(130));

    std::vector<double> xVals, yVals;
    xVals.reserve(m_data.NumberofValues);
    yVals.reserve(m_data.NumberofValues);

    for (int v = 0; v < m_data.NumberofValues; ++v) {
        double x = m_data.Value[xIdx][v];
        double y = m_data.Value[yIdx][v];
        m_seriesAnthillScatter->append(x, y);
        xVals.push_back(x);
        yVals.push_back(y);
    }

    // Calculate regression fit
    RegressionResult reg = ReasonSolver::calculateLinearRegression(xVals, yVals);

    double xMin = m_data.min[xIdx];
    double xMax = m_data.max[xIdx];
    m_seriesAnthillLine->append(xMin, reg.slope * xMin + reg.intercept);
    m_seriesAnthillLine->append(xMax, reg.slope * xMax + reg.intercept);

    // Update axes
    if (m_checkAnthillAuto->isChecked()) {
        double dx = (m_data.max[xIdx] - m_data.min[xIdx]) * 0.05;
        double dy = (m_data.max[yIdx] - m_data.min[yIdx]) * 0.05;
        if (dx < 1e-6) dx = 1.0;
        if (dy < 1e-6) dy = 1.0;

        m_axisAnthillX->setRange(m_data.min[xIdx] - dx, m_data.max[xIdx] + dx);
        m_axisAnthillY->setRange(m_data.min[yIdx] - dy, m_data.max[yIdx] + dy);

        m_spinAnthillMinX->setValue(m_data.min[xIdx]);
        m_spinAnthillMaxX->setValue(m_data.max[xIdx]);
        m_spinAnthillMinY->setValue(m_data.min[yIdx]);
        m_spinAnthillMaxY->setValue(m_data.max[yIdx]);
    }

    m_axisAnthillX->setTitleText(m_data.Names[xIdx]);
    m_axisAnthillY->setTitleText(m_data.Names[yIdx]);

    m_labelAnthillStats->setText(QString(
        "<b>Data Points:</b> %1<br>"
        "<b>Pearson r:</b> %2<br>"
        "<b>R²:</b> %3<br>"
        "<b>Fit:</b> y = %4 · x + %5<br>"
        "<b>Std Error:</b> %6"
    ).arg(m_data.NumberofValues)
     .arg(reg.r, 0, 'f', 4)
     .arg(reg.rSquared, 0, 'f', 4)
     .arg(reg.slope, 0, 'g', 4)
     .arg(reg.intercept, 0, 'g', 4)
     .arg(reg.stdError, 0, 'g', 4));
}

void MainWindow::onCalculateAnthillCorrelation() {
    if (m_data.NumberofValues <= 0) return;
    int yIdx = m_comboAnthillY->currentData().toInt();
    CorrelationDialog dlg(m_data, yIdx, this);
    dlg.exec();
}

void MainWindow::onApplyAnthillBounds() {
    m_checkAnthillAuto->setChecked(false);
    m_axisAnthillX->setRange(m_spinAnthillMinX->value(), m_spinAnthillMaxX->value());
    m_axisAnthillY->setRange(m_spinAnthillMinY->value(), m_spinAnthillMaxY->value());
}

void MainWindow::onResetAnthillBounds() {
    m_checkAnthillAuto->setChecked(true);
    onReplotAnthill();
}

void MainWindow::onReplotDistribution() {
    if (m_data.NumberofValues <= 0) return;

    int pIdx = m_comboDistParam->currentData().toInt();
    if (pIdx <= 0) return;

    int numBins = m_spinDistBins->value();
    std::vector<double> vals;
    vals.reserve(m_data.NumberofValues);
    for (int v = 0; v < m_data.NumberofValues; ++v) {
        vals.push_back(m_data.Value[pIdx][v]);
    }

    HistogramResult histo = ReasonSolver::calculateHistogram(vals, numBins);

    m_chartDist->removeAllSeries();
    for (auto *ax : m_chartDist->axes()) {
        m_chartDist->removeAxis(ax);
    }

    QBarSeries *barSeries = new QBarSeries();
    QBarSet *barSet = new QBarSet("Frequency");
    barSet->setColor(getThemeColor());

    QStringList categories;
    for (int b = 0; b < numBins; ++b) {
        *barSet << histo.counts[b];
        categories << QString::number(histo.binCenters[b], 'g', 3);
    }
    barSeries->append(barSet);
    m_chartDist->addSeries(barSeries);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    axisX->setTitleText(m_data.Names[pIdx]);
    m_chartDist->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    int maxCount = 1;
    for (int c : histo.counts) if (c > maxCount) maxCount = c;
    axisY->setRange(0, maxCount * 1.15);
    axisY->setTitleText("Count");
    m_chartDist->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);

    m_labelDistStats->setText(QString(
        "<b>Mean:</b> %1<br>"
        "<b>StdDev:</b> %2<br>"
        "<b>Min:</b> %3<br>"
        "<b>Max:</b> %4<br>"
        "<b>Total Count:</b> %5"
    ).arg(m_data.mean[pIdx], 0, 'g', 5)
     .arg(m_data.deviation[pIdx], 0, 'g', 5)
     .arg(m_data.min[pIdx], 0, 'g', 5)
     .arg(m_data.max[pIdx], 0, 'g', 5)
     .arg(m_data.NumberofValues));
}

void MainWindow::onReplotVariation() {
    if (m_data.NumberofValues <= 0) return;

    int outIdx = m_comboVarOutput->currentData().toInt();
    int inIdx = m_comboVarInput->currentData().toInt();
    if (outIdx <= 0 || inIdx <= 0) return;

    m_chartVar->removeAllSeries();
    for (auto *ax : m_chartVar->axes()) {
        m_chartVar->removeAxis(ax);
    }

    QLineSeries *seriesModel = new QLineSeries();
    seriesModel->setName(QString("Surrogate Model (%1)").arg(m_solverConfig.kernelFunction == 1 ? "Gaussian RBF" : "Inverse Dist"));
    QPen pen(getThemeColor());
    pen.setWidth(2);
    seriesModel->setPen(pen);

    // Baseline inputs from equalizer or means
    std::vector<double> baseInputs(m_data.NumberofParameters + 1);
    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        baseInputs[p] = m_data.EquiValue[p];
    }

    // Step across inIdx range
    int steps = 100;
    double minX = m_data.min[inIdx];
    double maxX = m_data.max[inIdx];
    double stepSize = (maxX - minX) / steps;

    double yMin = 1e30, yMax = -1e30;

    for (int s = 0; s <= steps; ++s) {
        double currentX = minX + s * stepSize;
        baseInputs[inIdx] = currentX;

        double predY = ReasonSolver::evaluateDistanceMethod(outIdx, m_data, baseInputs, m_solverConfig);
        seriesModel->append(currentX, predY);

        if (predY < yMin) yMin = predY;
        if (predY > yMax) yMax = predY;
    }

    m_chartVar->addSeries(seriesModel);

    QValueAxis *axisX = new QValueAxis();
    axisX->setRange(minX, maxX);
    axisX->setTitleText(m_data.Names[inIdx]);
    m_chartVar->addAxis(axisX, Qt::AlignBottom);
    seriesModel->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    double dy = (yMax - yMin) * 0.1;
    if (dy < 1e-6) dy = 1.0;
    axisY->setRange(yMin - dy, yMax + dy);
    axisY->setTitleText(m_data.Names[outIdx]);
    m_chartVar->addAxis(axisY, Qt::AlignLeft);
    seriesModel->attachAxis(axisY);
}

void MainWindow::onOpenEqualizer() {
    if (m_data.NumberofValues <= 0) return;
    EqualizerDialog dlg(m_data, this);
    if (dlg.exec() == QDialog::Accepted) {
        logMessage(" -> Equalizer baseline values updated.");
        onReplotVariation();
    }
}

void MainWindow::onCalculateSensitivity() {
    if (m_data.NumberofValues <= 0) return;

    int outIdx = m_comboSensiOutput->currentData().toInt();
    if (outIdx <= 0) return;

    std::vector<double> baseInputs(m_data.NumberofParameters + 1);
    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        baseInputs[p] = m_data.EquiValue[p];
    }

    std::vector<double> sensis = ReasonSolver::calculateSensitivities(m_data, outIdx, baseInputs, m_solverConfig);

    m_chartSensi->removeAllSeries();
    for (auto *ax : m_chartSensi->axes()) {
        m_chartSensi->removeAxis(ax);
    }

    QBarSeries *barSeries = new QBarSeries();
    QBarSet *barSet = new QBarSet("Sensitivity");
    barSet->setColor(getThemeColor());

    QStringList categories;
    double sumSensi = 0.0;
    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (!m_data.OutFlag[p] && p != outIdx) {
            sumSensi += sensis[p];
        }
    }
    if (sumSensi < 1e-12) sumSensi = 1.0;

    int row = 0;
    m_tableSensi->setRowCount(0);

    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        if (!m_data.OutFlag[p] && p != outIdx) {
            *barSet << sensis[p];
            categories << m_data.Names[p];

            m_tableSensi->insertRow(row);
            m_tableSensi->setItem(row, 0, new QTableWidgetItem(m_data.Names[p]));
            m_tableSensi->setItem(row, 1, new QTableWidgetItem(QString::number(sensis[p], 'g', 4)));
            m_tableSensi->setItem(row, 2, new QTableWidgetItem(QString("%1%").arg((sensis[p] / sumSensi) * 100.0, 0, 'f', 1)));
            row++;
        }
    }

    barSeries->append(barSet);
    m_chartSensi->addSeries(barSeries);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    m_chartSensi->addAxis(axisX, Qt::AlignBottom);
    barSeries->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Normalized Impact");
    m_chartSensi->addAxis(axisY, Qt::AlignLeft);
    barSeries->attachAxis(axisY);

    logMessage(QString(" -> Sensitivities computed for output parameter %1 (%2).").arg(outIdx).arg(m_data.Names[outIdx]));
}

void MainWindow::onRunOptimization() {
    if (m_data.NumberofValues <= 0) return;

    int outIdx = m_comboOptOutput->currentData().toInt();
    if (outIdx <= 0) return;

    int goalType = m_comboOptGoal->currentIndex(); // 0 = Min, 1 = Max, 2 = Target
    double targetVal = m_spinOptTarget->value();

    // Search through existing points to find the best candidate
    int bestIdx = -1;
    double bestScore = 1e30;

    for (int v = 0; v < m_data.NumberofValues; ++v) {
        double val = m_data.Value[outIdx][v];
        double score = 0.0;
        if (goalType == 0) score = val;
        else if (goalType == 1) score = -val;
        else score = std::abs(val - targetVal);

        if (score < bestScore) {
            bestScore = score;
            bestIdx = v;
        }
    }

    if (bestIdx < 0) return;

    m_tableOptResult->setRowCount(0);
    int row = 0;
    for (int p = 1; p <= m_data.NumberofParameters; ++p) {
        m_tableOptResult->insertRow(row);
        m_tableOptResult->setItem(row, 0, new QTableWidgetItem(m_data.Names[p]));
        m_tableOptResult->setItem(row, 1, new QTableWidgetItem(QString::number(m_data.Value[p][bestIdx], 'g', 6)));
        m_tableOptResult->setItem(row, 2, new QTableWidgetItem(QString::number(m_data.min[p], 'g', 4)));
        m_tableOptResult->setItem(row, 3, new QTableWidgetItem(QString::number(m_data.max[p], 'g', 4)));
        row++;
    }

    m_labelOptResult->setText(QString(
        "<b>Optimal Match:</b> Point #%1<br>"
        "<b>%2 =</b> %3 (Best Achieved)"
    ).arg(bestIdx + 1)
     .arg(m_data.Names[outIdx])
     .arg(m_data.Value[outIdx][bestIdx], 0, 'g', 6));

    logMessage(QString(" -> Optimization completed. Best candidate found at row %1 with output %2.")
        .arg(bestIdx + 1).arg(m_data.Value[outIdx][bestIdx]));
}

void MainWindow::onRunValidation() {
    if (m_data.NumberofValues <= 0) return;

    int outIdx = m_comboValiOutput->currentData().toInt();
    if (outIdx <= 0) return;

    m_progressVali->setValue(10);
    qApp->processEvents();

    ValidationResult valRes = ReasonSolver::runLeaveOneOutValidation(m_data, outIdx, m_solverConfig);

    m_progressVali->setValue(100);

    // Update stats
    m_labelValiStats->setText(QString(
        "<b>Model Quality Metrics:</b><br>"
        "<b>RMSE:</b> %1<br>"
        "<b>MAE:</b> %2<br>"
        "<b>R²:</b> %3 (Explained Variance: %4%)"
    ).arg(valRes.rmse, 0, 'g', 4)
     .arg(valRes.mae, 0, 'g', 4)
     .arg(valRes.rSquared, 0, 'f', 4)
     .arg(valRes.rSquared * 100.0, 0, 'f', 2));

    // Plot 1: Scatter Measured vs Predicted
    m_chartValiScatter->removeAllSeries();
    for (auto *ax : m_chartValiScatter->axes()) {
        m_chartValiScatter->removeAxis(ax);
    }

    QScatterSeries *scatter = new QScatterSeries();
    scatter->setName("LoO Predictions");
    scatter->setMarkerShape(QScatterSeries::MarkerShapeCircle);
    scatter->setMarkerSize(7.0);
    scatter->setColor(getThemeColor());

    QLineSeries *idealLine = new QLineSeries();
    idealLine->setName("Ideal Fit (y = x)");
    idealLine->setPen(QPen(Qt::darkGray, 2, Qt::DashLine));

    double minV = m_data.min[outIdx];
    double maxV = m_data.max[outIdx];
    idealLine->append(minV, minV);
    idealLine->append(maxV, maxV);

    for (size_t i = 0; i < valRes.measured.size(); ++i) {
        scatter->append(valRes.measured[i], valRes.predicted[i]);
    }

    m_chartValiScatter->addSeries(scatter);
    m_chartValiScatter->addSeries(idealLine);

    QValueAxis *axX = new QValueAxis();
    axX->setRange(minV, maxV);
    axX->setTitleText("Measured");
    m_chartValiScatter->addAxis(axX, Qt::AlignBottom);
    scatter->attachAxis(axX);
    idealLine->attachAxis(axX);

    QValueAxis *axY = new QValueAxis();
    axY->setRange(minV, maxV);
    axY->setTitleText("Predicted (Leave-One-Out)");
    m_chartValiScatter->addAxis(axY, Qt::AlignLeft);
    scatter->attachAxis(axY);
    idealLine->attachAxis(axY);

    // Plot 2: Residuals
    m_chartValiResiduals->removeAllSeries();
    for (auto *ax : m_chartValiResiduals->axes()) {
        m_chartValiResiduals->removeAxis(ax);
    }

    QLineSeries *seriesRes = new QLineSeries();
    seriesRes->setName("Absolute Error");
    seriesRes->setPen(QPen(Qt::red, 1.5));

    for (size_t i = 0; i < valRes.differences.size(); ++i) {
        seriesRes->append(static_cast<double>(i + 1), valRes.differences[i]);
    }

    m_chartValiResiduals->addSeries(seriesRes);

    QValueAxis *axIdx = new QValueAxis();
    axIdx->setRange(1, valRes.differences.size());
    axIdx->setTitleText("Data Point Index");
    m_chartValiResiduals->addAxis(axIdx, Qt::AlignBottom);
    seriesRes->attachAxis(axIdx);

    QValueAxis *axErr = new QValueAxis();
    axErr->setTitleText("|Predicted - Measured|");
    m_chartValiResiduals->addAxis(axErr, Qt::AlignLeft);
    seriesRes->attachAxis(axErr);

    logMessage(QString(" -> Leave-One-Out cross validation finished for %1: RMSE=%2, R²=%3.")
        .arg(m_data.Names[outIdx]).arg(valRes.rmse, 0, 'g', 4).arg(valRes.rSquared, 0, 'f', 4));
}

void MainWindow::onOpenSolverSettings() {
    SolverSettingsDialog dlg(m_solverConfig, this);
    if (dlg.exec() == QDialog::Accepted) {
        logMessage(QString(" -> Solver settings updated: Kernel=%1, Sigma=%2, Points=%3.")
            .arg(m_solverConfig.kernelFunction == 1 ? "Gaussian RBF" : "Inverse Distance")
            .arg(m_solverConfig.sigmaFactor)
            .arg(m_solverConfig.supportingPoints));
        onReplotVariation();
    }
}

void MainWindow::onOpenCorrelationDialog() {
    if (m_data.NumberofValues <= 0) return;
    int yIdx = m_comboAnthillY->currentData().toInt();
    CorrelationDialog dlg(m_data, yIdx, this);
    dlg.exec();
}

void MainWindow::onAbout() {
    AboutDialog dlg(this);
    dlg.exec();
}

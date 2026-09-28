#ifndef GLSURFACEWIDGET_H
#define GLSURFACEWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMatrix4x4>
#include <QVector3D>
#include <QPoint>
#include <QString>
#include <vector>

class GLSurfaceWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT
public:
    explicit GLSurfaceWidget(QWidget *parent = nullptr);
    ~GLSurfaceWidget() override;

    void setData(const QString &xName, double xMin, double xMax,
                 const QString &yName, double yMin, double yMax,
                 const QString &zName, double zMin, double zMax,
                 const std::vector<std::vector<double>> &zValues,
                 const std::vector<std::vector<double>> &errorValues = {});

    void setPlaneMinMax(double minZ, double maxZ);
    void setXAxisMinMax(double minX, double maxX);
    void setYAxisMinMax(double minY, double maxY);

    void setColorMap(const QString &mapName);
    QString colorMap() const { return m_colorMap; }

    void setShowError(bool show);
    bool isShowError() const { return m_showError; }

    double planeMin() const { return m_displayZMin; }
    double planeMax() const { return m_displayZMax; }
    double xAxisMin() const { return m_displayXMin; }
    double xAxisMax() const { return m_displayXMax; }
    double yAxisMin() const { return m_displayYMin; }
    double yAxisMax() const { return m_displayYMax; }

    float rotX() const { return m_rotX; }
    float rotZ() const { return m_rotZ; }

signals:
    void viewChanged(float rotX, float rotZ, float zoom);

public slots:
    void rotateUp();
    void rotateDown();
    void rotateLeft();
    void rotateRight();
    void zoomIn();
    void zoomOut();
    void resetView();
    void setTopView();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void paintEvent(QPaintEvent *event) override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void render3DScene();
    void render2DOverlayGL();
    void drawTextGL(float x, float y, const QString &text, const QFont &font, const QColor &color);
    QPointF projectPoint(double objX, double objY, double objZ,
                         const QMatrix4x4 &model, const QMatrix4x4 &proj, int w, int h);

    QString m_colorMap = "Jet";
    QString m_xName = "X";
    QString m_yName = "Y";
    QString m_zName = "Z";

    double m_origXMin = 0.0, m_origXMax = 1.0;
    double m_origYMin = 0.0, m_origYMax = 1.0;
    double m_origZMin = 0.0, m_origZMax = 1.0;

    double m_displayXMin = 0.0, m_displayXMax = 1.0;
    double m_displayYMin = 0.0, m_displayYMax = 1.0;
    double m_displayZMin = 0.0, m_displayZMax = 1.0;

    int m_gridNx = 0;
    int m_gridNy = 0;
    std::vector<std::vector<double>> m_gridZ;
    std::vector<std::vector<double>> m_gridErr;

    bool m_hasData = false;
    bool m_showError = false;

    // Camera view angles matching authentic Builder 3D perspective
    float m_rotX = 30.0f;  // Elevation
    float m_rotZ = -20.0f; // Azimuth
    float m_zoom = 1.0f;
    float m_panX = 0.0f;
    float m_panY = 0.0f;

    QMatrix4x4 m_lastModelMat;
    QMatrix4x4 m_lastProjMat;

    QPoint m_lastMousePos;
};

#endif // GLSURFACEWIDGET_H

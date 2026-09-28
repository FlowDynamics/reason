#ifndef GLNEURALNETWIDGET_H
#define GLNEURALNETWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPoint>
#include <QString>
#include <vector>
#include "NeuralNetModel.h"

class GLNeuralNetWidget : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT

public:
    explicit GLNeuralNetWidget(QWidget *parent = nullptr);
    ~GLNeuralNetWidget() override = default;

    void setModel(const NeuralNetModel *model);
    void setActivations(const std::vector<std::vector<double>> &activations);
    void setWeightThreshold(double thresh);

    void resetView();
    void zoomIn();
    void zoomOut();
    void set3DMode(bool enable3D);
    bool is3DMode() const { return m_mode3D; }

signals:
    void nodeHovered(int layerIdx, int nodeIdx, const QString &info);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    struct NodePos {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float radius = 0.05f;
        int layer = 0;
        int index = 0;
        QString name;
        double bias = 0.0;
        double activation = 0.0;
    };

    void computeNodeLayout();
    void drawCircle3D(float cx, float cy, float cz, float r, int segments = 24);
    void drawSphere3D(float x, float y, float z, float r, int lats = 12, int lons = 12);
    void drawTextGL(float x, float y, const QString &text, const QFont &font, const QColor &color);
    QPointF projectPoint(float objX, float objY, float objZ, int w, int h);
    int findHoveredNode(const QPoint &pos);

    const NeuralNetModel *m_model = nullptr;
    std::vector<std::vector<double>> m_activations;
    std::vector<std::vector<NodePos>> m_nodeLayout;

    // Camera & Navigation
    float m_rotX = 15.0f;
    float m_rotY = -20.0f;
    float m_rotZ = 0.0f;
    float m_panX = 0.0f;
    float m_panY = 0.0f;
    float m_zoom = 1.0f;
    bool m_mode3D = true;

    QPoint m_lastMousePos;
    int m_hoveredLayer = -1;
    int m_hoveredNode = -1;
    double m_weightThreshold = 0.0; // 0 = show all weights
    double m_cachedModelMat[16] = {0};
    double m_cachedProjMat[16] = {0};
};

#endif // GLNEURALNETWIDGET_H

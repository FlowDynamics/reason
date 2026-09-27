#include "GLSurfaceWidget.h"
#include "numerics/ColorMapManager.h"

#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QLinearGradient>
#include <QFontMetrics>
#include <cmath>
#include <algorithm>

#include <GL/gl.h>

GLSurfaceWidget::GLSurfaceWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

GLSurfaceWidget::~GLSurfaceWidget()
{
}

void GLSurfaceWidget::setData(const QString &xName, double xMin, double xMax,
                             const QString &yName, double yMin, double yMax,
                             const QString &zName, double zMin, double zMax,
                             const std::vector<std::vector<double>> &zValues,
                             const std::vector<std::vector<double>> &errorValues)
{
    m_xName = xName;
    m_yName = yName;
    m_zName = zName;

    m_origXMin = xMin;
    m_origXMax = xMax;
    m_origYMin = yMin;
    m_origYMax = yMax;
    m_origZMin = zMin;
    m_origZMax = zMax;

    m_displayXMin = xMin;
    m_displayXMax = xMax;
    m_displayYMin = yMin;
    m_displayYMax = yMax;
    m_displayZMin = zMin;
    m_displayZMax = zMax;

    m_gridZ = zValues;
    m_gridErr = errorValues;

    m_gridNx = static_cast<int>(m_gridZ.size());
    m_gridNy = (m_gridNx > 0) ? static_cast<int>(m_gridZ[0].size()) : 0;

    m_hasData = (m_gridNx >= 2 && m_gridNy >= 2);
    update();
}

void GLSurfaceWidget::setPlaneMinMax(double minZ, double maxZ)
{
    if (maxZ > minZ) {
        m_displayZMin = minZ;
        m_displayZMax = maxZ;
        update();
    }
}

void GLSurfaceWidget::setXAxisMinMax(double minX, double maxX)
{
    if (maxX > minX) {
        m_displayXMin = minX;
        m_displayXMax = maxX;
        update();
    }
}

void GLSurfaceWidget::setYAxisMinMax(double minY, double maxY)
{
    if (maxY > minY) {
        m_displayYMin = minY;
        m_displayYMax = maxY;
        update();
    }
}

void GLSurfaceWidget::setColorMap(const QString &mapName)
{
    m_colorMap = mapName;
    update();
}

void GLSurfaceWidget::setShowError(bool show)
{
    m_showError = show;
    update();
}

void GLSurfaceWidget::rotateUp()
{
    m_rotX = std::clamp(m_rotX - 5.0f, -85.0f, 85.0f);
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::rotateDown()
{
    m_rotX = std::clamp(m_rotX + 5.0f, -85.0f, 85.0f);
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::rotateLeft()
{
    m_rotZ += 5.0f;
    if (m_rotZ > 180.0f) m_rotZ -= 360.0f;
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::rotateRight()
{
    m_rotZ -= 5.0f;
    if (m_rotZ < -180.0f) m_rotZ += 360.0f;
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::zoomIn()
{
    m_zoom = std::clamp(m_zoom * 1.15f, 0.2f, 10.0f);
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::zoomOut()
{
    m_zoom = std::clamp(m_zoom / 1.15f, 0.2f, 10.0f);
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::resetView()
{
    m_rotX = 35.0f;
    m_rotZ = -45.0f;
    m_zoom = 1.0f;
    m_panX = 0.0f;
    m_panY = 0.0f;
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::setTopView()
{
    m_rotX = 0.0f;
    m_rotZ = 0.0f;
    m_zoom = 1.0f;
    m_panX = 0.0f;
    m_panY = 0.0f;
    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}

void GLSurfaceWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void GLSurfaceWidget::resizeGL(int w, int h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
}

void GLSurfaceWidget::paintGL()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    render3DScene();
    render2DOverlayGL();
}

void GLSurfaceWidget::paintEvent(QPaintEvent *event)
{
    QOpenGLWidget::paintEvent(event);
}

void GLSurfaceWidget::render3DScene()
{
    int w = width();
    int h = height();
    if (h == 0) h = 1;

    m_lastProjMat.setToIdentity();
    m_lastProjMat.perspective(40.0f, static_cast<float>(w) / static_cast<float>(h), 0.1f, 100.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(m_lastProjMat.constData());

    double dist = 4.8 / m_zoom;
    m_lastModelMat.setToIdentity();
    m_lastModelMat.lookAt(QVector3D(m_panX, -dist + m_panY, dist * 0.85f),
                          QVector3D(m_panX, m_panY, 0.2f),
                          QVector3D(0.0f, 0.0f, 1.0f));
    m_lastModelMat.rotate(m_rotX, 1.0f, 0.0f, 0.0f);
    m_lastModelMat.rotate(m_rotZ, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(m_lastModelMat.constData());

    // Box extent
    const float xHalf = 1.0f;
    const float yHalf = 1.0f;
    const float zHeight = 0.8f;

    // 1. Base Grid on Bottom Plane (z = 0)
    glColor3f(0.85f, 0.85f, 0.85f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    int gridSteps = 10;
    for (int k = 0; k <= gridSteps; ++k) {
        float f = -1.0f + 2.0f * k / gridSteps;
        // Lines parallel to Y
        glVertex3f(f, -yHalf, 0.0f);
        glVertex3f(f,  yHalf, 0.0f);
        // Lines parallel to X
        glVertex3f(-xHalf, f, 0.0f);
        glVertex3f( xHalf, f, 0.0f);
    }
    glEnd();

    // 2. Coordinate Box Axes
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    // X-Axis (bottom front)
    glVertex3f(-xHalf, -yHalf, 0.0f);
    glVertex3f( xHalf, -yHalf, 0.0f);
    // Y-Axis (bottom left)
    glVertex3f(-xHalf, -yHalf, 0.0f);
    glVertex3f(-xHalf,  yHalf, 0.0f);
    // Z-Axis (vertical)
    glVertex3f(-xHalf, -yHalf, 0.0f);
    glVertex3f(-xHalf, -yHalf, zHeight);

    // Ticks along X-axis
    for (int k = 0; k <= 6; ++k) {
        float tx = -xHalf + 2.0f * xHalf * k / 6.0f;
        glVertex3f(tx, -yHalf, 0.0f);
        glVertex3f(tx, -yHalf - 0.05f, 0.0f);
    }
    // Ticks along Y-axis
    for (int k = 0; k <= 6; ++k) {
        float ty = -yHalf + 2.0f * yHalf * k / 6.0f;
        glVertex3f(-xHalf, ty, 0.0f);
        glVertex3f(-xHalf - 0.05f, ty, 0.0f);
    }
    // Ticks along Z-axis
    for (int k = 0; k <= 4; ++k) {
        float tz = zHeight * k / 4.0f;
        glVertex3f(-xHalf, -yHalf, tz);
        glVertex3f(-xHalf - 0.05f, -yHalf, tz);
    }
    glEnd();

    // 3. Render 3D Surface
    if (m_hasData && m_gridNx >= 2 && m_gridNy >= 2) {
        double zRange = m_displayZMax - m_displayZMin;
        if (std::abs(zRange) < 1e-12) zRange = 1.0;

        const auto &dataGrid = m_showError ? m_gridErr : m_gridZ;

        // Draw solid colored quads
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glBegin(GL_QUADS);
        for (int i = 0; i < m_gridNx - 1; ++i) {
            float x0 = -xHalf + 2.0f * xHalf * i / (m_gridNx - 1);
            float x1 = -xHalf + 2.0f * xHalf * (i + 1) / (m_gridNx - 1);

            for (int j = 0; j < m_gridNy - 1; ++j) {
                float y0 = -yHalf + 2.0f * yHalf * j / (m_gridNy - 1);
                float y1 = -yHalf + 2.0f * yHalf * (j + 1) / (m_gridNy - 1);

                double v00 = dataGrid[i][j];
                double v10 = dataGrid[i + 1][j];
                double v11 = dataGrid[i + 1][j + 1];
                double v01 = dataGrid[i][j + 1];

                double norm00 = std::clamp((v00 - m_displayZMin) / zRange, 0.0, 1.0);
                double norm10 = std::clamp((v10 - m_displayZMin) / zRange, 0.0, 1.0);
                double norm11 = std::clamp((v11 - m_displayZMin) / zRange, 0.0, 1.0);
                double norm01 = std::clamp((v01 - m_displayZMin) / zRange, 0.0, 1.0);

                float z00 = static_cast<float>(norm00 * zHeight);
                float z10 = static_cast<float>(norm10 * zHeight);
                float z11 = static_cast<float>(norm11 * zHeight);
                float z01 = static_cast<float>(norm01 * zHeight);

                QColor c00 = ColorMapManager::getColor(m_colorMap, norm00);
                QColor c10 = ColorMapManager::getColor(m_colorMap, norm10);
                QColor c11 = ColorMapManager::getColor(m_colorMap, norm11);
                QColor c01 = ColorMapManager::getColor(m_colorMap, norm01);

                // Quad vertex 0,0
                glColor3f(c00.redF(), c00.greenF(), c00.blueF());
                glVertex3f(x0, y0, z00);

                // Quad vertex 1,0
                glColor3f(c10.redF(), c10.greenF(), c10.blueF());
                glVertex3f(x1, y0, z10);

                // Quad vertex 1,1
                glColor3f(c11.redF(), c11.greenF(), c11.blueF());
                glVertex3f(x1, y1, z11);

                // Quad vertex 0,1
                glColor3f(c01.redF(), c01.greenF(), c01.blueF());
                glVertex3f(x0, y1, z01);
            }
        }
        glEnd();

        // Subtle wireframe grid on surface to emphasize topography
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glLineWidth(0.6f);
        glColor4f(0.1f, 0.1f, 0.1f, 0.25f);
        glBegin(GL_QUADS);
        for (int i = 0; i < m_gridNx - 1; ++i) {
            float x0 = -xHalf + 2.0f * xHalf * i / (m_gridNx - 1);
            float x1 = -xHalf + 2.0f * xHalf * (i + 1) / (m_gridNx - 1);

            for (int j = 0; j < m_gridNy - 1; ++j) {
                float y0 = -yHalf + 2.0f * yHalf * j / (m_gridNy - 1);
                float y1 = -yHalf + 2.0f * yHalf * (j + 1) / (m_gridNy - 1);

                double norm00 = std::clamp((dataGrid[i][j] - m_displayZMin) / zRange, 0.0, 1.0);
                double norm10 = std::clamp((dataGrid[i + 1][j] - m_displayZMin) / zRange, 0.0, 1.0);
                double norm11 = std::clamp((dataGrid[i + 1][j + 1] - m_displayZMin) / zRange, 0.0, 1.0);
                double norm01 = std::clamp((dataGrid[i][j + 1] - m_displayZMin) / zRange, 0.0, 1.0);

                glVertex3f(x0, y0, static_cast<float>(norm00 * zHeight));
                glVertex3f(x1, y0, static_cast<float>(norm10 * zHeight));
                glVertex3f(x1, y1, static_cast<float>(norm11 * zHeight));
                glVertex3f(x0, y1, static_cast<float>(norm01 * zHeight));
            }
        }
        glEnd();
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
}

QPointF GLSurfaceWidget::projectPoint(double objX, double objY, double objZ,
                                     const QMatrix4x4 &model, const QMatrix4x4 &proj, int w, int h)
{
    QVector3D obj(static_cast<float>(objX), static_cast<float>(objY), static_cast<float>(objZ));
    QVector3D win = obj.project(model, proj, QRect(0, 0, w, h));
    return QPointF(win.x(), h - win.y());
}

void GLSurfaceWidget::drawTextGL(float x, float y, const QString &text, const QFont &font, const QColor &color)
{
    if (text.isEmpty()) return;

    QFontMetrics fm(font);
    int tw = fm.horizontalAdvance(text) + 6;
    int th = fm.height() + 4;
    if (tw <= 0 || th <= 0) return;

    QImage img(tw, th, QImage::Format_RGBA8888);
    img.fill(Qt::transparent);

    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);
    p.setFont(font);
    p.setPen(color);
    p.drawText(2, fm.ascent() + 2, text);
    p.end();

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tw, th, 0, GL_RGBA, GL_UNSIGNED_BYTE, img.bits());

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(x + tw, y);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(x + tw, y + th);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(x, y + th);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glDeleteTextures(1, &tex);
}

void GLSurfaceWidget::render2DOverlayGL()
{
    int w = width();
    int h = height();
    if (w <= 0 || h <= 0) return;

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, static_cast<double>(w), static_cast<double>(h), 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);

    // 1. Right-side Colorbar Legend
    int barW = 24;
    int barH = std::max(120, h - 220);
    int barX = w - 120;
    int barY = 70;

    // Draw solid white card behind colorbar
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(barX - 15, barY - 38);
    glVertex2f(barX + barW + 85, barY - 38);
    glVertex2f(barX + barW + 85, barY + barH + 28);
    glVertex2f(barX - 15, barY + barH + 28);
    glEnd();

    // Gray border for legend card
    glColor3f(0.8f, 0.8f, 0.8f);
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(barX - 15, barY - 38);
    glVertex2f(barX + barW + 85, barY - 38);
    glVertex2f(barX + barW + 85, barY + barH + 28);
    glVertex2f(barX - 15, barY + barH + 28);
    glEnd();

    // Color gradient inside the color bar
    int steps = 120;
    glBegin(GL_QUADS);
    for (int s = 0; s < steps; ++s) {
        double t0 = 1.0 - static_cast<double>(s) / steps;
        double t1 = 1.0 - static_cast<double>(s + 1) / steps;
        float y0 = barY + static_cast<float>(s) / steps * barH;
        float y1 = barY + static_cast<float>(s + 1) / steps * barH;
        QColor c0 = ColorMapManager::getColor(m_colorMap, t0);
        QColor c1 = ColorMapManager::getColor(m_colorMap, t1);

        glColor3f(c0.redF(), c0.greenF(), c0.blueF());
        glVertex2f(barX, y0);
        glVertex2f(barX + barW, y0);
        glColor3f(c1.redF(), c1.greenF(), c1.blueF());
        glVertex2f(barX + barW, y1);
        glVertex2f(barX, y1);
    }
    glEnd();

    // Black border around color bar
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(barX, barY);
    glVertex2f(barX + barW, barY);
    glVertex2f(barX + barW, barY + barH);
    glVertex2f(barX, barY + barH);
    glEnd();

    // Draw Title at top of colorbar
    drawTextGL(barX - 10, barY - 30, m_zName, QFont("Segoe UI", 11, QFont::Bold), Qt::black);

    // Draw Max and Min values next to colorbar
    QString strMax = QString::number(m_displayZMax, 'f', 4);
    QString strMin = QString::number(m_displayZMin, 'f', 4);
    drawTextGL(barX + barW + 6, barY - 2, strMax, QFont("Segoe UI", 8, QFont::Bold), Qt::black);
    drawTextGL(barX + barW + 6, barY + barH - 14, strMin, QFont("Segoe UI", 8, QFont::Bold), Qt::black);

    // 2. Projected 3D ticks & numbers
    const float xHalf = 1.0f;
    const float yHalf = 1.0f;
    QFont tickFont("Segoe UI", 8);

    // X-Axis tick labels
    for (int k = 0; k <= 6; ++k) {
        float tx = -xHalf + 2.0f * xHalf * k / 6.0f;
        double valX = m_displayXMin + (m_displayXMax - m_displayXMin) * k / 6.0;
        QPointF p = projectPoint(tx, -yHalf - 0.12f, 0.0, m_lastModelMat, m_lastProjMat, w, h);
        if (p.x() >= 10 && p.x() <= w - 10 && p.y() >= 10 && p.y() <= h - 10) {
            QString s = QString::number(valX, 'f', 3);
            drawTextGL(p.x() - 18, p.y() - 6, s, tickFont, Qt::black);
        }
    }

    // Centered X-Axis parameter name
    QPointF pXCenter = projectPoint(0.0, -yHalf - 0.35f, 0.0, m_lastModelMat, m_lastProjMat, w, h);
    if (pXCenter.x() >= 10 && pXCenter.x() <= w - 10 && pXCenter.y() >= 10 && pXCenter.y() <= h - 10) {
        drawTextGL(pXCenter.x() - 35, pXCenter.y() - 8, m_xName, QFont("Segoe UI", 12, QFont::Bold), Qt::black);
    } else {
        drawTextGL(w / 2 - 35, h - 35, m_xName, QFont("Segoe UI", 12, QFont::Bold), Qt::black);
    }

    // Y-Axis tick labels
    for (int k = 0; k <= 6; ++k) {
        float ty = -yHalf + 2.0f * yHalf * k / 6.0f;
        double valY = m_displayYMin + (m_displayYMax - m_displayYMin) * k / 6.0;
        QPointF p = projectPoint(-xHalf - 0.12f, ty, 0.0, m_lastModelMat, m_lastProjMat, w, h);
        if (p.x() >= 10 && p.x() <= w - 10 && p.y() >= 10 && p.y() <= h - 10) {
            QString s = QString::number(valY, 'f', 3);
            drawTextGL(p.x() - 35, p.y() - 6, s, tickFont, Qt::black);
        }
    }

    // Y-Axis parameter name
    QPointF pYCenter = projectPoint(-xHalf - 0.35f, 0.0, 0.0, m_lastModelMat, m_lastProjMat, w, h);
    if (pYCenter.x() >= 10 && pYCenter.x() <= w - 10 && pYCenter.y() >= 10 && pYCenter.y() <= h - 10) {
        drawTextGL(pYCenter.x() - 40, pYCenter.y() - 8, m_yName, QFont("Segoe UI", 12, QFont::Bold), Qt::black);
    } else {
        drawTextGL(30, h / 2 - 8, m_yName, QFont("Segoe UI", 12, QFont::Bold), Qt::black);
    }

    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void GLSurfaceWidget::mousePressEvent(QMouseEvent *event)
{
    m_lastMousePos = event->pos();
}

void GLSurfaceWidget::mouseMoveEvent(QMouseEvent *event)
{
    int dx = event->position().x() - m_lastMousePos.x();
    int dy = event->position().y() - m_lastMousePos.y();

    if (event->buttons() & Qt::LeftButton) {
        m_rotZ += dx * 0.5f;
        m_rotX += dy * 0.5f;

        m_rotX = std::clamp(m_rotX, -85.0f, 85.0f);
        if (m_rotZ > 180.0f) m_rotZ -= 360.0f;
        if (m_rotZ < -180.0f) m_rotZ += 360.0f;

        emit viewChanged(m_rotX, m_rotZ, m_zoom);
        update();
    } else if (event->buttons() & Qt::RightButton) {
        m_panX += dx * 0.005f / m_zoom;
        m_panY -= dy * 0.005f / m_zoom;
        update();
    }

    m_lastMousePos = event->pos();
}

void GLSurfaceWidget::wheelEvent(QWheelEvent *event)
{
    float numDegrees = event->angleDelta().y() / 8.0f;
    float numSteps = numDegrees / 15.0f;

    if (numSteps > 0) {
        m_zoom = std::clamp(m_zoom * 1.1f, 0.2f, 10.0f);
    } else {
        m_zoom = std::clamp(m_zoom / 1.1f, 0.2f, 10.0f);
    }

    emit viewChanged(m_rotX, m_rotZ, m_zoom);
    update();
}
